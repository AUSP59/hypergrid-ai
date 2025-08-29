# Examples

Optional examples are provided. To build them, include `examples/CMakeLists.txt` from your top-level `CMakeLists.txt`:

```cmake
option(BUILD_EXAMPLES "Build HyperGrid-AI examples" OFF)
if (BUILD_EXAMPLES)
  add_subdirectory(examples)
endif()
```
