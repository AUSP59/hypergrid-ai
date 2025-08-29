#!/usr/bin/env bash
set -euo pipefail
PROFILE=${1:?Provide merged profile path (.profdata/.gcda) as arg}
BUILD_DIR=${BUILD_DIR:-build-pgo-use}
cmake -S . -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Release -DHYPERGRID_PGO_GENERATE=OFF -DHYPERGRID_PGO_USE="$PROFILE" -DHYPERGRID_ENABLE_LTO=ON
cmake --build "$BUILD_DIR" -j
echo "PGO use build complete (with LTO ON)."
