# Threat Model (STRIDE-lite)

- **Spoofing**: package identity → mitigated via signed releases (cosign), SLSA provenance, checksums.
- **Tampering**: source/artifacts → branch protections, CODEOWNERS, CI-only builds, signatures.
- **Repudiation**: auditability → changelog, signed tags, provenance.
- **Information Disclosure**: secrets → no telemetry; Gitleaks; security advisories for private reporting.
- **Denial of Service**: build system misuse → CI concurrency, cache quotas; library is CPU/memory bounded.
- **Elevation of Privilege**: dependencies → SBOM + policy; OSV/CodeQL/Semgrep/static analysis.
