# Distributed CBS/ECBS with MPI (Experimental)

Build with `-DHYPERGRID_MPI=ON` and run:
```
mpirun -n 8 ./build/release/apps/hypergrid-cbs-mpi examples/map_open.txt examples/agents_two.json
```
Each rank sweeps a heuristic/weight. Rank with best cost reports the solution summary.
