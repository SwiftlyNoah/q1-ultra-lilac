#!/usr/bin/env bash
# Builds Keychron's Q1 Ultra 8K ANSI firmware (ZMK, Realtek RTL8762G) with the
# Lilac Ripple effect, and the stock firmware from the same tree for comparison.
#
#   ./build.sh setup    fetch the sources and a local toolchain (once)
#   ./build.sh          build both images into out/
#
# Everything stays inside this folder: .venv (west, cmake, ninja), .sdk (Zephyr
# SDK 0.16.8, arm-zephyr-eabi only), ws (the west workspace), build, out.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
ZMK_REPO=https://github.com/Keychron/zmk.git
ZMK_BRANCH=rtl8762g
ZMK_COMMIT=7f8d16732a3782e237915bff30a1f67de09268b7
# Keychron's manifest follows branches (zephyr rtl87x2g, hal_realtek 2.4G); these are the
# commits the released image was built from.
ZEPHYR_COMMIT=2c11634850f7d6b04e55a253d4506a6e7c8bd673
HAL_REALTEK_COMMIT=3c8e0bf787d80bc98c0fe4041f660ee1bf091206
SDK_VERSION=0.16.8
SDK_DIR="$ROOT/.sdk/zephyr-sdk-$SDK_VERSION"
WS="$ROOT/ws/zmk"
SHIELD=keychron_q1_ultra_ansi
BOARD=keychron

setup() {
    for tool in uv git curl tar; do
        command -v "$tool" >/dev/null || { echo "build.sh needs $tool" >&2; exit 1; }
    done
    if [ ! -d "$ROOT/.venv" ]; then
        uv venv --python 3.12 "$ROOT/.venv"
        VIRTUAL_ENV="$ROOT/.venv" uv pip install west cmake ninja
    fi
    # shellcheck disable=SC1091
    . "$ROOT/.venv/bin/activate"

    if [ ! -d "$SDK_DIR/arm-zephyr-eabi" ]; then
        mkdir -p "$ROOT/.sdk"
        local base="https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v$SDK_VERSION"
        local arch
        case "$(uname -s)-$(uname -m)" in
            Darwin-arm64) arch=macos-aarch64 ;;
            Darwin-x86_64) arch=macos-x86_64 ;;
            Linux-x86_64) arch=linux-x86_64 ;;
            Linux-aarch64) arch=linux-aarch64 ;;
            *) echo "unsupported host" >&2; exit 1 ;;
        esac
        curl -fsSL "$base/zephyr-sdk-${SDK_VERSION}_${arch}_minimal.tar.xz" | tar xJ -C "$ROOT/.sdk"
        curl -fsSL "$base/toolchain_${arch}_arm-zephyr-eabi.tar.xz" | tar xJ -C "$SDK_DIR"
    fi

    if [ ! -d "$WS/.git" ]; then
        mkdir -p "$ROOT/ws"
        git clone --branch "$ZMK_BRANCH" "$ZMK_REPO" "$WS"
    fi
    git -C "$WS" checkout -q "$ZMK_COMMIT"
    git -C "$WS" apply --check "$ROOT/patches/lilac-ripple.patch" 2>/dev/null &&
        git -C "$WS" apply "$ROOT/patches/lilac-ripple.patch"
    local manifest="$WS/app/west.yml"
    sed "s/revision: rtl87x2g/revision: $ZEPHYR_COMMIT/" "$manifest" >"$manifest.tmp"
    mv "$manifest.tmp" "$manifest"
    (cd "$WS" && { [ -d .west ] || west init -l app; } && west update)
    local hal="$WS/modules/hal/realtek"
    git -C "$hal" cat-file -e "$HAL_REALTEK_COMMIT^{commit}" 2>/dev/null ||
        git -C "$hal" fetch -q origin "$HAL_REALTEK_COMMIT"
    git -C "$hal" checkout -q "$HAL_REALTEK_COMMIT"
    VIRTUAL_ENV="$ROOT/.venv" uv pip install -r "$WS/zephyr/scripts/requirements-base.txt"
}

build_one() {
    local name=$1
    shift
    (cd "$WS/app" && west build -p -d "$ROOT/build/$name" -b "$BOARD" -- -DSHIELD="$SHIELD" "$@")
    mkdir -p "$ROOT/out"
    cp "$ROOT/build/$name/zephyr/zmk.bin" "$ROOT/out/q1-ultra-8k-ansi-$name.bin"
    cp "$ROOT/build/$name/zephyr/zmk.elf" "$ROOT/out/q1-ultra-8k-ansi-$name.elf"
}

build() {
    # shellcheck disable=SC1091
    . "$ROOT/.venv/bin/activate"
    export ZEPHYR_TOOLCHAIN_VARIANT=zephyr ZEPHYR_SDK_INSTALL_DIR="$SDK_DIR"
    # Keychron's header tool (it fills the image header's SHA-256) is checked in
    # without its execute bit.
    chmod +x "$WS"/app/tools/prepend_header/*/prepend_header
    build_one stock
    build_one lilac -DEXTRA_CONF_FILE="$ROOT/lilac.conf"
    ls -l "$ROOT/out"
}

case "${1:-build}" in
    setup) setup ;;
    build) build ;;
    *) echo "usage: $0 [setup|build]" >&2; exit 2 ;;
esac
