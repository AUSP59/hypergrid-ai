# Time-Dependent A* (Periodic Schedules)

Let each cell have an **extra cost** depending on time modulo a **period**.
State becomes `(cell, t mod P)`. Heuristic is standard `hex_distance`.

## Schedule JSON
```json
{
  "period": 60,
  "entries": [
    {"q": 1, "r": 0, "extra": [0,1,1,0, ... ]}
  ]
}
```

## CLI
```bash
./hypergrid-cli --example pathfinding --map world.pgm   --start 0,0 --goal 10,-10 --algorithm tdastar   --period 60 --time0 5 --schedule schedule.json --json --json-schema
```

# Clearance Constraint
If you provide `--min-clearance K` together with `--risk-map` (or with an implicit default),
cells with `risk < K` are treated as **blocked**.
