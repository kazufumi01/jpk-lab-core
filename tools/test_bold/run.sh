#!/bin/bash
# boldTerms テスト。通常: ./run.sh   ASan+UBSan: ./run.sh asan   製品の vendor コピーを試す: SRC=<製品>/ThirdParty/jpk-lab-core/src ./run.sh asan
set -e
cd "$(dirname "$0")"
[ -n "$DEVELOPER_DIR" ] || { [ -d /Applications/Xcode.app/Contents/Developer ] && export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer; }
B=build; EXTRA=""
[ "$1" = asan ] && { B=build_asan; EXTRA="-DASAN=ON"; }
[ -n "$SRC" ] && EXTRA="$EXTRA -DSRC=$SRC" && B="${B}_$(basename $(dirname $(dirname $(dirname $SRC))))"
cmake -B $B -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=$(xcrun -f clang) -DCMAKE_CXX_COMPILER=$(xcrun -f clang++) \
  -DCMAKE_OSX_SYSROOT=$(xcrun --show-sdk-path) -DCMAKE_OSX_ARCHITECTURES=$(uname -m) $EXTRA > $B.cmake.log
cmake --build $B -j$(sysctl -n hw.ncpu) > $B.build.log 2>&1 || { tail -30 $B.build.log; exit 1; }
ASAN_OPTIONS=detect_leaks=0 ./$B/BoldTermsTest_artefacts/Debug/BoldTermsTest
