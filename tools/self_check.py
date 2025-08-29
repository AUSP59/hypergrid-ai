#!/usr/bin/env python3
import os, sys, json, re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

REQUIRED = [
 "README.md","LICENSE","NOTICE","SECURITY.md","CODE_OF_CONDUCT.md","CONTRIBUTING.md",
 "GOVERNANCE.md","MAINTAINERS.md","ACCESSIBILITY.md","ETHICS.md","SUSTAINABILITY.md",
 "docs/ARCHITECTURE.md","docs/API.md","CITATION.cff","docs/THREADING.md","docs/OPENCHAIN-CONFORMANCE.md","docs/COMMIT-GUIDELINES.md","docs/MIGRATION-GUIDE.md","docs/RELEASE-CHECKLIST.md","docs/STYLE-GUIDE.md","docs/GLOSSARY.md","docs/DIVERSITY_INCLUSION.md","docs/STEERING-CHARTER.md","CHANGELOG.md","docs/OBSERVABILITY-OTEL.md","docs/PRIVACY-LINDDUN.md","docs/CODING-STANDARDS.md","docs/formal/FORMAL_VERIFICATION.md","docs/BENCHMARKS.md","docs/DATA_RETENTION.md","docs/INSTALL.md","docs/REPRODUCIBLE-BUILDS.md","docs/PRESS-KIT.md","docs/BRANDING.md","docs/WEBSITE.md","docs/INSTALL.md","docs/REPRODUCIBLE-BUILDS.md","QUALITY-GATE.md","docs/COMPLIANCE.md","docs/NIST-SSDF-MAP.md","VERSIONING.md","SUPPORT.md","RELEASING.md","ROADMAP.md","docs/openapi.yaml","ARCHITECTURE.md",
 "SBOM.cdx.json","SBOM.spdx.json",".reuse.toml",".clang-format",".clang-tidy",
 ".pre-commit-config.yaml","CMakeLists.txt","include/hypergrid/astar.hpp"
]

missing = [p for p in REQUIRED if not os.path.exists(os.path.join(ROOT,p))]
import subprocess, shlex
try:
  subprocess.run([sys.executable, os.path.join(ROOT,"tools","codeowners_check.py")], check=False)
except Exception:
  pass
import subprocess
try:
  subprocess.run([sys.executable, os.path.join(ROOT,"tools","spdx_check.py")], check=False)
except Exception:
  pass
print(json.dumps({"missing": missing, "ok": len(missing)==0}, indent=2))
sys.exit(0 if len(missing)==0 else 1)
