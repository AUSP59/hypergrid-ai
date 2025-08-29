# Releasing Playbook
1. Ensure CI green (including sanitizers and coverage).
2. Regenerate SBOM and run OPA policy.
3. Update CHANGELOG and Roadmap.
4. Tag `vX.Y.Z` and let release workflow build artifacts.
5. (Optional) Sign with cosign and attach SLSA provenance (requires secrets).
6. Publish packages (Conan/vcpkg/Homebrew/etc.) with real URLs/SHAs.
