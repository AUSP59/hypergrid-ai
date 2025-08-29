# Low-Level Path Caching (CBS)

CBS now caches low-level plans per **(agent, constraints)**. Constraints are canonicalized and hashed, so re-expanding equivalent
subproblems reuses the previous `TimedPath` — cutting replan time substantially on dense conflict trees.
