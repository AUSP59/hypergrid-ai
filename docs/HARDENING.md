# Hardening (Opt-in)
Enable security hardening flags:
```bash
cmake -S . -B build -G Ninja -DHYPERGRID_HARDENING=ON
```
Then call `hg_apply_hardening(<target>)` on public executables/libraries in your `CMakeLists.txt`.
GNU/Clang: `_FORTIFY_SOURCE=3`, stack protector, RELRO+NOW, PIE in release. MSVC: `/sdl`, Control Flow Guard.
