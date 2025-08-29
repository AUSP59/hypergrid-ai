# Performance Guide

- Prefer integer grids, use ID-based tiebreakers for determinism.
- Use `-O3` and PGO for release builds (`tools/pgo-build.sh`).
- For multi-agent CBS, batch node expansions and prune via conflict heuristics.
- Bench with `google-benchmark`; compare p50/p95/p99 and memory peak.
