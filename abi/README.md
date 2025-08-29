# ABI Compliance (Skeleton)

Use `abi-dumper` + `abi-compliance-checker` to track ABI of the shared library across releases.
The CI workflow will attempt to dump and compare if it finds a `lib*.so` in `build/`.
