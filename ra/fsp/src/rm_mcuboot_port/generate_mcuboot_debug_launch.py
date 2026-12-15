import argparse
import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

import generate_tfm_debug_launch as launch_utils


def _project_role(project: Path) -> tuple[str, str] | None:
    name = project.name
    suffixes = (
        ("_non_secure_app", "nonsecure"),
        ("_nonsecure_app", "nonsecure"),
        ("_secure_app", "secure"),
        ("_nonsecure", "nonsecure"),
        ("_secure", "secure"),
    )
    if name == "nonsecure":
        return "", "nonsecure"
    if name == "secure":
        return "", "secure"
    for suffix, role in suffixes:
        if name.endswith(suffix):
            return name[: -len(suffix)], role
    return None


def _solution_prefix(project: Path) -> str:
    role_info = _project_role(project)
    if role_info is not None:
        return re.sub(r"(?:^|_)CPU\d+$", "", role_info[0])

    match = re.fullmatch(r"(.*?)(?:_CPU\d+)?_app(?:\d+|_image\d+)?|(?:CPU\d+_)?app(?:\d+|_image\d+)?", project.name)
    if match is not None:
        return re.sub(r"(?:^|_)CPU\d+$", "", (match.group(1) or "").rstrip("_"))
    return ""


def _find_boot_project(parent: Path, related_project: Path) -> Path | None:
    prefix = _solution_prefix(related_project)
    if prefix:
        for suffix in ("_mcuboot_project", "_mcuboot"):
            preferred = parent / f"{prefix}{suffix}"
            if preferred.is_dir():
                return preferred
        return None

    for name in ("mcuboot", "mcuboot_project"):
        default = parent / name
        if default.is_dir():
            return default

    return None


def _ordered_role_projects(parent: Path, role: str) -> list[Path]:
    projects = [
        child
        for child in parent.iterdir()
        if child.is_dir() and _project_role(child) is not None and _project_role(child)[1] == role
    ]

    def sort_key(project: Path) -> tuple[int, int | str]:
        core_match = re.search(r"CPU(\d+)", project.name)
        if core_match:
            return 0, int(core_match.group(1))
        return 1, project.name

    return sorted(projects, key=sort_key)


def _flat_app_projects(parent: Path) -> list[Path]:
    app_name = re.compile(r"(?:.*_)?(?:CPU\d+_)?app(?:\d+|_image\d+)?$")
    projects = [
        child
        for child in parent.iterdir()
        if child.is_dir() and app_name.fullmatch(child.name) and _project_role(child) is None
    ]
    return sorted(projects, key=lambda project: (project.name.lower(), project.name))


def _workspace_path(project: Path, build_config: str, filename: str) -> str:
    return launch_utils._workspace_file(project.name, build_config, filename)


def _image_entry(image_path: str, load_image: bool, load_symbols: bool, address: int = 0) -> str:
    address_value = f"{address:08X}" if address else "0"
    return (
        f"{image_path}|true|{str(load_image).lower()}|{str(load_symbols).lower()}|{address_value}"
        "|true|No core|INTERNAL_MEMORY||false"
    )


def _set_launch_images(root: ET.Element, entries: list[str]) -> None:
    images = root.find(".//listAttribute[@key='com.renesas.cdt.launch.dsf.downloadImages']")
    if images is None:
        raise ValueError("Launch template is missing the downloadImages list")
    for child in list(images):
        images.remove(child)
    for value in entries:
        ET.SubElement(images, "listEntry", {"value": value})


def _set_program_binary_symbols_only(root: ET.Element, project: Path, build_config: str) -> None:
    launch_utils._set_program_binary_symbols_only(root)
    elf_name = f"{project.name}.elf"
    elf_path = _workspace_path(project, build_config, elf_name)
    launch_utils._set_value(root, "stringAttribute", "org.eclipse.cdt.debug.gdbjtag.core.imageFileName", elf_path)
    launch_utils._set_value(root, "stringAttribute", "org.eclipse.cdt.debug.gdbjtag.core.symbolsFileName", elf_path)
    launch_utils._set_value(
        root, "booleanAttribute", "org.eclipse.cdt.debug.gdbjtag.core.useProjBinaryForImage", "false"
    )
    launch_utils._set_value(
        root, "booleanAttribute", "org.eclipse.cdt.debug.gdbjtag.core.useProjBinaryForSymbols", "true"
    )
    launch_utils._set_value(
        root, "stringAttribute", "org.eclipse.cdt.launch.PROGRAM_NAME", f"{build_config}/{elf_name}"
    )
    launch_utils._set_value(root, "stringAttribute", "org.eclipse.cdt.launch.PROJECT_ATTR", project.name)

    mapped_resources = root.find(".//listAttribute[@key='org.eclipse.debug.core.MAPPED_RESOURCE_PATHS']")
    if mapped_resources is None:
        raise ValueError("Launch template is missing its mapped project resource")
    for child in list(mapped_resources):
        mapped_resources.remove(child)
    ET.SubElement(mapped_resources, "listEntry", {"value": f"/{project.name}"})


def _generate_profile(
    target_project: Path,
    boot_project: Path,
    payloads: list[tuple[Path, Path, int]],
    build_config: str,
    device_project_names: tuple[str, ...] | None = None,
) -> Path:
    target_elf = target_project / build_config / f"{target_project.name}.elf"
    boot_elf = boot_project / build_config / f"{boot_project.name}.elf"
    linker_info = target_project / build_config / "bsp_linker_info.h"
    expected_files = [target_elf, boot_elf, linker_info]
    for project, signed_path, _ in payloads:
        expected_files.extend((project / build_config / f"{project.name}.elf", signed_path))
    missing_files = [str(path) for path in expected_files if not path.is_file()]
    if missing_files:
        raise ValueError(
            "Cannot create the MCUboot debug profile; missing build artifacts: " + ", ".join(missing_files)
        )

    profile_path = target_project / f"{target_project.name} Debug Solution SSD.launch"
    template_path = Path(__file__).with_name("tfm_debug_launch.template.xml")
    if not template_path.is_file():
        raise ValueError(f"MCUboot debug launch template was not found: {template_path}")

    if profile_path.exists():
        root = ET.parse(profile_path).getroot()
    else:
        root = ET.parse(template_path).getroot()
    launch_utils._set_project_device(
        root,
        target_project,
        profile_path,
        required=not profile_path.exists(),
        workspace_root=target_project.parent,
        workspace_project_names=device_project_names,
    )
    launch_utils._disable_trustzone_boundaries(root)

    entries = [_image_entry(_workspace_path(boot_project, build_config, boot_elf.name), True, True)]
    for project, signed_path, address in payloads:
        if project != target_project:
            entries.append(_image_entry(_workspace_path(project, build_config, f"{project.name}.elf"), False, True))
        signed_workspace_path = _workspace_path(project, build_config, signed_path.name)
        entries.append(f"{signed_workspace_path}|true|false|false|{address:08X}|true|No core|INTERNAL_MEMORY||true")
    _set_launch_images(root, entries)
    _set_program_binary_symbols_only(root, target_project, build_config)
    ET.indent(root, space="    ")
    ET.ElementTree(root).write(profile_path, encoding="UTF-8", xml_declaration=True)
    return profile_path


def _generate_flat_profile(app_project: Path, app_signed_path: Path) -> Path:
    parent = app_project.parent
    boot_project = _find_boot_project(parent, app_project)
    if boot_project is None:
        raise ValueError(f"Could not find MCUboot project for {app_project.name}")

    solution_prefix = _solution_prefix(app_project)
    app_projects = [project for project in _flat_app_projects(parent) if _solution_prefix(project) == solution_prefix]
    if app_project not in app_projects:
        raise ValueError(f"Could not determine the MCUboot image index for {app_project.name}")
    image_index = app_projects.index(app_project)
    build_config = app_signed_path.parent.name
    linker_info = app_project / build_config / "bsp_linker_info.h"
    address = launch_utils._read_partition_start(linker_info, f"__BL_{image_index}_P_H")
    return _generate_profile(
        app_project,
        boot_project,
        [(app_project, app_signed_path, address)],
        build_config,
        device_project_names=tuple(project.name for project in app_projects) + (boot_project.name,),
    )


def _generate_trustzone_profile(app_project: Path, app_signed_path: Path) -> Path | None:
    role_info = _project_role(app_project)
    if role_info is None:
        return None
    prefix, _ = role_info
    parent = app_project.parent
    secure_candidates = (f"{prefix}_secure_app", f"{prefix}_secure") if prefix else ("secure_app", "secure")
    nonsecure_candidates = (
        (f"{prefix}_non_secure_app", f"{prefix}_nonsecure_app", f"{prefix}_nonsecure")
        if prefix
        else ("non_secure_app", "nonsecure_app", "nonsecure")
    )
    secure_project = next((parent / name for name in secure_candidates if (parent / name).is_dir()), None)
    nonsecure_project = next((parent / name for name in nonsecure_candidates if (parent / name).is_dir()), None)
    boot_project = _find_boot_project(parent, app_project)
    if secure_project is None or nonsecure_project is None or boot_project is None:
        return None

    solution_prefix = _solution_prefix(app_project)
    secure_projects = [
        project for project in _ordered_role_projects(parent, "secure") if _solution_prefix(project) == solution_prefix
    ]
    nonsecure_projects = [
        project
        for project in _ordered_role_projects(parent, "nonsecure")
        if _solution_prefix(project) == solution_prefix
    ]
    if secure_project not in secure_projects or nonsecure_project not in nonsecure_projects:
        raise ValueError("Could not determine the TrustZone MCUboot image indexes")
    secure_index = secure_projects.index(secure_project)
    nonsecure_index = len(secure_projects) + nonsecure_projects.index(nonsecure_project)

    target_project = nonsecure_project
    build_config = app_signed_path.parent.name
    linker_info = secure_project / build_config / "bsp_linker_info.h"
    secure_address = launch_utils._read_partition_start(linker_info, f"__BL_{secure_index}_P_H")
    nonsecure_address = launch_utils._read_partition_start(linker_info, f"__BL_{nonsecure_index}_P_H")
    secure_signed_path = secure_project / build_config / f"{secure_project.name}.bin.signed"
    nonsecure_signed_path = nonsecure_project / build_config / f"{nonsecure_project.name}.bin.signed"
    if app_signed_path == secure_project / build_config / f"{secure_project.name}.bin.signed":
        secure_signed_path = app_signed_path
    elif app_signed_path == nonsecure_project / build_config / f"{nonsecure_project.name}.bin.signed":
        nonsecure_signed_path = app_signed_path
    else:
        raise ValueError(f"Signed image does not match the TrustZone project {app_project.name}")

    if not secure_signed_path.is_file() or not nonsecure_signed_path.is_file():
        return None
    return _generate_profile(
        target_project,
        boot_project,
        [
            (secure_project, secure_signed_path, secure_address),
            (nonsecure_project, nonsecure_signed_path, nonsecure_address),
        ],
        build_config,
        device_project_names=(secure_project.name, nonsecure_project.name, boot_project.name),
    )


def generate_mcuboot_debug_launch_profile(app_project: Path, app_elf_path: Path, app_signed_path: Path) -> Path | None:
    app_project = app_project.resolve()
    app_elf_path = app_elf_path.resolve()
    app_signed_path = app_signed_path.resolve()
    if not app_project.is_dir() or app_elf_path.parent.name.lower() != "debug":
        return None
    if app_project.name.lower() in ("mcuboot", "mcuboot_project") or app_project.name.lower().endswith(
        ("_mcuboot", "_mcuboot_project")
    ):
        return None
    if _find_boot_project(app_project.parent, app_project) is None:
        return None

    if _project_role(app_project) is not None:
        return _generate_trustzone_profile(app_project, app_signed_path)
    return _generate_flat_profile(app_project, app_signed_path)


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Generate an MCUboot debug profile for a generated e2 studio solution."
    )
    parser.add_argument("--app-project", required=True, type=Path)
    parser.add_argument("--app-elf", required=True, type=Path)
    parser.add_argument("--app-signed", required=True, type=Path)
    args = parser.parse_args()

    try:
        profile = generate_mcuboot_debug_launch_profile(args.app_project, args.app_elf, args.app_signed)
    except (OSError, ET.ParseError, ValueError) as error:
        print(f"\x1b[93mWARNING: MCUboot debug profile generation skipped: {error}\x1b[0m", file=sys.stderr)
        return 1

    if profile is not None:
        print(f"Generated MCUboot debug profile: {profile}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
