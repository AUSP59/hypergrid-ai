# Rate Limiting

Server applies per-IP token bucket (10 rps, burst 10) and a global in-flight cap (`HYPERGRID_MAX_CONC`, default 64).
