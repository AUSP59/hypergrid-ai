#!/usr/bin/env bash
set -euo pipefail
command -v include-what-you-use >/dev/null || { echo "iwyu not installed"; exit 0; }
build_dir=${1:-build}
compile_db="$build_dir/compile_commands.json"
[ -f "$compile_db" ] || { echo "Missing $compile_db (configure with -DCMAKE_EXPORT_COMPILE_COMMANDS=ON)"; exit 0; }
include-what-you-use -Xiwyu --mapping_file=.iwyu.imp -p "$build_dir" || true
