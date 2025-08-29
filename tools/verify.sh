#!/usr/bin/env bash
set -euo pipefail
echo "[verify] format check (if clang-format present)"
if command -v clang-format >/dev/null; then
  find . -regex '.*\.(cpp|hpp|h|cc|cxx)$' -print0 | xargs -0 clang-format -n || (echo "Style errors"; exit 1)
else
  echo "clang-format not found; skipping"
fi
echo "[verify] SPDX headers"
python3 tools/check_spdx.py
echo "[verify] build & tests"
cmake --preset dev || cmake --preset release
cmake --build --preset dev || cmake --build --preset release
ctest --test-dir build/dev -V || ctest --test-dir build/release -V
echo "[verify] done"
