# Threat Model (STRIDE-lite)

- **Spoofing**: REST inputs must be authenticated if exposed on networks (out-of-scope for OSS demo). Use TLS and auth proxy.
- **Tampering**: Use release signatures (Cosign workflow); verify SBOM and pinned toolchains.
- **Repudiation**: Git history with DCO; CI logs retained.
- **Information disclosure**: No secrets in repo; gitleaks in CI.
- **Denial of service**: Input size limits (map/agents), node cap `--max_nodes`, and timeouts recommended.
- **Elevation of privilege**: Server runs unprivileged; avoid root containers.
