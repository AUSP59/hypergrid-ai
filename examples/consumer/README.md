# Consumer Examples

Use `examples/consumer/minimal` to verify your installed CMake package exports:
```bash
cmake -S examples/consumer/minimal -B build-consumer -G Ninja -DCMAKE_PREFIX_PATH=/path/to/install/prefix
cmake --build build-consumer -j
./build-consumer/consumer
```
