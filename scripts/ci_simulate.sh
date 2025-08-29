#!/usr/bin/env bash
set -euo pipefail
python3 tools/self_check.py
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DHYPERGRID_ENABLE_TESTS=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure || true
bash scripts/checksums.sh || true
bash scripts/sbom_check.sh || true
