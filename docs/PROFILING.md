# Profiling Guide

- Build with `-DCMAKE_BUILD_TYPE=RelWithDebInfo`.
- For CPU profiles, use `perf` (Linux) or Instruments (macOS). For heap/time,
  consider `gperftools` or `heaptrack`. Keep profiling flags out of release builds.
- Publish flamegraphs with tooling like `Brendan Gregg`'s scripts.
