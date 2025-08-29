# C++ Coding Standards

- C++20; LLVM style via `.clang-format`.
- No raw new/delete; RAII and smart pointers.
- Bounds-checked access; avoid UB; use gsl-lite contracts if added.
- Prefer `std::span`, `std::string_view`; avoid copies.
