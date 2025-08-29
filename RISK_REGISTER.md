# Risk Register

| ID | Risk | Likelihood | Impact | Mitigation |
|----|------|------------|--------|------------|
| R1 | Undefined inputs cause UB | Medium | High | Fuzz targets, contracts, defensive parsing |
| R2 | Supply-chain tampering | Low | High | SBOM + SLSA provenance + Cosign verifies |
| R3 | DoS via large grids | Medium | Medium | Request caps, timeouts, rate limits |
