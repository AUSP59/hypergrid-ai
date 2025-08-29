#!/usr/bin/env bash
set -euo pipefail
# Usage: COSIGN_EXPERIMENTAL=1 cosign sign-blob --yes <file>
if ! command -v cosign >/dev/null; then
  echo "cosign not installed"; exit 0
fi
for f in dist/*; do
  [ -f "$f" ] && cosign sign-blob --yes "$f" || true
done
