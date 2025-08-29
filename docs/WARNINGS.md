# Warnings Policy

Use `cmake/Warnings.cmake` and call `hg_enable_warnings(<target>)`. Toggle `-DHYPERGRID_WARNINGS_AS_ERRORS=ON`
in CI for internal targets, but keep it `OFF` by default to not block downstreams.
