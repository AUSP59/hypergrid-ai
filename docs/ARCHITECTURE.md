# Architecture

```mermaid
flowchart TD
  A[Client App] -->|CMake find_package| B[HyperGrid-AI Library]
  B --> C[Core Algorithms]
  B --> D[CLI Utilities]
  B --> E[Bindings (Python template)]
```
