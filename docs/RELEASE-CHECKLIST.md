# Release Checklist

- [ ] CI green (tests, fuzz smoke, sanitizers)
- [ ] Bump version + CHANGELOG
- [ ] Regenerate SBOMs & run policy check
- [ ] Create signed tag; build artifacts via CPack
- [ ] Publish docs site (if connected to Pages)
- [ ] Announce with PRESS-KIT assets

- [ ] Generate third-party NOTICES from SBOM (`tools/generate_notice_from_sbom.py`).
