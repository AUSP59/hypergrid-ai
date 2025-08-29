# C API

A tiny stable C shim is provided in `include/hypergrid/capi.h` with an example
implementation `src/capi_version.cpp`. Export this symbol from your shared
library and ship the header for FFI consumers (C, Rust, Go, Python C-API).

## CMake (example)
```cmake
# After defining your library target (e.g., hypergrid)
target_sources(hypergrid PRIVATE src/capi_version.cpp)
target_include_directories(hypergrid PUBLIC $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
                                         $<INSTALL_INTERFACE:include>)
```
