# Serving the Web UI

Set `HYPERGRID_WEB_ROOT=web` and run the server:
```
./build/release/apps/hypergrid-serve 8080
# Visit http://localhost:8080/
```
Any `GET` path will be served from `HYPERGRID_WEB_ROOT` if it does not match a known API endpoint.
