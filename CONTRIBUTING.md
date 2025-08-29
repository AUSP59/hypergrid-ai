<!--
SPDX-FileCopyrightText: HyperGrid-AI Maintainers
SPDX-License-Identifier: CC-BY-4.0
-->

# Code of Conduct

**Short version:** Be respectful, inclusive, and professional. Help make our community safe and welcoming for everyone.

---

## Our Pledge
We pledge to make participation in this project a harassment-free experience for everyone, regardless of age, body size, disability, ethnicity, gender identity and expression, level of experience, education, nationality, personal appearance, race, religion, sexual identity and orientation, socio-economic status, or technology choices.

## Our Standards

### Expected behavior
- Show empathy and kindness to others.
- Assume good intent; ask for clarification before judging.
- Respect differing viewpoints and experiences.
- Give and gracefully accept constructive feedback.
- Follow project processes (issue templates, review etiquette, DCO sign-off, license headers).
- Keep discussions focused on the topic; take side conversations to appropriate channels.

### Unacceptable behavior
- Harassment, discrimination, or hate speech.
- Threats, violent language, or incitement.
- Sustained disruption of discussions, “spamming,” or low-effort trolling.
- Sexualized language or imagery; unwelcome sexual attention.
- Doxing or sharing others’ private information.
- Any conduct that would reasonably be considered inappropriate in a professional setting.

## Scope
This Code applies to all community spaces and interactions, including GitHub (Issues, PRs, Discussions, Actions logs), community chats, mailing lists, conferences, and private communications made in the context of project work. It also applies when representing the project in public.

## Reporting

If you witness or experience a violation:

- **Confidential report (preferred):** Email the maintainers at **[INSERT-CONTACT-EMAIL]**.  
  Include: your contact info, names of involved parties, when/where it happened (links/screenshots), and a brief description.
- **GitHub Security Advisories (for vulnerability reports):** use the repository’s “**Report a vulnerability**” flow.
- If there is an **immediate safety risk**, contact local emergency services first.

We do not require reporters to confront the subject directly.

## Enforcement

Project maintainers are responsible for clarifying and enforcing this Code. They may take any action deemed appropriate, including editing or removing comments, temporarily or permanently restricting participation, and escalating to hosting platforms.

### Privacy
We will respect confidentiality to the maximum extent possible. Details are shared only with those who need to know to investigate and act.

### Anti-retaliation
Retaliation against anyone who reports an incident or participates in an investigation is itself a violation of this Code.

## Incident Response (Service Levels)

- **Acknowledge receipt:** within **48 hours**.
- **Initial assessment:** within **5 business days**.
- **Resolution or status update:** typically within **10 business days**, depending on complexity.

We will communicate progress and outcomes we can share, while protecting privacy.

## Enforcement Guidelines

When maintainers determine that this Code has been violated, they will apply consequences aligned with the severity and impact. Examples include:

1. **Correction**  
   *Impact:* Minor, likely unintentional.  
   *Consequence:* Private or public reminder of the Code; guidance on expected behavior.

2. **Warning**  
   *Impact:* A single incident or repeated minor issues.  
   *Consequence:* Formal warning; requirements to remediate (e.g., edit a comment, apology).

3. **Temporary Restriction**  
   *Impact:* Significant disruption or continued behavior after warnings.  
   *Consequence:* Time-limited moderation (e.g., mute, lock threads) or contribution ban.

4. **Permanent Ban**  
   *Impact:* Harassment, discrimination, threats, or egregious misconduct.  
   *Consequence:* Permanent removal from community spaces and contributor roles.

Appeals may be submitted to **[INSERT-CONTACT-EMAIL]** within **14 days** of notification. Appeals should explain why the decision should be reconsidered and include any relevant context.

## Maintainers’ Responsibilities & Conflicts of Interest
- At least two maintainers should review reports where possible.  
- Maintainers must recuse themselves from handling incidents where they have a conflict (personal or professional).

## Acknowledgements
This Code is inspired by widely used community standards, including the Contributor Covenant and other open-source codes, adapted for our project’s governance and processes.

## Contact & Updates
- **Primary contact:** **[INSERT-CONTACT-EMAIL]**  
- **Backup contact (optional):** **[INSERT-BACKUP-EMAIL]**  
- **Last updated:** 2025-08-29

By participating in this project, you agree to abide by this Code of Conduct.




Dijiste:
ahora el Contributing


ChatGPT dijo:

Pensado durante 17s
markdown
Copiar código
<!--
SPDX-FileCopyrightText: HyperGrid-AI Maintainers
SPDX-License-Identifier: CC-BY-4.0
-->

# Contributing to HyperGrid-AI

Thanks for helping make HyperGrid-AI outstanding! This guide explains how to propose changes, open issues, and submit pull requests (PRs) that merge smoothly.

---

## 0) TL;DR (Quick Start)

```bash
# Clone
git clone https://github.com/<owner>/hypergrid-ai.git
cd hypergrid-ai

# Dev env (choose one)
# A) VS Code Devcontainer: open folder in container
# B) Nix: nix develop
# C) Host: install cmake, ninja, clang/gcc, python3, ccache, valgrind

# Configure & build (Release)
cmake --preset release
cmake --build --preset build -j

# Run tests
ctest --test-dir build --output-on-failure

# Format (before commit)
make format

# Sign your commit (DCO)
git commit -s -m "feat(core): add fast planner"
1) Development Environments
Devcontainer: .devcontainer/devcontainer.json provisions a ready-to-hack C++ toolchain.

Nix: flake.nix provides a reproducible dev shell (nix develop).

Host (Linux/macOS/Windows):

Required: CMake ≥ 3.20, Ninja, a C++20 compiler (Clang/GCC/MSVC), Python 3.

Helpful: clang-format, clang-tidy, cppcheck, iwyu, valgrind, ccache/sccache.

2) Build, Test & Presets
We ship CMakePresets.json for a consistent DX.

bash
Copiar código
# Debug
cmake --preset default-debug && cmake --build build -j && ctest --test-dir build -V

# Sanitizers
cmake --preset asan && ctest --test-dir build -V
cmake --preset ubsan && cmake --preset tsan

# Coverage (LLVM HTML)
cmake --preset coverage && cmake --build build -j && ctest --test-dir build
Optional accelerators:

Warnings policy: -DHYPERGRID_WARNINGS_AS_ERRORS=ON (see cmake/Warnings.cmake).

Precompiled headers: -DHYPERGRID_PCH=ON (see cmake/PCH.cmake).

3) Style, Lint, and Static Analysis
Formatting: .clang-format (LLVM tuned). Run make format or your IDE’s formatter.

clang-tidy: suggest fixes; we run it in CI (warn-only).

cppcheck / Include-What-You-Use: advisory in CI to keep includes tight.

ShellCheck / Hadolint: for scripts and Dockerfiles (advisory).

Codespell / markdownlint / Vale: docs quality and typos.

Keep changes focused and small. If tooling proposes large mechanical edits, put them in a separate PR.

4) Commits, DCO, and PRs
Conventional Commits for titles:

feat:, fix:, docs:, refactor:, perf:, test:, ci:, build:, chore:

DCO required: sign each commit with -s/--signoff.
Example trailer:

pgsql
Copiar código
Signed-off-by: Your Name <you@example.com>
PR checklist:

 Tests pass: ctest

 Code formatted

 Docs updated (if user-facing)

 DCO sign-off present

 SPDX headers on new files (MIT for code, CC-BY-4.0 for docs)

 Changelog note (label skip-changelog if truly internal)

We use lazy consensus and require 1–2 maintainer approvals for non-trivial changes.

5) Issues & Proposals
Bugs: provide repro steps, expected/actual behavior, OS/compiler/toolchain versions, logs.

Features: describe the problem, proposed API/UX, alternatives, and impact.

Questions: use the Question issue template.

Label your issue: type/bug, type/feature, type/docs, plus priority (P0, P1, P2) if known.

6) Security
Do not open public issues for vulnerabilities.
Use GitHub Security Advisories → Report a vulnerability (see SECURITY.md).

7) API & ABI Expectations
Public surface lives in include/. Keep headers self-contained and minimal.

Prefer small, noexcept, well-documented interfaces. Use strong types, avoid macros in APIs.

C API should remain stable; check exported symbols (verify/symbols_allowlist.txt) and run the ABI workflows when changing shared libraries.

Breaking changes require a major version bump (SemVer) and a clear migration note.

8) Performance & Benchmarks
Any performance claim must include:

Protocol (dataset/hardware/flags/OS/compiler)

CSV results (p50/p95/p99, iterations)

Repro steps

Use the benchmark harness; compare with tools/bench_compare.py and thresholds in verify/bench_thresholds.json.

9) Dependencies & Licensing
Prefer standard library and small, well-maintained dependencies.

License policy: allow MIT/BSD/Apache/ISC/MPL/LGPL; deny SSPL/AGPL; review GPL/EPL/CDDL.

Validate with an SBOM:

bash
Copiar código
# Example (local): syft dir:. -o spdx-json=sbom.spdx.json
python3 tools/sbom_license_check.py sbom.spdx.json
Add SPDX headers to new files. Keep REUSE compliance happy.

10) Docs
Write concise, actionable docs in docs/ and README.md.

Build/reference: MkDocs and Doxygen (where applicable). Keep links valid (link-checker runs in CI).

Use inclusive language and clear examples. Vale style checks are advisory.

11) CI, Checks, and “Green PRs”
PRs require only the baseline workflow: CI Required (Baseline).

Scanners (CodeQL, Semgrep, Trivy, OSV, etc.) run on schedule or manually; they are advisory by default.

To enforce stricter gates, see docs/REENABLE_STRICT_CI.md and branch protection settings.

12) Release Notes & Changelog
We follow SemVer.

For user-visible changes, add a clear entry (or ensure labels enable automated release tooling).

Releases ship with checksums, SBOMs (SPDX/CycloneDX), signatures/provenance.

13) How to Get a PR Reviewed Fast
Keep the diff focused (< ~400 lines ideally).

Include tests and docs updates.

Explain why the change is needed and how you tested it.

Mark follow-ups as separate issues instead of mixing multiple concerns.

14) Community Standards
You must follow the Code of Conduct.

Be kind, constructive, and professional. We welcome “good first issues” contributions—look for the label!

15) Contacts
General: open an issue with the appropriate template.

Security: see SECURITY.md (private advisories).

Maintainers: listed in CODEOWNERS.