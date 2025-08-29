# Deterministic Planning

- Priority queues break ties by `(f, g, q, r)` where applicable to ensure stable outputs.
- Batch and scenario tools seed RNG from explicit inputs only.
- For reproducibility, prefer `-D HYPERGRID_REPRODUCIBLE=ON` builds.
