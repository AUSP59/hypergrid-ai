#!/usr/bin/env bash
set -euo pipefail
if ! command -v opa >/dev/null; then
  echo "Please install OPA (https://www.openpolicyagent.org/)"; exit 1
fi
opa eval --format=pretty --input sbom/sbom.json -d verify/policies 'data' | sed 's/^/OPA: /'
