#!/usr/bin/env bash
set -euo pipefail
LIB=build/lib/libhypergrid.so
if [ ! -f "$LIB" ]; then echo "Build first"; exit 0; fi
abi-dumper "$LIB" -o ABI.dump -lver $1 || true
# Compare to previous ABI.dump as needed:
# abi-compliance-checker -l hypergrid -old ABI_old.dump -new ABI.dump
