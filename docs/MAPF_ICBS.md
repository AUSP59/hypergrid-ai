# CBS Heuristics (Approximate ICBS)

`hypergrid-cbs` adds conflict selection strategies:
- `first` — first detected conflict (baseline).
- `maxdelta` — pick conflict whose child replans incur the **largest combined cost increase**.
- `card` — **cardinality-first**: prefer conflicts where at least one child is **infeasible** (cardinal), breaking ties by `maxdelta`.

A simple **high-level lower bound** (LB) is used when enabled: sum of baseline single-agent costs (or max for makespan) minus current
node cost. Priority in the open list becomes **`f = cost + lb`**.
