# ECBS (Bounded-Suboptimal CBS) — Focal Search

Enable `--ecbs W` (`W>1`) to allow **bounded suboptimality** at high level.
We maintain a FOCAL pool of nodes with `cost <= W * best_cost` and select among them by `(cost+lb)` (tie-break by `id`) for diversity.
