# Fuzzing

Build libFuzzer targets with Clang:
```
CXX=clang++ cmake -S . -B build -D HYPERGRID_ENABLE_FUZZ=ON
cmake --build build
./build/fuzz-map
./build/fuzz-paths
```
