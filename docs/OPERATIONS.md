# Operations

- **Observability**: Prometheus `/metrics`, JSON logs with request IDs.
- **SLOs**: p95 latency per endpoint; error budget tracked in CI dashboards.
- **Scaling**: Horizontal scale stateless REST; pin CPU limits, set request caps.
- **Security**: non-root containers, read-only FS, seccomp (see Dockerfile).
