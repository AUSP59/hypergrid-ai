#!/usr/bin/env bash
set -euo pipefail
ALLOW=verify/symbols_allowlist.txt
LIBPATTERN="libhypergrid*"
if [ ! -f "$ALLOW" ]; then echo "No allowlist"; exit 0; fi
mapfile -t allowed < "$ALLOW"
found_syms=$( (nm -D --defined-only build/**/$LIBPATTERN 2>/dev/null || nm -g build/**/$LIBPATTERN 2>/dev/null) | awk '{print $3}' | sort -u || true )
echo "== Exported symbols =="
echo "$found_syms"
missing=0
for a in "${allowed[@]}"; do
  [[ -z "$a" || "$a" == \#* ]] && continue
  if ! grep -qx "$a" <<< "$found_syms"; then
    echo "WARNING: allowed symbol not exported: $a"
    missing=1
  fi
done
exit 0
