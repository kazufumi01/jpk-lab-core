#!/bin/bash
# jpk-lab-core 0.1.12 — EqCore.h / SpectrumAnalyzer.h tests (flat is bit-identical, measured response = formula, spectrum level, smoothing)
set -e
cd "$(dirname "$0")"
W=$(mktemp -d)
c++ -std=c++17 -O2 -Wall -Wextra -I../../src test_eq.cpp -o "$W/test_eq"
"$W/test_eq"
rm -rf "$W"
