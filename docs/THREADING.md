# Threading & Memory Model

- Core algorithms are **thread-safe** for independent instances.
- No shared mutable state in the main API; use const where possible.
- Build with `-pthread`; prefer `std::thread`/`std::jthread`, avoid data races (TSan-enabled in CI).
