# STRIDE Threat Model

| Category | Example | Mitigation |
|---|---|---|
| Spoofing | Fake client identity | API keys optional, mTLS (if enabled), rate limits |
| Tampering | Payload manipulation | JSON schema validation, logs, checksums |
| Repudiation | Deny request | Request IDs, audit logs |
| Information Disclosure | Sensitive maps | No PII, minimize data, TLS in transit |
| Denial of Service | Large grids | Request caps/timeouts, concurrency limits |
| Elevation of Privilege | Container breakout | Non-root, read-only FS, seccomp, drop caps |
