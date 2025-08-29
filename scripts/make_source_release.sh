#!/usr/bin/env bash
set -euo pipefail
: "${SOURCE_DATE_EPOCH:=$(date +%s)}"
NAME="hypergrid-ai-src-$(date -u +%Y%m%d)"
TMP="$(mktemp -d)"
trap "rm -rf $TMP" EXIT
git ls-files > "$TMP/files.txt" 2>/dev/null || find . -type f | sort > "$TMP/files.txt"
mkdir -p dist
tar --sort=name --mtime="@$SOURCE_DATE_EPOCH" --owner=0 --group=0 --numeric-owner \
    -czf "dist/${NAME}.tar.gz" -T "$TMP/files.txt"
echo "Created dist/${NAME}.tar.gz"
