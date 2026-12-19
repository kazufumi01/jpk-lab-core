#!/bin/bash
# jpk-lab-core 0.1.21 — VU calibration (0 VU = -18 dBFS RMS sine) and ballistics test. Also checks MSN010's own copy (BridgeDSP.h) if present.
set -e
cd "$(dirname "$0")"
W=$(mktemp -d)
B="$HOME/Developer/MeterBridge/Source"
EXTRA=""
if [ -f "$B/BridgeDSP.h" ]; then EXTRA="-DWITH_BRIDGE -I$B"; fi
c++ -std=c++17 -O2 -Wall -Wextra -I../../src $EXTRA test_vu.cpp -o "$W/test_vu"
"$W/test_vu"
rm -rf "$W"
