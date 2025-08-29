# Consumer Guide

## CMake
```cmake
find_package(HyperGridAI REQUIRED)
target_link_libraries(myapp PRIVATE HyperGridAI::hypergrid)
```

## pkg-config
```bash
pkg-config --cflags --libs hypergrid
```
Set `CMAKE_PREFIX_PATH` or `PKG_CONFIG_PATH` to your install prefix if needed.
