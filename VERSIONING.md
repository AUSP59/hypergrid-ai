# Versioning Policy

We use **SemVer** (`MAJOR.MINOR.PATCH`).

- **MAJOR**: Breaking API changes (documented in `CHANGELOG.md` and deprecations removed).
- **MINOR**: Backwards-compatible features (APIs may be **introduced** as `@since`).
- **PATCH**: Backwards-compatible bug fixes only.

## Deprecation
- Mark deprecated APIs with `[[deprecated("reason; removal in X.Y")]]` and Doxygen `\deprecated`.
- Track in `DEPRECATION.md`. Removal not before **two MINOR** releases unless a critical security issue.
