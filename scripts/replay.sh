#!/bin/sh
# Compare regenerated files without modifying the supplied results.
set -eu
cd "$(dirname "$0")/.."
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
export LC_ALL=C
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-4}
mode=${1:-quick}
case "$mode" in
  quick|full) ;;
  *) echo 'Usage: sh scripts/replay.sh [quick|full]' >&2; exit 2 ;;
esac
python3 scripts/base.py >"$scratch/base.json"
cmp "$scratch/base.json" results/base.json
python3 scripts/check.py >"$scratch/check.json"
cmp "$scratch/check.json" results/check.json
if [ "$mode" = full ]; then
    for name in extend pairs later; do
        "${CXX:-g++}" -O3 -std=c++17 -fopenmp "scripts/$name.cpp" -o "$scratch/$name"
    done
    "$scratch/extend" >"$scratch/extension.tsv"
    cmp "$scratch/extension.tsv" results/extension.tsv
    "$scratch/extend" upper >"$scratch/upper.tsv"
    cmp "$scratch/upper.tsv" results/upper.tsv
    "$scratch/pairs" >"$scratch/pairs.tsv"
    cmp "$scratch/pairs.tsv" results/pairs.tsv
    "$scratch/later" >"$scratch/later-sample.tsv"
    cmp "$scratch/later-sample.tsv" results/later-sample.tsv
fi
echo "All files in the $mode replay agree."
