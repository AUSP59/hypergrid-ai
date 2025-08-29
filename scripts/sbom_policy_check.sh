#!/usr/bin/env bash
set -euo pipefail
file=${1:-SBOM.cdx.json}
test -f "$file" || { echo "SBOM not found: $file"; exit 0; }
DISALLOWED="GPL|LGPL|AGPL"
if jq -e --arg re "$DISALLOWED" '.components[]?.licenses[]?.license.id? | test($re)' "$file" >/dev/null; then
  echo "Disallowed license detected in SBOM"; exit 1
else
  echo "SBOM policy OK"
fi
