#!/usr/bin/env bash
set -euo pipefail
command -v clang-format >/dev/null || { echo "clang-format not found"; exit 0; }
git ls-files '*.cpp' '*.hpp' '*.h' | xargs -r clang-format -i
