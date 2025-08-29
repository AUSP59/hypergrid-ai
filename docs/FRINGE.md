# Fringe Search (Memory-Efficient A*)

Fringe Search iteratively deepens an `f = g + h` bound and keeps a single *fringe* list per iteration.
It often reduces memory and can outperform IDA*.

## CLI
```bash
./hypergrid-cli --example pathfinding --map examples/map_small.txt   --start 0,0 --goal 3,-2 --algorithm fringe --json
```
