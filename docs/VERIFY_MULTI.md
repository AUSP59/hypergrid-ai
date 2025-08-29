# Multi-Agent Verifier

`hypergrid-verify-multi` validates a solution JSON (CBS or external):
- grid bounds & obstacle checks
- time monotonicity
- adjacency per step (stay or neighbor)
- vertex conflicts
- edge swap conflicts (disable with `--no-edge`)

Return code is non-zero on failure; `--json` emits a machine-readable report.
