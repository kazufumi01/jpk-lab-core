#!/bin/bash
# jpk-lab-core 0.1.6 — Compressor.h / DynMeter.h tests (T1 transparent, T2 same as comp::Core, T3 same as the Web notes, T4 sample rates, T6 monotonic metrics).
# Needs a C++17 compiler; T3 also needs node. CompCore.h is read from CompAnatomyLab2_dev (reference only, never copied).
set -e
cd "$(dirname "$0")"
HERE=$(pwd)
CORE=../../src
REF=${COMP_REF:-$HOME/Developer/CompAnatomyLab2_dev/Source}
W=$(mktemp -d)
c++ -std=c++17 -O2 -Wall -Wextra -I"$CORE" -I"$REF" test_dyn.cpp -o "$W/test_dyn"
"$W/test_dyn"
if command -v node >/dev/null; then
  c++ -std=c++17 -O2 -I"$CORE" gen_web_input.cpp -o "$W/gen" && (cd "$W" && ./gen && node "$HERE/web_compare.js")
else echo "T3 skipped (node not found)"; fi
rm -rf "$W"
