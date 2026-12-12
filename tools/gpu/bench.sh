#!/bin/sh
# Time one export with the CPU and with the GPU, with the per-operator
# profile of each, then check that the two outputs agree.
#
# Usage: bench.sh <ART-cli> <raw> <out-dir> [<profile.arp>...]
#
# Run it on the machine with the GPU.  Each arm runs twice and the second run
# is reported, so the first one warms the caches (files, shaders, the Vulkan
# pipeline cache).  Without a profile the image is processed with neutral
# settings, which leaves the GPU little to do: pass the profile you edit
# with.
set -e
here=$(cd "$(dirname "$0")" && pwd)
cli=$1; raw=$2; out=$3; shift 3
profiles=""
for p in "$@"; do profiles="$profiles -p $p"; done
mkdir -p "$out"

run() {
    label=$1; shift
    env "$@" "$cli" -q -Y -t $profiles -o "$out/$label.tif" -c "$raw" \
        >/dev/null 2>&1
    start=$(date +%s.%N)
    env "$@" ART_PROFILE=1 "$cli" -q -Y -t $profiles -o "$out/$label.tif" \
        -c "$raw" >"$out/$label.log" 2>&1
    end=$(date +%s.%N)
    awk -v l="$label" -v a="$start" -v b="$end" \
        'BEGIN { printf "%-4s %6.2f s total\n", l, b - a }'
}

run cpu ART_GPU=0
run gpu ART_GPU=1
echo
echo "== CPU: slowest operators"
sed -n '/pipeline profile/,/TOTAL/p' "$out/cpu.log" | sed -n '4,13p'
echo
echo "== GPU: slowest operators"
sed -n '/pipeline profile/,/TOTAL/p' "$out/gpu.log" | sed -n '4,13p'
grep -h "^GPU" "$out/gpu.log" | sort -u || true
echo
echo "== CPU vs GPU output"
"$here/compare.sh" "$cli" "$raw" "$out/compare" "$@" || true
