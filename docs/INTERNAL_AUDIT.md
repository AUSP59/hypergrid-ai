# Internal Audit Mapping (Lightweight)

- **OpenSSF Scorecard**: enabled (`scorecard.yml`), SARIF uploaded.
- **SLSA**: source and artifacts coverage via generator workflows; OIDC keyless.
- **SBOM**: SPDX & CycloneDX (syft) + license policy check + attestation in release.
- **Secrets**: Gitleaks (CI).
- **Static**: CodeQL, Semgrep (if configured), cppcheck, clang-tidy.
- **Dependencies**: Dependency Review action; OSV-Scanner.
- **Reproducibility**: Nix dev shell, deterministic tarballs, SOURCE_DATE_EPOCH notes.
- **Governance**: CoC, DCO, Charter, Issue/PR templates, semantic PR, commitlint.
- **Docs quality**: Link checker, Doxygen, MkDocs.
- **Packaging**: CMake package, pkg-config, Conan/vcpkg manifests, distro templates.
