# REST Quickstart (cURL)

```bash
# Start server (after building)
./build/bin/hypergrid-serve &

# Health
curl -s http://localhost:8080/healthz

# Single-agent A*
curl -s -X POST http://localhost:8080/astar   -H 'Content-Type: application/json'   -d '{"start":[0,0],"goal":[10,15],"width":50,"height":50}'
```
