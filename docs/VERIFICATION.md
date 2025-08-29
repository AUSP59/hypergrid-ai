# Reproducibility & Verification

This repository ships a **verifier** and **path dumper** so anyone can validate outputs end-to-end.

## Dumping a path
```bash
./hypergrid-cli --example pathfinding --map examples/map_small.txt   --start 0,0 --goal 3,-2 --algorithm astar --dump-path path.txt --json
```

`path.txt` is a simple list of `q,r` per line.

## Verifying
```bash
./hypergrid-verify examples/map_small.txt path.txt
# => {"valid":true,"cost":N,"length":M}
```

## Risk maps via SDF
You can generate a **risk field** as distance-to-obstacle:
```bash
./hypergrid-sdf examples/map_small.txt risk.pgm
```
Higher intensity = farther from obstacles (safer). Use as `--risk-map risk.pgm`.
