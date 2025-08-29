# ABI Compatibility Strategy
- Prefer inline or header-only for templates.
- Hide internals with visibility control; expose only stable API via `HG_API`.
- Use `HG_DEPRECATED("reason")` before removals; follow SemVer deprecation windows.
