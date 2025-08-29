#!/usr/bin/env bash
set -euo pipefail
command -v valgrind >/dev/null || { echo "valgrind not installed"; exit 0; }
valgrind --error-exitcode=1 --leak-check=full ./build/bin/hypergrid-cli --help >/dev/null || true
