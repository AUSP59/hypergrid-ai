# Quality Gates

- CI green (build, tests, sanitizers, fuzz smoke).
- Coverage ≥ 60% (line) excluding tests.
- No new high-severity CodeQL or Scorecard regressions.
- Bench regressions blocked if >10% vs baseline (see workflow).
