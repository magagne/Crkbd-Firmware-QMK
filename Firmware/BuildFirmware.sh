#!/bin/bash

set -euo pipefail

# QMK-Firmware firmware builder
# Default target: crkbd/rev4_1/standard:vial
#
# Native QMK build — no Docker.
# Uses the Arm GNU Toolchain 15.3 explicitly.
# All paths are derived from the script's location.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

QMK_DIR="$REPO_DIR/src/vial-qmk"
FIRMWARE_DIR="$SCRIPT_DIR"

if (( $# > 1 )); then
    echo "Usage: $0 [rev4_1/standard|rev4_1/mini|rev5_0/standard|rev5_0/mini]" >&2
    exit 2
fi

revision="${1-rev4_1/standard}"
[[ "$revision" != rev4_1 ]] || revision=rev4_1/standard
case "$revision" in
    rev4_1/mini)     KEYMAP=vial_mini;      extension=uf2 ;;
    rev4_1/standard) KEYMAP=vial;           extension=uf2 ;;
    rev5_0/standard) KEYMAP=vial_rev5;      extension=bin ;;
    rev5_0/mini)     KEYMAP=vial_rev5_mini; extension=bin ;;
    *) echo "Unknown Corne revision: $revision" >&2; exit 2 ;;
esac
BUILD_TARGET="crkbd/$revision"
if [[ ! -d "$QMK_DIR/keyboards/$BUILD_TARGET" || ! -d "$QMK_DIR/keyboards/crkbd/keymaps/$KEYMAP" ]]; then
    echo "The $BUILD_TARGET:$KEYMAP port is not installed in this checkout." >&2
    exit 1
fi

FIRMWARE_NAME="${BUILD_TARGET//\//_}_${KEYMAP}.$extension"
FIRMWARE_SOURCE="$QMK_DIR/.build/$FIRMWARE_NAME"
ROOT_FIRMWARE="$QMK_DIR/$FIRMWARE_NAME"

# An explicit yes/no environment setting overrides the saved profile for one build.
if [[ -z ${PLOOPY_ENABLE+x} ]]; then
    if ! ploopy_profile="$(git config --file "$SCRIPT_DIR/Parameters.conf" --get-all Ploopy.IsEnabled)"; then
        echo "ERROR: Missing or invalid [Ploopy] IsEnabled in Parameters.conf." >&2
        exit 1
    fi
    case "$ploopy_profile" in
        ON)  PLOOPY_ENABLE=yes ;;
        OFF) PLOOPY_ENABLE=no ;;
        *) echo "ERROR: [Ploopy] IsEnabled in Parameters.conf must be ON or OFF." >&2; exit 1 ;;
    esac
fi
case "$PLOOPY_ENABLE" in
    yes|no) ;;
    *) echo "ERROR: PLOOPY_ENABLE must be yes or no." >&2; exit 1 ;;
esac

ARM_GCC="${ARM_GCC:-}"

if [[ -z "$ARM_GCC" ]]; then
    DEFAULT_ARM_GCC="/Applications/ArmGNUToolchain/15.3.rel2/arm-none-eabi/bin/arm-none-eabi-gcc"

    if [[ -x "$DEFAULT_ARM_GCC" ]]; then
        ARM_GCC="$DEFAULT_ARM_GCC"
    else
        ARM_GCC="$(command -v arm-none-eabi-gcc || true)"
    fi
fi

if [[ -z "$ARM_GCC" || ! -x "$ARM_GCC" ]]; then
    echo "ERROR: arm-none-eabi-gcc was not found."
    echo "Please install the Arm GNU Toolchain 15.3.Rel1 and set ARM_GCC or add it to PATH."
    exit 1
fi

ARM_GCC_VERSION="$("$ARM_GCC" --version | head -n 1)"

if [[ "$ARM_GCC_VERSION" != *"15.3.1"* &&
      "$ARM_GCC_VERSION" != *"16.2.0"* ]]; then
    echo "ERROR: Unsupported Arm GNU Toolchain version; expected GCC 15.3.1 or 16.2.0."
    echo "Detected:"
    echo "  $ARM_GCC_VERSION"
    echo "Compiler:"
    echo "  $ARM_GCC"
    exit 1
fi

ARM_TOOLCHAIN="$(dirname "$ARM_GCC")"
printf '\n=== QMK-FIRMWARE BUILD ===\n\n'
echo "→ Arm GNU Toolchain:"
"$ARM_TOOLCHAIN/arm-none-eabi-gcc" --version | head -n 1

echo "→ QMK directory:"
echo "  $QMK_DIR"

echo "→ Ploopy enabled: $PLOOPY_ENABLE"
echo "→ Building $BUILD_TARGET:$KEYMAP..."
echo

rm -f "$FIRMWARE_SOURCE"
rm -f "$ROOT_FIRMWARE"

cd "$QMK_DIR"

# QMK is vendored inside this repository, whose shared keymap submodule is
# outside the QMK tree. QMK's submodule sync assumes it owns the Git root.
PATH="$ARM_TOOLCHAIN:$PATH" make PLOOPY_ENABLE="$PLOOPY_ENABLE" SKIP_GIT=yes "$BUILD_TARGET:$KEYMAP"

echo
echo "→ Checking firmware output..."

if [[ ! -f "$FIRMWARE_SOURCE" ]]; then
    echo
    echo "ERROR: Build completed but the expected firmware was not found:"
    echo "  $FIRMWARE_SOURCE"
    echo
    echo "Available firmware files in .build:"
    find "$QMK_DIR/.build" -maxdepth 1 -type f -name "*.$extension" -print 2>/dev/null || true
    exit 1
fi

cp "$FIRMWARE_SOURCE" "$FIRMWARE_DIR/$FIRMWARE_NAME"

# QMK may copy a firmware file into its own root.
# Keep the repository root clean.
rm -f "$ROOT_FIRMWARE"

echo "→ Firmware copied to:"
echo "  $FIRMWARE_DIR/$FIRMWARE_NAME"

echo
echo "=== BUILD COMPLETE ==="
echo

ls -lh "$FIRMWARE_DIR/$FIRMWARE_NAME"
