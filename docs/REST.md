# HyperGrid REST Server

Run:
```
./build/release/apps/hypergrid-serve 8080
```
Endpoints:
- `GET /version` → `{"version":"X.Y.Z"}`
- `POST /astar` with JSON: `{"map":"<text/PGM/BIN>", "start":[q,r], "goal":[q,r]}`
- `POST /cbs` with JSON: `{"map":"...", "agents":{...}, "allow_wait":true, "objective":"soc|makespan", "heuristic":"first|maxdelta|card", "max_nodes":10000, "hold_goals":false}`
Returns JSON solutions per schemas.
