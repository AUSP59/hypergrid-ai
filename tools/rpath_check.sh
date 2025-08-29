#!/usr/bin/env bash
set -euo pipefail
shopt -s globstar nullglob
rc=0
for f in build/**/*; do
  [ -f "$f" ] || continue
  file "$f" | grep -E "ELF.*|Mach-O" >/dev/null || continue
  echo "== $f =="
  if command -v chrpath >/dev/null 2>&1; then chrpath -l "$f" || true; fi
  if command -v otool >/dev/null 2>&1; then otool -l "$f" | grep -A2 LC_RPATH || true; fi
done
exit 0
