#!/usr/bin/env bash
set -euo pipefail
ver="${1:-${GITHUB_REF_NAME:-0.0.0-dev}}"
ver="${ver#v}"
cat > include/hypergrid/version.hpp <<EOF
#pragma once
#define HG_VERSION_STRING "${ver}"
namespace hypergrid { inline const char* version() noexcept { return HG_VERSION_STRING; } }
EOF
echo "Wrote include/hypergrid/version.hpp with ${ver}"
