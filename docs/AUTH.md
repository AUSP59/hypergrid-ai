# REST Authentication

Set `HYPERGRID_AUTH_TOKEN` to protect POST endpoints (`/astar`, `/cbs`, `/verify`). Clients must send:
```
Authorization: Bearer <token>
```
Use `HYPERGRID_CORS` to restrict origins (comma-separated or a single origin). Default: `*`.
