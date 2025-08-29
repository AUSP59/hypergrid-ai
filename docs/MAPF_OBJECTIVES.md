# MAPF Objectives: Sum-of-Costs vs Makespan

`hypergrid-cbs` now supports two objectives:
- **Sum-of-Costs (SoC)**: minimize the sum of individual path costs.
- **Makespan**: minimize the maximum individual cost.

Use `--objective soc|makespan`. With `--hold-goals`, output paths are extended
so that agents **wait at goals** up to the final makespan.
