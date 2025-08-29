# Export Macros

For shared libraries on Windows and ELF, prefer an `HG_API` macro wrapping `__declspec(dllexport)` / `__declspec(dllimport)` or `__attribute__((visibility("default")))`. Introduce it gradually to public headers to keep ABI stable. See also ABI policy/docs.
