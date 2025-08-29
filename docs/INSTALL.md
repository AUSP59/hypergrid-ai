
# Install

## From source (CMake)
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
sudo cmake --install build
```

## Using pkg-config
```bash
pkg-config --cflags --libs hypergrid
```

## Using CMake `find_package`
```cmake
find_package(hypergrid REQUIRED)
target_link_libraries(app PRIVATE hypergrid::hypergrid)
```
