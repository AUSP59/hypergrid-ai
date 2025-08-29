# Multi-Objective Path Planning (Cost + Risk)

HyperGrid-AI can compute **Pareto-optimal** paths balancing **travel cost** and an external **risk** field.

## Inputs
- **Map**: any supported format (text/RLE/JSON/BIN/PGM).
- **Risk map**: pass with `--risk-map <file>` (PGM recommended). The map must be `(2R+1)x(2R+1)` and aligns 1:1 with the hex grid.

## CLI
```bash
./hypergrid-cli --example pathfinding --map world.pgm --risk-map risk.pgm   --start 0,0 --goal 10,-10 --moa --pareto-limit 6 --corridor corridor.pgm --json
```

- `--moa`: enable Multi-Objective A* (MOA*).
- `--pareto-limit N`: cap the number of Pareto solutions.
- `--corridor <pgm>`: writes a PGM mask of all cells used across the returned Pareto paths.

## Guarantees
- The returned set contains **non-dominated** solutions in the `(cost, risk)` plane (best-effort with label caps).
- With a **zero** risk field, the **best** MOA* solution matches the **optimal A*** cost.
