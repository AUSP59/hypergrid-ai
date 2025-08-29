# Coding Standards

- Follow C++ Core Guidelines where practical.
- Prefer RAII, `std::unique_ptr`/`std::shared_ptr` over raw `new/delete`.
- No exceptions for control flow; use status objects or `expected`-like patterns.
- Keep headers self-contained; IWYU-friendly.
- Tests mirror folder structure; name: `test_<unit>.cpp`.
