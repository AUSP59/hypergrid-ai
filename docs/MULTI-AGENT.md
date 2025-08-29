# Multi-Agent Planning (Sequential, Vertex Reservations)

`hypergrid-multi` plans agents **sequentially** using **Time-Dependent A*** with a large period and **wait moves**.
Each agent reserves the cells it occupies at the exact arrival times; later agents treat those `(cell, time)` pairs as forbidden.

**Collision model:** vertex-conflict free (no two agents occupy the same cell at the same time). Edge conflicts (perfect swaps) are not modeled; you can mitigate them by enabling `--allow-wait` and/or adding small start offsets.

## Input JSON (validated by `/schemas/agents.schema.json`)
```json
{
  "agents": [
    {"start":{"q":0,"r":0}, "goal":{"q":3,"r":-3}},
    {"start":{"q":1,"r":0}, "goal":{"q":2,"r":-1}}
  ]
}
```

## CLI
```bash
./hypergrid-multi examples/map_small.txt agents.json --json --allow-wait --period 100000
```

## Notes
- For tightly coupled scenarios, consider future work like **CBS** or **WHCA***.
