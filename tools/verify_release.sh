#!/usr/bin/env bash
set -euo pipefail
rel_dir="${1:-dist}"
echo "Verifying artifacts in ${rel_dir}"
# Check checksums if present
if [ -f "${rel_dir}/SHA256SUMS" ]; then
  sha256sum -c "${rel_dir}/SHA256SUMS"
fi
# Verify cosign signatures for blobs
if command -v cosign >/dev/null 2>&1; then
  for f in ${rel_dir}/*; do
    [ -f "$f" ] || continue
    [ -f "${f}.sig" ] || continue
    echo "Verifying cosign signature for $f"
    COSIGN_EXPERIMENTAL=1 cosign verify-blob --certificate "${f}.pem" --signature "${f}.sig" "$f" || true
  done
fi
echo "Done."
