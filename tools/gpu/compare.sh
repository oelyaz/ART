#!/bin/sh
# Export one image with the CPU and with the GPU and compare the results.
#
# Usage: compare.sh <ART-cli> <raw> <out-dir> <profile.arp>...
#
# The GPU run poisons the CPU copy of every GPU-resident image
# (ART_GPU_DEBUG=poison), so a missing sync shows up as NaN in the output
# instead of as stale pixels.  Set ART_VULKAN_ALLOW_SOFTWARE=1 to test on a
# software Vulkan driver such as lavapipe, and ART_DIFF_THRESHOLD to change
# the per-sample tolerance (default 0.002 on a 0..1 scale).
#
# Exit status: 0 when every sample is within the tolerance, 1 otherwise.
set -e
here=$(cd "$(dirname "$0")" && pwd)
cli=$1; raw=$2; out=$3; shift 3
diff="$out/tiffdiff"
mkdir -p "$out"
if [ ! -x "$diff" ]; then
    cc -O2 -o "$diff" "$here/tiffdiff.c" \
        $(pkg-config --cflags --libs libtiff-4 2>/dev/null || echo -ltiff) -lm
fi
profiles=""
for p in "$@"; do profiles="$profiles -p $p"; done
ART_GPU=0 "$cli" -q -Y -t -b32 $profiles -o "$out/cpu.tif" -c "$raw" >/dev/null
ART_GPU=1 ART_GPU_DEBUG=poison "$cli" -q -Y -t -b32 $profiles \
    -o "$out/gpu.tif" -c "$raw" 2>&1 | grep -i "^GPU" || true
"$diff" "$out/cpu.tif" "$out/gpu.tif" "${ART_DIFF_THRESHOLD:-0.002}"
