#!/usr/bin/env bash
# Builds and runs the Mac-side test of the Lilac effects (Ripple, Rings, the scene effects and Burst)
# against the patched source, with test/stub standing in for the firmware's RGB matrix. It runs
# with the address and undefined behavior sanitizers, so an out of bounds read fails it.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
src="$here/../ws/zmk/app/src/rgb"
mkdir -p "$here/build"
cp "$src/lilac_ripple.c" "$src/lilac_scenes.c" "$src/lilac_burst.c" "$src/lilac.h" "$here/build/"
cc -std=c11 -O1 -g -Wall -Wextra -Wno-unused-parameter -Werror -fsanitize=address,undefined \
    -fno-sanitize-recover=all -I "$here/stub" -I "$here" -I "$here/build" -o "$here/build/sim" \
    "$here/sim.c" "$here/build/lilac_ripple.c" "$here/build/lilac_scenes.c" \
    "$here/build/lilac_burst.c"
"$here/build/sim" "$@"
