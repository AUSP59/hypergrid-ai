<!--
SPDX-FileCopyrightText: HyperGrid-AI Maintainers
SPDX-License-Identifier: CC-BY-4.0
-->

# HyperGrid-AI

Modern **C++20** library and CLI for **verifiable path-planning primitives**. Production-ready builds, cross-platform CI, fuzzing/sanitizers, coverage gates, and full supply-chain integrity (**SBOM, SLSA provenance, cosign**). Stable **C API**, clean CMake exports, pkg-config, distroless containers, and thorough docs.

> **No telemetry.** Privacy by default.

<!--
Status badges (enable after the repository slug is known):
[![CI](https://github.com/<owner>/<repo>/actions/workflows/ci-required.yml/badge.svg)](https://github.com/<owner>/<repo>/actions/workflows/ci-required.yml)
-->

---

## Table of Contents
- [Features](#features)
- [Quick Start](#quick-start)
- [Build & Tooling](#build--tooling)
- [Using the Library](#using-the-library)
  - [CMake](#cmake)
  - [pkg-config](#pkg-config)
  - [C++ API](#c-api)
  - [C API](#c-api-1)
- [CLI](#cli)
- [Reproducibility & Security](#reproducibility--security)
- [Packaging](#packaging)
- [Docs](#docs)
- [Support Matrix](#support-matrix)
- [Contributing](#contributing)
- [Code of Conduct](#code-of-conduct)
- [Security](#security)
- [License & Notice](#license--notice)
- [Citation](#citation)

---

## Features
- **Core:** deterministic, header-clean C++20 library for path-planning primitives (grid/graph utilities, heuristics scaffolding).
- **Quality:** unit tests, sanitizer builds (ASan/UBSan/TSan), fuzz smoke, Valgrind, IWYU/clang-tidy/cppcheck (advisory).
- **Performance:** LTO/PGO toggles, benchmark harness with CSV output and regression thresholds.
- **DX:** CMake presets, `.clang-format`, `.editorconfig`, precompiled headers (opt-in), devcontainer & Nix flake.
- **Interoperability:** stable **C API**, CMake `find_package(HyperGridAI)`, `pkg-config` file, consumer example.
- **Supply chain:** SPDX & CycloneDX SBOMs, **cosign** attestations (keyless), **SLSA** provenance, OPA SBOM policy, REUSE compliance.
- **Containers:** multi-arch, distroless images; scripts and policies for Docker best practices.
- **Docs & governance:** MkDocs/Doxygen ready, whitepaper, threat model, release & performance claims policies, Code of Conduct, DCO, Governance.

---

## Quick Start

```bash
# Clone
git clone https://github.com/<owner>/hypergrid-ai.git
cd hypergrid-ai

# Configure & build (Release)
cmake --preset release
cmake --build --preset build -j

# Run tests
ctest --test-dir build --output-on-failure
Prefer VS Code Devcontainer or Nix for a ready-to-hack toolchain.

Build & Tooling
Presets: default-debug, release, asan, ubsan, tsan, coverage

Optional toggles:
-DHYPERGRID_WARNINGS_AS_ERRORS=ON (strict CI),
-DHYPERGRID_PCH=ON (faster local builds),
hardening/LTO/PGO via CMake options and include/hypergrid/build_config.hpp.

Coverage HTML (local):

bash
Copiar código
cmake --preset coverage && cmake --build build -j
ctest --test-dir build
# artifact: coverage-html/ (via CI workflow or llvm-cov locally)
Using the Library
CMake
cmake
Copiar código
find_package(HyperGridAI REQUIRED)
add_executable(app main.cpp)
target_link_libraries(app PRIVATE HyperGridAI::hypergrid)
target_compile_features(app PRIVATE cxx_std_20)
pkg-config
bash
Copiar código
pkg-config --cflags --libs hypergrid
C++ API
cpp
Copiar código
#include <hypergrid/build_config.hpp>
#include <iostream>

extern "C" const char* hypergrid_version_c();

int main() {
  std::cout << "HyperGrid-AI " << hypergrid_version_c() << "\n";
  std::cout << "LTO=" << HG_CFG_LTO << " PGO=" << HG_CFG_PGO << " HARDEN=" << HG_CFG_HARDENING << "\n";
}
C API
c
Copiar código
#ifdef __cplusplus
extern "C" {
#endif
const char* hypergrid_version_c(void); /* Stable C ABI */
#ifdef __cplusplus
}
#endif
Consumer sanity check example: examples/consumer/minimal/.

CLI
After building:

bash
Copiar código
./build/bin/hypergrid --help
Container (distroless base) examples live under docker/.

Reproducibility & Security
SBOMs: generate SPDX/CycloneDX (see workflows and tools/sbom_notice.py).

Attestations: releases attach cosign attestations and checksums; verify with tools/verify_release.sh.

Provenance: SLSA for source/artifacts via CI.

Policies: OPA SBOM policy (policies/sbom.rego) and license gates (tools/sbom_license_check.py).

No telemetry: see docs/TELEMETRY_POLICY.md.

Packaging
Templates and manifests under packaging/ (Arch, Snap, WinGet, Chocolatey, etc.) plus CMake/pkg-config exports. Official publication requires final URLs/SHAs per ecosystem.

Docs
Developer docs & policies in docs/ (whitepaper, threat model, release policy, performance claims, audit mapping, consumer guide).

API docs: Doxygen config included (generate locally).

README badges are disabled until your final repo slug is known to avoid broken links.

Support Matrix
Linux: Ubuntu 22.04/24.04 (GCC 12+/Clang 16+)

macOS: 13/14 (AppleClang 15+)

Windows: MSVC 2022

Contributing
See CONTRIBUTING.md. Use Conventional Commits and sign off with DCO. Add SPDX headers to new files. Keep PRs focused; include tests & docs.

Code of Conduct
See CODE_OF_CONDUCT.md. We aim for a respectful, inclusive community.

Security
Report vulnerabilities privately via GitHub Security Advisories. See SECURITY.md.

License & Notice
Code: MIT (see LICENSE)

Docs: CC BY 4.0

Third-party notices are derived from the SBOM.

Citation
If this software helps your work, please cite using CITATION.cff (Zenodo-ready).