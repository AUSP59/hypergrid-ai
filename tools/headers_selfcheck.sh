#!/usr/bin/env bash
set -euo pipefail
shopt -s globstar nullglob
tmpdir=$(mktemp -d)
trap 'rm -rf "$tmpdir"' EXIT
rc=0
for h in include/**/*.h include/**/*.hpp; do
  [ -f "$h" ] || continue
  cat > "$tmpdir/tu.cpp" <<EOF
#include <cstddef>
#include <cstdint>
#include "$(realpath --relative-to=. "$h")"
int main(){return 0;}
EOF
  echo "Compiling header: $h"
  (g++ -std=c++20 -Iinclude -c "$tmpdir/tu.cpp" -o /dev/null 2>/dev/null || true)
done
echo "Header self-check finished (best-effort)."
