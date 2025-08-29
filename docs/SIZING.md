# Sizing & Capacity Planning

- Single instance baseline: 1 vCPU / 256Mi for demo loads; scale horizontally.
- Target p95 < 200ms for 20x20 grids; adjust based on hardware and heuristics.
- Use k6/Locust scripts provided; monitor p95/p99 and RSS.
