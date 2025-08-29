# ADR-0001: Adopt C++20 with Modern CMake

**Date:** 2025-08-29T00:25:28Z  
**Status:** Accepted

## Context
The codebase requires strong compile-time guarantees (concepts), coroutines for future async search, and improved constexpr.

## Decision
Adopt **C++20** across targets with **CMake >= 3.20**. Provide flags to enforce warnings-as-errors in CI and sanitizer presets.

## Consequences
- Easier generic algorithms and ranges.
- Toolchain baseline: GCC 11+/Clang 14+/MSVC 19.3+.
- Older compilers must use archived releases.
