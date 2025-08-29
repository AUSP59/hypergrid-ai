#!/usr/bin/env bash
set -euo pipefail
mkdir -p dist
if [ -d build/bin ]; then
  find build/bin -maxdepth 1 -type f -exec sha256sum {} \; | tee dist/SHA256SUMS
else
  echo "No build/bin; build first."
fi
