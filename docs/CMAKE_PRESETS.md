# CMake Presets

Common builds are defined in `CMakePresets.json`: `default-debug`, `release`, `asan`, `ubsan`, `tsan`, `coverage`.

Examples:
```bash
cmake --preset release && cmake --build --preset build -j
cmake --preset asan && ctest --preset ctest
```
