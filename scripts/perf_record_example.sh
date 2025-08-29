#!/usr/bin/env bash
set -euo pipefail
command -v perf >/dev/null || { echo "perf not installed"; exit 0; }
perf record -g ./build/bin/hypergrid-bench || true
perf report || true
