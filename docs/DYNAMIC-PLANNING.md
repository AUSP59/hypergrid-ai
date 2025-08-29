# Dynamic & Anytime Planning

## D* Lite (Incremental Replanning)
- Plans from goal to start using `rhs`/`g` values.
- After cost/obstacle changes, update affected vertices and call `compute_shortest_path()`.
- Extract path greedily via best successor.
- CLI: `--algorithm dstar --replan-updates updates.txt` where each line is `q,r <block|unblock|cost=V>`.

## ARA* (Anytime Repairing A*)
- Starts with inflation `ε>1` and cools it towards 1.0, improving the solution
  while reusing search effort.
- CLI: `--algorithm ara --epsilon 2.5 --epsilon-final 1.0`.
