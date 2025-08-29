# Toolchains
Example CMake toolchain files for cross-compiling:
- `arm64-linux-gnu.cmake` for aarch64 Linux
- `mingw64.cmake` for Windows (MinGW-w64)

Usage:
```
cmake -S . -B build-aarch64 -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchains/arm64-linux-gnu.cmake
```
