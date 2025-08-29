# Releasing

1. Ensure `main` is green: CI, CodeQL, fuzz, sanitizers.
2. Update `CHANGELOG.md` (Conventional Commits), bump version in CMake.
3. Tag: `vX.Y.Z` (signed). Release Drafter creates notes.
4. `SBOM` workflows run; sign artifacts with Cosign (see `docs/SECURITY-RELEASES.md`).
5. Publish binaries and container images; attach `attestations` and `provenance`.
