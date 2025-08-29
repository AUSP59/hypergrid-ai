#!/usr/bin/env bash
set -euo pipefail
test -s SBOM.cdx.json && jq -r '.bomFormat + ":" + .specVersion' SBOM.cdx.json || echo "Missing CycloneDX"
test -s SBOM.spdx.json && jq -r '.spdxVersion' SBOM.spdx.json || echo "Missing SPDX"
