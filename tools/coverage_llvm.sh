#!/usr/bin/env bash
set -euo pipefail
: "${BUILD_DIR:=build-cov}"
cmake -S . -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="--coverage" -DCMAKE_EXE_LINKER_FLAGS="--coverage"
cmake --build "$BUILD_DIR" -j
ctest --test-dir "$BUILD_DIR" --output-on-failure || true
mkdir -p coverage
llvm-profdata merge -sparse "$BUILD_DIR"/*.profraw -o coverage/coverage.profdata || true
llvm-cov show "$BUILD_DIR"/unit_tests -instr-profile=coverage/coverage.profdata -format=html -output-dir=coverage/html -ignore-filename-regex='(tests/|/usr/|.cache/)'
echo "Open coverage/html/index.html"
