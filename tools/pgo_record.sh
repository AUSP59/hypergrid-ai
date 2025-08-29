#!/usr/bin/env bash
set -euo pipefail
BUILD_DIR=${BUILD_DIR:-build-pgo-gen}
cmake -S . -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Release -DHYPERGRID_PGO_GENERATE=ON
cmake --build "$BUILD_DIR" -j
ctest --test-dir "$BUILD_DIR" --output-on-failure || true
echo "PGO generate complete. Collect .profraw/.gcda and merge to a profile for use phase."
