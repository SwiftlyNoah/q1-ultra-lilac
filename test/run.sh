#!/usr/bin/env bash
# Builds and runs the Mac-side test of Lilac Ripple and Lilac Rings against the patched source,
# with test/stub standing in for the firmware's RGB matrix.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$here/build"
cp "$here/../ws/zmk/app/src/rgb/lilac_ripple.c" "$here/build/"
cc -std=c11 -O1 -Wall -Werror -I "$here/stub" -I "$here" -o "$here/build/sim" "$here/sim.c" "$here/build/lilac_ripple.c"
"$here/build/sim"
