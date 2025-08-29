# GPU Acceleration (Experimental)

Enable with `-DHYPERGRID_CUDA=ON`. Tools:
- `hypergrid-gpu-wave`: wavefront relaxation (approximate SSSP/BFS) on CUDA grids. For benchmarking and research.
- `hypergrid-gpu-heur`: batched heuristic evaluation for hex distance.

> These tools are optional and do not change CPU-only correctness paths.
