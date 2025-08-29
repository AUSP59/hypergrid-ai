# SLSA/Provenance (Practical Guide)

- Generate SBOMs (CycloneDX/SPDX) on release.
- Sign artifacts and SBOMs with cosign.
- Emit provenance (SLSA v1.0 predicate) from CI; store in release assets.
- Verify signatures before deployment.
