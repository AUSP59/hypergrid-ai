# Packaging & Consumption

## CMake (find_package)
```
cmake -S . -B build -D CMAKE_INSTALL_PREFIX=/usr/local
cmake --build build --target install
```
Then in your consumer:
```
find_package(HyperGridAI REQUIRED)
target_link_libraries(myapp PRIVATE HyperGridAI::hypergrid HyperGridAI::hypergridc)
```

## pkg-config
`pkg-config --cflags --libs hypergridc`
