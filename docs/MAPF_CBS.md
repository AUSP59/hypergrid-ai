\
# Multi-Agent Path Finding (MAPF) — Conflict-Based Search (CBS)

This repository ships an **exact** MAPF solver based on **CBS**:
- Conflicts: **vertex** (same cell at the same time) and **edge** (two agents swapping between two adjacent cells).
- Constraints: we split on the first detected conflict, creating two child nodes, each forbidding that vertex/edge for one agent.
- Low-level planner: **time-dependent A***-like expansion with **wait** allowed and **unit-time** heuristic.

## CLI
```bash
./hypergrid-cbs examples/map_small.txt agents.json --allow-wait --json --geojson cbs.geojson
```

## Solution JSON schema
See `/schemas/multi_solution.schema.json`. Each agent's `steps` include **arrival timestamps** at each visited hex.
