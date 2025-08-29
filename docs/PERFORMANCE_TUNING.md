# Performance Tuning

- Prefer **SIPP/TD-A*** when dynamic waits matter; enable `--allow-wait`.
- Try **HPA*** with `--stride K` for open maps.
- For MAPF scale: start with **ECBS** (`--ecbs 1.2`) then tighten to **CBS**.
- Use **WHCA*** or **LNS** for streaming scenarios.
- REST: set `HYPERGRID_MAX_CONC` to cap concurrent requests; keep `/metrics` under watch.
