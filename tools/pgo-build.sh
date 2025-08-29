#!/usr/bin/env bash
set -euo pipefail
# Phase 1: build with profile generation
cmake -S . -B build/pgo-gen -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-fprofile-generate"
cmake --build build/pgo-gen
# Run training workload
./build/pgo-gen/apps/hypergrid-stress --radius 20 --iters 5000 --seed 1 || true
# Phase 2: build with profile use
cmake -S . -B build/pgo-use -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-fprofile-use -fprofile-correction"
cmake --build build/pgo-use
echo "PGO build ready in build/pgo-use"
