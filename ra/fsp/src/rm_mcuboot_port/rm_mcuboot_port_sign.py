from math import ceil
import os
import re
import shutil
import subprocess
import sys

# Determine root of bootloader project to find related files
boot_project_root = os.path.abspath(os.path.join(os.path.abspath(os.path.dirname(__file__)), "../../../.."))

# Initialize an empty string for the message
message_str = ""
script_macros = {}


def _parse_defined_string(value: str) -> str:
    parsed = value.strip()
    if parsed.startswith("(") and parsed.endswith(")"):
        parsed = parsed[1:-1].strip()
    if len(parsed) >= 2 and parsed[0] == '"' and parsed[-1] == '"':
        parsed = parsed[1:-1]
    return parsed


def _read_cfg_macros(cfg_path: str) -> dict:
    macros = {}
    with open(cfg_path) as cfg_file:
        cfg_contents = cfg_file.read()
    for name, value in re.findall(
        r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)(?:[ \t]+([^\r\n]+))?[ \t]*$",
        cfg_contents,
        re.MULTILINE,
    ):
        macros[name] = _parse_defined_string(value or "")
    return macros


def _resolve_existing_paths(search_paths: list) -> list:
    found_paths = []
    base_dirs = [os.getcwd(), boot_project_root]

    for path in search_paths:
        candidates = [path]
        for base_dir in base_dirs:
            candidates.append(os.path.join(base_dir, path))

        for candidate in candidates:
            normalized = os.path.abspath(candidate)
            if os.path.exists(normalized) and normalized not in found_paths:
                found_paths.append(normalized)

    return found_paths


def _find_cfg_headers() -> list:
    # Search common generated-header locations relative to the signing working directory.
    search_paths = [
        "rm_mcuboot_port_cfg.h",
        os.path.join("fsp_cfg", "rm_mcuboot_port_cfg.h"),
        os.path.join("..", "fsp_cfg", "rm_mcuboot_port_cfg.h"),
        os.path.join("..", "rafw_cfg", "fsp_cfg", "rm_mcuboot_port_cfg.h"),
        os.path.join("..", "..", "fsp_cfg", "rm_mcuboot_port_cfg.h"),
        os.path.join("..", "..", "rafw_cfg", "fsp_cfg", "rm_mcuboot_port_cfg.h"),
        os.path.join("mcu-tools", "include", "mcuboot_config", "mcuboot_config.h"),
        os.path.join("rafw_cfg", "mcu-tools", "include", "mcuboot_config", "mcuboot_config.h"),
        os.path.join("..", "mcu-tools", "include", "mcuboot_config", "mcuboot_config.h"),
        os.path.join("..", "rafw_cfg", "mcu-tools", "include", "mcuboot_config", "mcuboot_config.h"),
        os.path.join("..", "..", "mcu-tools", "include", "mcuboot_config", "mcuboot_config.h"),
        os.path.join("..", "..", "rafw_cfg", "mcu-tools", "include", "mcuboot_config", "mcuboot_config.h"),
    ]
    return _resolve_existing_paths(search_paths)


def _find_bsp_cfg_header() -> str:
    search_paths = [
        "bsp_cfg.h",
        os.path.join("fsp_cfg", "bsp", "bsp_cfg.h"),
        os.path.join("..", "fsp_cfg", "bsp", "bsp_cfg.h"),
        os.path.join("..", "rafw_cfg", "fsp_cfg", "bsp", "bsp_cfg.h"),
        os.path.join("..", "..", "fsp_cfg", "bsp", "bsp_cfg.h"),
        os.path.join("..", "..", "rafw_cfg", "fsp_cfg", "bsp", "bsp_cfg.h"),
    ]
    resolved_paths = _resolve_existing_paths(search_paths)
    if resolved_paths:
        return resolved_paths[0]
    return ""


def _image_header_version_to_version_string(raw_value: str) -> str:
    image_header_version = int(raw_value, 0)
    major = image_header_version & 0xFF
    minor = (image_header_version >> 8) & 0xFF
    revision = (image_header_version >> 16) & 0xFF
    build = (image_header_version >> 24) & 0xFF
    if build:
        return f"{major}.{minor}.{revision}+{build}"
    return f"{major}.{minor}.{revision}"


def _extend_pythonpath(env: dict, paths: list) -> None:
    existing = [entry for entry in env.get("PYTHONPATH", "").split(os.pathsep) if entry]
    merged = []

    for path in paths + existing:
        normalized = os.path.abspath(path)
        if normalized not in merged:
            merged.append(normalized)

    env["PYTHONPATH"] = os.pathsep.join(merged)


def _generate_tfm_debug_launch_profile(input_file: str, signed_file: str, python: str) -> None:
    build_dir = os.path.dirname(os.path.abspath(input_file))
    if os.path.basename(build_dir).lower() != "debug":
        return

    app_project_root = os.path.dirname(build_dir)
    if not os.path.basename(app_project_root).endswith(("_app", "_tfm_app")):
        return

    project_name = os.path.basename(app_project_root)
    solution_prefix = (
        project_name[: -len("_tfm_app")] if project_name.endswith("_tfm_app") else project_name[: -len("_app")]
    )
    bl2_name = f"{solution_prefix}_bl2" if solution_prefix else "bl2"
    secure_names = (
        (f"{solution_prefix}_secure", f"{solution_prefix}_tfm_secure") if solution_prefix else ("secure", "tfm_secure")
    )
    if not os.path.isdir(os.path.join(os.path.dirname(app_project_root), bl2_name)) or not any(
        os.path.isdir(os.path.join(os.path.dirname(app_project_root), secure_name)) for secure_name in secure_names
    ):
        return

    launch_generator = os.path.join(os.path.dirname(__file__), "generate_tfm_debug_launch.py")
    if not os.path.isfile(launch_generator):
        return

    launch_result = subprocess.run(
        [
            python,
            launch_generator,
            "--app-project",
            app_project_root,
            "--app-elf",
            os.path.abspath(input_file),
            "--app-signed",
            os.path.abspath(signed_file),
        ],
        capture_output=True,
        text=True,
    )
    if launch_result.stdout:
        print(launch_result.stdout, end="")
    if launch_result.returncode != 0:
        print(launch_result.stderr, file=sys.stderr)


def _generate_mcuboot_debug_launch_profile(input_file: str, signed_file: str, python: str) -> None:
    build_dir = os.path.dirname(os.path.abspath(input_file))
    if os.path.basename(build_dir).lower() != "debug":
        return

    app_project_root = os.path.dirname(build_dir)
    workspace_root = os.path.dirname(app_project_root)
    if not any(
        os.path.isdir(os.path.join(workspace_root, project_name))
        and (project_name in ("mcuboot", "mcuboot_project") or project_name.endswith(("_mcuboot", "_mcuboot_project")))
        for project_name in os.listdir(workspace_root)
    ):
        return

    launch_generator = os.path.join(os.path.dirname(__file__), "generate_mcuboot_debug_launch.py")
    if not os.path.isfile(launch_generator):
        return

    launch_result = subprocess.run(
        [
            python,
            launch_generator,
            "--app-project",
            app_project_root,
            "--app-elf",
            os.path.abspath(input_file),
            "--app-signed",
            os.path.abspath(signed_file),
        ],
        capture_output=True,
        text=True,
    )
    if launch_result.stdout:
        print(launch_result.stdout, end="")
    if launch_result.returncode != 0:
        print(launch_result.stderr, file=sys.stderr)


def _resolve_imgtool_scripts_roots(search_roots: list) -> list:
    # imgtool is importable when PYTHONPATH contains the MCUboot scripts directory.
    candidate_suffixes = [
        ".",
        os.path.join("ra", "mcu-tools", "MCUboot", "scripts"),
        os.path.join("packs", "flex", "companions", "mcuboot", "files", "ra", "mcu-tools", "MCUboot", "scripts"),
    ]

    resolved = []
    for root in search_roots:
        if not root:
            continue
        root_abs = os.path.abspath(root)
        for suffix in candidate_suffixes:
            scripts_dir = os.path.abspath(os.path.join(root_abs, suffix))
            if os.path.isdir(os.path.join(scripts_dir, "imgtool")) and scripts_dir not in resolved:
                resolved.append(scripts_dir)

    return resolved


mcuboot_cfg_macros = {}
cfg_header_paths = _find_cfg_headers()
for cfg_header_path in cfg_header_paths:
    mcuboot_cfg_macros.update(_read_cfg_macros(cfg_header_path))

bsp_cfg_macros = {}
bsp_cfg_header_path = _find_bsp_cfg_header()
if bsp_cfg_header_path:
    bsp_cfg_macros = _read_cfg_macros(bsp_cfg_header_path)

# Make sure python3 is used
if not sys.version_info >= (3, 3):
    print(
        "ERROR: The MCUboot signing script requires version Python version 3.3 or later. The python command can be modified in the MCUboot properties. Current Python version used is:\n"
        + sys.version
    )
    sys.exit(1)

# Determine version
if "-v" in sys.argv or "--version" in sys.argv:
    # Do nothing, version is passed from Apps configs
    pass
else:
    bsp_image_header_version = bsp_cfg_macros.get("BSP_CFG_IMAGE_HEADER_VERSION", "")
    if bsp_image_header_version:
        mcuboot_image_version = _image_header_version_to_version_string(bsp_image_header_version)
        sys.argv.insert(sys.argv.index("sign") + 1, "--version")
        sys.argv.insert(sys.argv.index("sign") + 2, mcuboot_image_version)
        message_str = (
            "Packaging application image with version from BSP_CFG_IMAGE_HEADER_VERSION: " + mcuboot_image_version
        )
    else:
        # Version missing
        print(
            'ERROR: The application image version must be defined. Pass version using "-v" or "--version", or set BSP_CFG_IMAGE_HEADER_VERSION in bsp_cfg.h.',
            file=sys.stderr,
        )
        sys.exit(1)

# Determine key
mcuboot_image_signing_key = mcuboot_cfg_macros.get("RM_MCUBOOT_PORT_CFG_SIGNING_KEY_PATH", "")
mcuboot_unsigned_image = "MCUBOOT_SIGN_NONE" in mcuboot_cfg_macros

if mcuboot_unsigned_image:
    if "-k" in sys.argv or "--key" in sys.argv or mcuboot_image_signing_key:
        print(
            "ERROR: A signing key must not be configured when MCUboot Signature Type is None.",
            file=sys.stderr,
        )
        sys.exit(1)
    message_str += " with no image signature"
elif mcuboot_image_signing_key:
    # Resolve the configured path from the signing working directory or BL2 project root.
    signing_key_paths = [path for path in _resolve_existing_paths([mcuboot_image_signing_key]) if os.path.isfile(path)]
    if signing_key_paths:
        mcuboot_image_signing_key = signing_key_paths[0]
    else:
        print(
            "ERROR: Could not find signing key configured by RM_MCUBOOT_PORT_CFG_SIGNING_KEY_PATH: "
            + mcuboot_image_signing_key,
            file=sys.stderr,
        )
        sys.exit(1)
    # Add key to command line
    if "-k" in sys.argv or "--key" in sys.argv:
        print(
            "ERROR: Remove -k and --key from Signing Options > Custom and Signing Options; configure the signing key in the MCUboot stack properties.",
            file=sys.stderr,
        )
        sys.exit(1)
    else:
        sys.argv.insert(sys.argv.index("sign") + 1, "--key")
        sys.argv.insert(sys.argv.index("sign") + 2, mcuboot_image_signing_key)
        message_str += " and key from the MCUboot stack property: " + mcuboot_image_signing_key
else:
    print(
        "\x1b[93mWARNING: No MCUboot signing key was provided. Configure RM_MCUBOOT_PORT_CFG_SIGNING_KEY_PATH in the MCUboot stack properties.\x1b[0m",
        file=sys.stderr,
    )
    sys.exit(1)

# Determine public key format
mcuboot_image_key_format = mcuboot_cfg_macros.get("RM_MCUBOOT_PORT_CFG_SIGNING_KEY_FORMAT", "")
if "--public-key-format" in sys.argv:
    print(
        "ERROR: Remove --public-key-format from Signing Options > Custom and Signing Options; configure the Public Key Format MCUboot stack property instead.",
        file=sys.stderr,
    )
    sys.exit(1)

sys.argv.insert(sys.argv.index("sign") + 1, "--public-key-format")
sys.argv.insert(sys.argv.index("sign") + 2, mcuboot_image_key_format)
message_str += " and public key format from the MCUboot stack property: " + mcuboot_image_key_format

# Determine Encryption key
mcuboot_image_enc_key = mcuboot_cfg_macros.get("RM_MCUBOOT_PORT_CFG_ENCRYPTION_KEY_PATH", "")

if mcuboot_image_enc_key:
    # Verify the key exists
    if not os.path.exists(mcuboot_image_enc_key):
        print(
            "ERROR: Could not find encryption key configured by RM_MCUBOOT_PORT_CFG_ENCRYPTION_KEY_PATH: "
            + mcuboot_image_enc_key,
            file=sys.stderr,
        )
        sys.exit(1)
    # Add key to command line
    if "-E" in sys.argv or "--encrypt" in sys.argv:
        print(
            "ERROR: Remove -E and --encrypt from Signing Options > Custom and Signing Options; configure the encryption key in the MCUboot stack properties.",
            file=sys.stderr,
        )
        sys.exit(1)
    else:
        sys.argv.insert(sys.argv.index("sign") + 1, "--encrypt")
        sys.argv.insert(sys.argv.index("sign") + 2, mcuboot_image_enc_key)
        message_str += " and encryption key from the MCUboot stack property: " + mcuboot_image_enc_key
        # Updated the file extension to include encrypted
        output_file = sys.argv[-1]
        output_file = output_file + ".encrypted"
        sys.argv[-1] = output_file
else:
    print(" ")

# Determine if the input file is .elf or binary format
input_file = sys.argv[-2]
if not os.path.exists(input_file):
    print("ERROR: Could not find input file: " + input_file, file=sys.stderr)
    sys.exit(1)
with open(input_file, "rb") as f:
    contents = f.read(4)
    if b"\x7fELF" == contents:
        # This is an ELF file. Convert it to binary.

        # Determine conversion tool
        conversion_tool_override = os.getenv("MCUBOOT_APP_BIN_CONVERTER")
        if conversion_tool_override is not None:
            conversion_tool = conversion_tool_override
            if not os.path.exists(conversion_tool):
                print(
                    "ERROR: Could not find conversion tool set in MCUBOOT_APP_BIN_CONVERTER: " + conversion_tool,
                    file=sys.stderr,
                )
                sys.exit(1)
        elif shutil.which("arm-none-eabi-objcopy") is not None:
            conversion_tool = "arm-none-eabi-objcopy"
        elif shutil.which("llvm-objcopy") is not None:
            conversion_tool = "llvm-objcopy"
        elif shutil.which("fromelf") is not None:
            conversion_tool = "fromelf"
        elif shutil.which("ielftool") is not None:
            conversion_tool = "ielftool"
        else:
            print(
                "ERROR: Conversion tool not found. Add objcopy, arm-none-eabi-objcopy, fromelf, or ielftool to PATH or define the full path in MCUBOOT_APP_BIN_CONVERTER.",
                file=sys.stderr,
            )
            sys.exit(1)

        # Determine conversion command line
        input_file_no_ext, _ = os.path.splitext(input_file)
        temp_unsigned_binary = input_file_no_ext + ".temp.bin"
        if "objcopy" in conversion_tool:
            conversion_command = [conversion_tool, "-O", "binary", input_file, temp_unsigned_binary]
        elif "fromelf" in conversion_tool:
            conversion_command = [conversion_tool, "--bin" "--output=" + temp_unsigned_binary, input_file]
        elif "ielftool" in conversion_tool:
            conversion_command = [conversion_tool, "--bin", input_file, temp_unsigned_binary]
        else:
            print(
                "ERROR: Conversion tool not supported. The converter must be objcopy, arm-none-eabi-objcopy, fromelf, or ielftool.",
                file=sys.stderr,
            )
            sys.exit(1)

        # Convert ELF to binary.
        subprocess.check_output(conversion_command)
        if not os.path.exists(temp_unsigned_binary):
            print("ERROR: Conversion from elf to binary failed.", file=sys.stderr)
            sys.exit(1)

        # Update command line to pass binary instead of elf file to the signing script
        sys.argv[-2] = temp_unsigned_binary

# Load bsp_linker_info.h and parse the header and slot sizes.
if not os.path.exists("bsp_linker_info.h"):
    print("ERROR: bsp_linker_info.h could not be found.", file=sys.stderr)
    sys.exit(1)
with open("bsp_linker_info.h") as f:
    linker_h = f.read()

sign_script_block: re.Match = re.search(r"^\#ifdef SIGN_SCRIPT_PY\n((?:\#define .+\n)*)\#endif", linker_h, re.MULTILINE)
if sign_script_block:
    captured_defines = sign_script_block.group(1)
    print("Captured Defines:")
    print(captured_defines)
else:
    print("No matching block found.")

# Check if a match was found
if sign_script_block:
    # Get the captured content (the #define lines)
    define_lines = sign_script_block.group(1)  # group(1) contains the content of the first capturing group

    # Now use re.findall() on the extracted string
    script_macros = dict(
        re.findall(r"^\#define (?P<name>[A-Za-z_][A-Za-z0-9_]*) (?P<value>.+)$", define_lines, re.MULTILINE)
    )

if "HEADER_SIZE" not in script_macros:
    print("ERROR: Could not find HEADER_SIZE macro in bsp_linker_info.h.", file=sys.stderr)
    sys.exit(1)
if "SLOT_SIZE" not in script_macros:
    print("ERROR: Could not find SLOT_SIZE macro in bsp_linker_info.h.", file=sys.stderr)
    sys.exit(1)
# Prepare the arguments to insert
new_args = [
    "--header-size",
    script_macros["HEADER_SIZE"],
    "--slot-size",
    script_macros["SLOT_SIZE"],
]

# Grab the erase sector sizes from the existing command line arguments to produce the --max-sectors argument.
if "--flash_erase_size_bytes" not in sys.argv:
    print("ERROR: --flash_erase_size_bytes argument not found.", file=sys.stderr)
    sys.exit(1)
i_min_erase_size = sys.argv.index("--flash_erase_size_bytes")
sector_size = int(sys.argv[i_min_erase_size + 1], 0)

# Remove the sector size arguments
sys.argv.pop(i_min_erase_size)
sys.argv.pop(i_min_erase_size)

# Add the --max-sectors argument
max_sectors = ceil(int(script_macros["SLOT_SIZE"], 0) / sector_size)
new_args.extend(["--max-sectors", str(max_sectors)])

# Insert the new arguments into sys.argv after the script name and operation argument (at index 2)
for arg in reversed(new_args):  # Insert in reverse order to maintain correct final order
    sys.argv.insert(2, arg)

public_key_format = None
if "--public-key-format" in sys.argv:
    public_key_format_index = sys.argv.index("--public-key-format")
    if public_key_format_index + 1 >= len(sys.argv):
        print("ERROR: --public-key-format argument has no value.", file=sys.stderr)
        sys.exit(1)
    public_key_format = sys.argv[public_key_format_index + 1]
script_path = boot_project_root + "/ra/fsp/src/rm_mcuboot_port/custom_crypto_stacks/protected_mode/scripts/pm_sign.py"

if not os.path.exists(script_path):
    print("ERROR: Signing tool script not found: " + script_path, file=sys.stderr)
    sys.exit(1)

if __name__ == "__main__":
    python = sys.executable
    command_env = os.environ.copy()

    imgtool_override = os.getenv("MCUBOOT_IMGTOOL_PATH")
    if imgtool_override:
        override_path = os.path.abspath(imgtool_override)
        if os.path.isdir(os.path.join(override_path, "imgtool")):
            imgtool_roots = [override_path]
        else:
            print(
                "ERROR: MCUBOOT_IMGTOOL_PATH must point to an MCUboot scripts directory containing imgtool.",
                file=sys.stderr,
            )
            sys.exit(1)
    else:
        imgtool_roots = _resolve_imgtool_scripts_roots(
            [
                os.getcwd(),
                boot_project_root,
                os.path.dirname(script_path),
                os.path.dirname(__file__),
            ]
        )

    if imgtool_roots:
        _extend_pythonpath(command_env, imgtool_roots)
        message_str_with_path = message_str + " and imgtool path auto-configured"
    else:
        message_str_with_path = message_str

    print(message_str_with_path)
    print(python + " " + script_path + " " + " ".join(sys.argv[1:]))
    command = [python, script_path] + sys.argv[1:]
    result = subprocess.run(command, capture_output=True, text=True, env=command_env)
    if result.returncode != 0:
        print(f"ERROR: pm_sign failed: {result.stderr}", file=sys.stderr)
    elif input_file.lower().endswith(".elf"):
        _generate_tfm_debug_launch_profile(input_file, sys.argv[-1], python)
        _generate_mcuboot_debug_launch_profile(input_file, sys.argv[-1], python)

    sys.exit(result.returncode)
