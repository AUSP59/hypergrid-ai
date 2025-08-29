# Public API Overview

This project exposes three stable surfaces:

1. **C++ Library**: target `hypergrid`
   - Headers under `include/hypergrid/*.hpp` (see `include/hypergrid/astar.hpp` for A* entrypoints).
   - Versioning: SemVer; see `include/hypergrid/version.hpp`.

2. **C ABI**: target `hypergridc`
   - Header: `include/hypergrid/c_api.h` (stability tracked in `docs/API-STABILITY.md`).
   - Functions: `hg_load_map`, `hg_astar`, `hg_cbs`, `hg_free`, etc.

3. **REST Service** (optional app target `hypergrid-rest`)
   - OpenAPI 3.1: `docs/openapi.yaml`
   - Endpoints: `/healthz`, `/metrics` (Prometheus), `/openapi`, `/astar`, `/cbs`.

> For generated, navigable HTML API docs: run `doxygen Doxyfile` and open `docs/html/index.html`.
