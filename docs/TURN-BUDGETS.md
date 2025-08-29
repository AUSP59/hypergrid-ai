# Turn-aware Search & Budget-Constrained Risk

## Turn-aware A* (`--algorithm turnaware`)
- Adds a **turn penalty** whenever the movement direction changes.
- Penalizes zig-zag paths and encourages smoother headings.
- Optimal with `hex_distance` heuristic (turns are not added to heuristic).

```bash
./hypergrid-cli --example pathfinding --map examples/map_small.txt   --start 0,0 --goal 3,-2 --algorithm turnaware --turn-penalty 2 --geojson path.geojson
```

## Risk minimization under cost budget
- When you pass a **risk map** and `--cost-budget N` with `--minimize-risk`,
  the CLI picks the **least-risk** path among those with cost ≤ N (using MOA*).
```bash
./hypergrid-cli --example pathfinding --map world.pgm --risk-map risk.pgm   --start 0,0 --goal 10,-10 --minimize-risk --cost-budget 120 --pareto-limit 64
```

## Corridor dilation
- With `--corridor file.pgm --corridor-dilate R`, the union-mask of Pareto paths is **dilated** by `R` pixels.
