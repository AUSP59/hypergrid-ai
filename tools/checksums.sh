#!/usr/bin/env bash
set -euo pipefail
dir="${1:-dist}"
mkdir -p "$dir"
( cd "$dir" && sha256sum * > SHA256SUMS || shasum -a 256 * > SHA256SUMS )
echo "Wrote $dir/SHA256SUMS"
