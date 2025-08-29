# Release Checklist
- [ ] CI green on all matrices (Linux/GCC+Clang, macOS arm64, Windows MSVC)
- [ ] Update CHANGELOG.md (or release-please PR merged)
- [ ] Tag `vX.Y.Z`
- [ ] Inspect uploaded artifacts + checksums + SBOM + signatures
- [ ] Smoke-test packages (Linux/macOS/Windows, containers)
