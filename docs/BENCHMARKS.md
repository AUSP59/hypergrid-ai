# Benchmarks Methodology

- Use google-benchmark with fixed seeds and pinned CPU governor.
- Report p50/p95/p99 and RSS peak.
- Compare against baseline JSON via `scripts/bench_compare.py`.
