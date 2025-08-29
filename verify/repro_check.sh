#!/usr/bin/env bash
set -euo pipefail
export SOURCE_DATE_EPOCH=1700000000
rm -rf build1 build2
cmake -S . -B build1 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build1 -j
cmake -S . -B build2 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build2 -j
sha256sum build1/bin/* | sort -k2 > /tmp/s1.txt
sha256sum build2/bin/* | sort -k2 > /tmp/s2.txt
diff -u /tmp/s1.txt /tmp/s2.txt || (echo "Non-reproducible binaries detected" && exit 1)
echo "Reproducibility check passed (same environment)."
