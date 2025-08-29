#!/usr/bin/env bash
set -euo pipefail
cmake --preset coverage
cmake --build --preset coverage
ctest --test-dir build/coverage -V || true
if command -v gcovr >/dev/null; then
  gcovr -r . --xml-pretty -o coverage.xml
  echo "coverage.xml generated"
else
  echo "gcovr not found; raw .gcda/.gcno produced"
fi
