import argparse
import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path


TEMPLATE_LAUNCH_NAME = "tfm_app Debug_SSD.launch"


def _find_project_pair(app_project: Path) -> tuple[str, Path, Path]:
    for suffix in ("_tfm_app", "_app"):
        if not app_project.name.endswith(suffix):
            continue

        solution_prefix = app_project.name[: -len(suffix)]
        bl2_name = f"{solution_prefix}_bl2" if solution_prefix else "bl2"
        bl2_project = app_project.parent / bl2_name
        secure_names = (
            (f"{solution_prefix}_secure", f"{solution_prefix}_tfm_secure")
            if solution_prefix
            else ("secure", "tfm_secure")
        )
        for secure_name in secure_names:
            secure_project = app_project.parent / secure_name
            if secure_project.is_dir() and bl2_project.is_dir():
                return solution_prefix, secure_project, bl2_project

    raise ValueError(f"Could not find matching secure and BL2 projects for {app_project.name}")


def _set_value(root: ET.Element, tag: str, key: str, value: str) -> None:
    element = root.find(f".//{tag}[@key='{key}']")
    if element is None:
        raise ValueError(f"Launch template is missing {key}")
    element.set("value", value)


def _disable_trustzone_boundaries(root: ET.Element) -> None:
    key = "com.renesas.hardwaredebug.arm.jlink.setTZBoundaries"
    setting = root.find(f"./booleanAttribute[@key='{key}']")
    if setting is None:
        setting = ET.SubElement(root, "booleanAttribute", {"key": key})
    setting.set("value", "false")


def _workspace_file(project_name: str, build_config: str, filename: str) -> str:
    return f"${{workspace_loc:/{project_name}/{build_config}/{filename}}}"


def _launch_project_name(root: ET.Element) -> str | None:
    project_attribute = root.find(".//stringAttribute[@key='org.eclipse.cdt.launch.PROJECT_ATTR']")
    project_value = project_attribute.get("value", "") if project_attribute is not None else ""
    if not project_value:
        mapped_resources = root.find(".//listAttribute[@key='org.eclipse.debug.core.MAPPED_RESOURCE_PATHS']")
        mapped_project = mapped_resources.find("listEntry") if mapped_resources is not None else None
        project_value = mapped_project.get("value", "") if mapped_project is not None else ""
    if not project_value:
        return None

    project_value = re.sub(r"^\$\{workspace_loc:/?", "", project_value)
    project_value = project_value.rstrip("}/\\ ").replace("\\", "/").strip("/")
    return project_value.rsplit("/", 1)[-1] or None


def _set_project_device(
    root: ET.Element,
    app_project: Path,
    profile_path: Path,
    required: bool,
    workspace_root: Path | None = None,
    workspace_project_names: tuple[str, ...] | None = None,
) -> None:
    device_keys = (
        "com.renesas.cdt.core.targetDevice",
        "com.renesas.cdt.core.serverParam",
        "com.renesas.cdt.debug.ioview.dsf.registerSelection0",
        "com.renesas.hardwaredebug.boardName",
    )
    profiles = []
    accepted_project_names = {app_project.name}
    if workspace_project_names is not None:
        accepted_project_names.update(workspace_project_names)
    project_directories = [app_project]
    if workspace_root is not None:
        project_directories.extend(
            workspace_root / name for name in sorted(accepted_project_names) if name != app_project.name
        )
    launch_paths = []
    for directory in project_directories:
        launch_paths.extend(sorted(directory.glob("*.launch")))
    candidates = []
    metadata_launch_dir = None
    if workspace_root is not None:
        metadata_launch_dir = workspace_root / ".metadata" / ".plugins" / "org.eclipse.debug.core" / ".launches"
        if metadata_launch_dir.is_dir():
            launch_paths.extend(sorted(metadata_launch_dir.glob("*.launch")))

    for launch_path in launch_paths:
        if launch_path.name == TEMPLATE_LAUNCH_NAME or launch_path == profile_path:
            continue
        launch_root = ET.parse(launch_path).getroot()
        project_name = _launch_project_name(launch_root)
        target_attribute = launch_root.find(f".//stringAttribute[@key='{device_keys[0]}']")
        target_value = target_attribute.get("value", "") if target_attribute is not None else ""
        candidates.append(f"{launch_path.name}: project={project_name!r}, device={target_value!r}")
        if metadata_launch_dir is not None and launch_path.parent == metadata_launch_dir:
            if project_name not in accepted_project_names:
                continue
        settings = {key: launch_root.find(f".//stringAttribute[@key='{key}']") for key in device_keys}
        target = settings[device_keys[0]]
        if target is not None and target.get("value"):
            profiles.append(settings)

    if not profiles:
        if required:
            searched_directories = [str(directory) for directory in project_directories]
            if metadata_launch_dir is not None:
                searched_directories.append(str(metadata_launch_dir))
            raise ValueError(
                "A project debug launch profile with device settings is required. "
                + "Accepted projects: "
                + ", ".join(sorted(accepted_project_names))
                + ". Searched directories: "
                + "; ".join(searched_directories)
                + ". Candidates: "
                + ("; ".join(candidates) or "none")
            )
        return
    targets = {settings[device_keys[0]].get("value") for settings in profiles}
    if len(targets) != 1:
        raise ValueError("Project debug launch profiles specify conflicting target devices")
    for key, setting in profiles[0].items():
        if setting is None:
            if key in (
                "com.renesas.cdt.debug.ioview.dsf.registerSelection0",
                "com.renesas.hardwaredebug.boardName",
            ):
                continue
            raise ValueError(f"Project debug launch profile is missing {key}")
        _set_value(root, "stringAttribute", key, setting.get("value", ""))


def _read_partition_start(linker_info_path: Path, partition_name: str) -> int:
    macro_name = f"BSP_PARTITION_{partition_name}_START"
    pattern = re.compile(
        rf"^[ \t]*#[ \t]*define[ \t]+{re.escape(macro_name)}[ \t]+"
        r"\(?[ \t]*(0[xX][0-9A-Fa-f]+|[0-9]+)[uUlL]*[ \t]*\)?[ \t]*$",
        re.MULTILINE,
    )
    contents = linker_info_path.read_text(encoding="utf-8")
    addresses = {int(value, 0) for value in pattern.findall(contents)}
    if not addresses:
        raise ValueError(f"Partition start {macro_name} was not found in {linker_info_path}")
    if len(addresses) != 1:
        raise ValueError(f"Partition start {macro_name} has conflicting values in {linker_info_path}")
    return addresses.pop()


def _set_download_image_address(root: ET.Element, image_path: str, address: int) -> None:
    images = root.find(".//listAttribute[@key='com.renesas.cdt.launch.dsf.downloadImages']")
    if images is None:
        raise ValueError("Launch template is missing the downloadImages list")

    for entry in images.findall("listEntry"):
        fields = entry.get("value", "").split("|")
        if len(fields) > 4 and fields[0] == image_path:
            fields[4] = f"{address:08X}"
            entry.set("value", "|".join(fields))
            return

    raise ValueError(f"Launch profile is missing the signed image entry {image_path}")


def _set_program_binary_symbols_only(root: ET.Element) -> None:
    _set_value(root, "booleanAttribute", "org.eclipse.cdt.debug.gdbjtag.core.loadImage", "false")
    _set_value(root, "booleanAttribute", "org.eclipse.cdt.debug.gdbjtag.core.loadSymbols", "true")

    metadata = {
        "org.eclipse.dsf.launch.MEMORY_BLOCKS": (
            '<?xml version="1.0" encoding="UTF-8" standalone="no"?>'
            '<memoryBlockExpressionList context="reserved-for-future-use"/>'
        ),
        "process_factory_id": "org.eclipse.cdt.dsf.gdb.GdbProcessFactory",
    }
    for key, value in metadata.items():
        attribute = root.find(f"./stringAttribute[@key='{key}']")
        if attribute is None:
            attribute = ET.SubElement(root, "stringAttribute", {"key": key})
        attribute.set("value", value)

    images = root.find(".//listAttribute[@key='com.renesas.cdt.launch.dsf.downloadImages']")
    if images is None:
        raise ValueError("Launch profile is missing the downloadImages list")

    for entry in images.findall("listEntry"):
        if entry.get("value", "").split("|", 1)[0] == "":
            images.remove(entry)
    ET.SubElement(
        images,
        "listEntry",
        {"value": "|true|false|true|0|true|No core|INTERNAL_MEMORY||false"},
    )


def _set_download_images(
    root: ET.Element,
    app_project: Path,
    secure_project: Path,
    bl2_project: Path,
    build_config: str,
    app_elf: Path,
    app_signed: Path,
    secure_image_address: int,
    app_image_address: int,
) -> None:
    images = root.find(".//listAttribute[@key='com.renesas.cdt.launch.dsf.downloadImages']")
    if images is None:
        raise ValueError("Launch template is missing the downloadImages list")

    secure_elf = _workspace_file(secure_project.name, build_config, f"{secure_project.name}.elf")
    bl2_elf = _workspace_file(bl2_project.name, build_config, f"{bl2_project.name}.elf")
    secure_signed = _workspace_file(secure_project.name, build_config, f"{secure_project.name}.bin.signed")
    app_elf_path = _workspace_file(app_project.name, build_config, app_elf.name)
    app_signed_path = _workspace_file(app_project.name, build_config, app_signed.name)

    entries = [
        f"{secure_elf}|true|false|true|0|true|No core|INTERNAL_MEMORY||false",
        f"{bl2_elf}|true|true|true|0|true|No core|INTERNAL_MEMORY||false",
        f"{secure_signed}|true|false|false|{secure_image_address:08X}|true|No core|INTERNAL_MEMORY||true",
        f"{app_signed_path}|true|false|false|{app_image_address:08X}|true|No core|INTERNAL_MEMORY||true",
    ]
    for child in list(images):
        images.remove(child)
    for value in entries:
        ET.SubElement(images, "listEntry", {"value": value})

    _set_program_binary_symbols_only(root)
    _set_value(root, "stringAttribute", "org.eclipse.cdt.debug.gdbjtag.core.imageFileName", app_elf_path)
    _set_value(root, "stringAttribute", "org.eclipse.cdt.debug.gdbjtag.core.symbolsFileName", app_elf_path)
    _set_value(root, "booleanAttribute", "org.eclipse.cdt.debug.gdbjtag.core.useProjBinaryForImage", "false")
    _set_value(root, "booleanAttribute", "org.eclipse.cdt.debug.gdbjtag.core.useProjBinaryForSymbols", "true")
    _set_value(root, "stringAttribute", "org.eclipse.cdt.launch.PROGRAM_NAME", f"{build_config}/{app_elf.name}")
    _set_value(root, "stringAttribute", "org.eclipse.cdt.launch.PROJECT_ATTR", app_project.name)

    mapped_resources = root.find(".//listAttribute[@key='org.eclipse.debug.core.MAPPED_RESOURCE_PATHS']")
    if mapped_resources is None:
        raise ValueError("Launch template is missing its mapped project resource")
    for child in list(mapped_resources):
        mapped_resources.remove(child)
    ET.SubElement(mapped_resources, "listEntry", {"value": f"/{app_project.name}"})


def generate_launch_profile(app_project: Path, app_elf_path: Path, app_signed_path: Path) -> Path:
    app_project = app_project.resolve()
    app_elf_path = app_elf_path.resolve()
    app_signed_path = app_signed_path.resolve()
    if not app_project.is_dir():
        raise ValueError(f"Application project directory does not exist: {app_project}")

    solution_prefix, secure_project, bl2_project = _find_project_pair(app_project)
    build_config = app_elf_path.parent.name
    if build_config.lower() != "debug":
        raise ValueError(f"Expected a Debug app build, got {build_config}")

    linker_info_path = app_project / build_config / "bsp_linker_info.h"
    expected_files = (
        app_elf_path,
        app_signed_path,
        secure_project / build_config / f"{secure_project.name}.elf",
        secure_project / build_config / f"{secure_project.name}.bin.signed",
        bl2_project / build_config / f"{bl2_project.name}.elf",
        linker_info_path,
    )
    missing_files = [str(path) for path in expected_files if not path.is_file()]
    if missing_files:
        raise ValueError("Cannot create the TF-M debug profile; missing build artifacts: " + ", ".join(missing_files))

    secure_image_address = _read_partition_start(linker_info_path, "__BL_0_P_H")
    app_image_address = _read_partition_start(linker_info_path, "__BL_1_P_H")
    secure_signed_path = _workspace_file(secure_project.name, build_config, f"{secure_project.name}.bin.signed")
    app_signed_workspace_path = _workspace_file(app_project.name, build_config, app_signed_path.name)

    profile_name = (
        f"{solution_prefix} app Debug Solution SSD.launch" if solution_prefix else "app Debug Solution SSD.launch"
    )
    profile_path = app_project / profile_name
    if profile_path.exists():
        root = ET.parse(profile_path).getroot()
        _set_project_device(root, app_project, profile_path, required=False)
        _disable_trustzone_boundaries(root)
        _set_program_binary_symbols_only(root)
        _set_download_image_address(root, secure_signed_path, secure_image_address)
        _set_download_image_address(root, app_signed_workspace_path, app_image_address)
        ET.ElementTree(root).write(profile_path, encoding="UTF-8", xml_declaration=True)
        return profile_path

    project_template_path = app_project / TEMPLATE_LAUNCH_NAME
    template_path = project_template_path
    if not template_path.is_file() or template_path.stat().st_size == 0:
        template_path = Path(__file__).with_name("tfm_debug_launch.template.xml")
    if not template_path.is_file():
        raise ValueError(f"TF-M debug launch template was not found: {template_path}")

    root = ET.parse(template_path).getroot()
    _set_project_device(root, app_project, profile_path, required=template_path != project_template_path)
    _disable_trustzone_boundaries(root)
    _set_download_images(
        root,
        app_project,
        secure_project,
        bl2_project,
        build_config,
        app_elf_path,
        app_signed_path,
        secure_image_address,
        app_image_address,
    )
    ET.indent(root, space="    ")
    tree = ET.ElementTree(root)
    tree.write(profile_path, encoding="UTF-8", xml_declaration=True)
    return profile_path


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate a TF-M debug profile for a generated e2 studio solution.")
    parser.add_argument("--app-project", required=True, type=Path)
    parser.add_argument("--app-elf", required=True, type=Path)
    parser.add_argument("--app-signed", required=True, type=Path)
    args = parser.parse_args()

    try:
        profile = generate_launch_profile(args.app_project, args.app_elf, args.app_signed)
    except (OSError, ET.ParseError, ValueError) as error:
        print(f"TF-M debug profile generation skipped: {error}", file=sys.stderr)
        return 1

    print(f"Generated TF-M debug profile: {profile}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
