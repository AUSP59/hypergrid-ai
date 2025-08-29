#!/usr/bin/env bash
set -e
echo "clang-format..."; command -v clang-format && git ls-files '*.[ch]pp' '*.[ch]xx' '*.[ch]' | xargs -r clang-format -i || true
echo "clang-tidy..."; command -v clang-tidy && clang-tidy -p build $(git ls-files '*.[ch]pp' '*.[ch]xx' '*.[ch]') || true
echo "cppcheck..."; command -v cppcheck && cppcheck --enable=warning,performance,portability src include || true
