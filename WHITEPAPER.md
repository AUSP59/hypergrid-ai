# HyperGrid-AI: Verifiable, Portable, High-Performance Path Planning on Hex Grids

**Abstract.** HyperGrid-AI is a production-grade, open-source path planning suite for single- and multi-agent scenarios on hex grids.
It combines exact solvers (CBS), bounded-suboptimal modes (ECBS), temporal reasoning (SIPP, TD-A*), and approximate planners (WHCA*, LNS).
Design goals: verifiability, portability (no runtime deps), deterministic behavior, and transparent governance.

## Architecture
- Core library in C++17; header-only friendly; deterministic tie-breaking.
- Multi-agent: CBS with conflict heuristics, lower bounds, parallel replanning, low-level caching; ECBS focal mode.
- REST server (native sockets) and stable C/Python APIs.

## Correctness & Verification
- Formalized constraints (vertex/edge) and verifiers to validate solutions.
- Golden tests and property-inspired randomized stress.

## Performance
- Pruning via heuristics and temporal waits; coarse HPA*; windowed WHCA*; LNS batches.
- Optional GPU batch heuristic demo (CUDA) for future scaling.

## Reproducibility & Supply Chain
- Reproducible builds, SBOM SPDX annotations, SLSA provenance, Cosign signing (optional).

## Roadmap (abridged)
- GPU integration for low-level expansion and heuristic batches.
- Distributed CBS/ECBS in clusters.
