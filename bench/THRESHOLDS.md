# Performance Thresholds

We gate regressions by p95 latency across canonical scenarios. Adjust `bench-regression.yml` with these thresholds.
- A*: p95 <= baseline * 1.05
- CBS: p95 <= baseline * 1.10
