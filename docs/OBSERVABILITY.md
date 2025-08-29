# Observability

- **Metrics**: Prometheus `/metrics`; import `observability/grafana-dashboard.json`.
- **Alerts**: `observability/prometheus-alerts.yml` for error rate and p95 latency.
- **Logs**: JSON with request IDs; forward to your ELK/OpenSearch stack.
