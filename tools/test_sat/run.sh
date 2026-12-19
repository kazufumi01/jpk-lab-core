#!/bin/bash
# jpk-lab-core 0.1.14 — SatCore.h tests (drive 0 bit-identical, unit small-signal gain, harmonics by type, AddedMeter, aliasing)
set -e
cd "$(dirname "$0")"
W=$(mktemp -d)
c++ -std=c++17 -O2 -Wall -Wextra -I../../src test_sat.cpp -o "$W/test_sat"
"$W/test_sat"
rm -rf "$W"
