#!/bin/bash
# jpk-lab-core 0.1.15 — RevCore.h tests (mix 0 bit-exact, measured RT60 near the setting, cuts, 44.1 kHz)
set -e
cd "$(dirname "$0")"
W=$(mktemp -d)
c++ -std=c++17 -O2 -Wall -Wextra -I../../src test_rev.cpp -o "$W/test_rev"
"$W/test_rev"
rm -rf "$W"
