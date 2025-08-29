#!/usr/bin/env bash
set -euo pipefail
: "${BUILD_DIR:=build-pgo}"
cmake -S . -B "$BUILD_DIR" -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_PGO=ON
cmake --build "$BUILD_DIR" -j
# Warmup run: adapt this to your workload or stress tool
"$BUILD_DIR/bin/hypergrid_stress" || true
cmake --build "$BUILD_DIR" -j
echo "PGO build completed."
