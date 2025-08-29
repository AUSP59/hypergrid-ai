# Observability (OpenTelemetry)

The header `include/hypergrid/otel_macros.hpp` provides **no-op** macros that can be
redirected to real OpenTelemetry spans/metrics by defining `HG_USE_OTEL` and wiring
your own OTEL SDK in applications that embed HyperGrid-AI. This keeps the library
free from hard deps while enabling end-to-end tracing when desired.
