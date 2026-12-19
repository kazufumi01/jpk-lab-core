#!/bin/bash
# jpk-lab-core 0.1.16 — DelayCore.h tests (mix 0 bit-exact, repeat counts, cuts, time changes)
set -e
cd "$(dirname "$0")"
W=$(mktemp -d)
c++ -std=c++17 -O2 -Wall -Wextra -I../../src test_dly.cpp -o "$W/test_dly"
"$W/test_dly"
rm -rf "$W"
