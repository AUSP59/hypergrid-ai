#!/usr/bin/env bash
# Create a deterministic source tarball (gzip with fixed timestamp, sorted).
set -euo pipefail
ver="${1:-source}"
prefix="HyperGrid-AI-${ver}/"
export SOURCE_DATE_EPOCH="${SOURCE_DATE_EPOCH:-946684800}" # 2000-01-01
git ls-files -z | LC_ALL=C sort -z | tar --null --no-recursion -T - \
  --owner=0 --group=0 --numeric-owner \
  --mtime="@${SOURCE_DATE_EPOCH}" \
  --mode='u=rwX,go=rX' \
  --transform "s,^,${prefix},S" -cf "hypergrid-${ver}.tar"
gzip -n -9 -f "hypergrid-${ver}.tar"
echo "Created hypergrid-${ver}.tar.gz deterministically."
