#!/usr/bin/env bash
set -euo pipefail
python3 tools/self_check.py
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
echo "Ready to tag and draft release."
