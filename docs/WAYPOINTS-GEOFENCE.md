# Waypoints & Geofencing

## Waypoints
Enable **ordered** or **unordered** routes that must pass through specific waypoints.
```bash
./hypergrid-cli --example pathfinding --map world.pgm   --start 0,0 --goal 10,-10   --waypoints "1,0;3,-1;7,-6" --unordered --json
```
- `--ordered`: follows the given sequence exactly.
- `--unordered` (default): solves a small **Held–Karp** DP to pick the optimal visiting order (up to ~20 waypoints).

## Geofencing
Block additional cells **without** editing your source map:
```bash
./hypergrid-cli --example pathfinding --map world.pgm   --avoid "1,0;2,-1;2,0" --avoid-map no-go.pgm --json
```
- `--avoid q,r;...`: blocks the listed hexes.
- `--avoid-map file`: overlay map (PGM/JSON/text). **Non-zero** cells are blocked in the overlay.
