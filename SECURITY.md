<!--
SPDX-FileCopyrightText: HyperGrid-AI Maintainers
SPDX-License-Identifier: CC-BY-4.0
-->

# Security Policy

We take the security of HyperGrid-AI and its users seriously. This document explains **how to report vulnerabilities**, how we **triage & fix** them, and what’s considered **in scope**.

_Last updated: 2025-08-29_

---

## Report a Vulnerability (Private)

- **Preferred:** GitHub → **Security** → **Advisories** → _Report a vulnerability_ (private draft advisory to maintainers).
- **Fallback e-mail:** **security@your-domain.example** (PGP: `0xDEADBEEF…`, fingerprint: `XXXX XXXX XXXX XXXX XXXX XXXX XXXX XXXX XXXX XXXX`).  
  *If you need our public key, request it in the advisory; we’ll reply with the key and keyservers.*

Include (when possible):
- Affected versions/commits, environment (OS/Compiler), PoC, impact, prerequisites, and proposed fix/mitigation.
- Whether the issue was disclosed elsewhere or impacts other projects.

> **Do not** create a public issue for vulnerabilities.

---

## Acknowledgement & SLAs

We follow CVSS v3.1 for severity. Target timelines (business days):

| Severity | Acknowledge | Initial Assessment | Fix/Advisory |
|---------:|:-----------:|:------------------:|:------------:|
| Critical | 48h         | 3 days             | ≤ 7 days     |
| High     | 48h         | 5 days             | ≤ 14 days    |
| Medium   | 5 days      | 10 days            | ≤ 30 days    |
| Low      | 5 days      | 15 days            | ≤ 90 days    |

If a full fix is not feasible within the window, we will publish **mitigations** and a **timeline**.

---

## Supported Versions (Security Fixes)

We use **SemVer** and support:
- `main` (next minor/patch)
- The **latest minor release line** (e.g., `vX.Y.z`)
- Previous minor line for **6 months** after the next minor ships

Older lines become **End-of-Life (EOL)** and won’t receive fixes.

---

## Coordinated Disclosure & CVEs

- We practice **coordinated disclosure** with a default **90-day** embargo from initial report (shorter if actively exploited; longer by mutual agreement).
- We use **GitHub Security Advisories** to request a **CVE ID** and publish credits (opt-in).
- We will:
  - Patch on `main` and supported branches
  - Cut releases with **checksums**, **SLSA provenance**, **cosign** signatures, and **SBOMs**
  - Publish the advisory with remediation steps and affected ranges

---

## Scope & Impact

**In scope**
- Memory safety, UB, data races, logic flaws leading to DoS, info leak, privilege escalation, RCE within **HyperGrid-AI** code or its CLI.
- Supply-chain issues in our **release process** (signing/provenance/SBOM).
- Misconfigurations in our **containers** and packaging artifacts.

**Out of scope**
- Vulnerabilities that require **non-default**, obviously dangerous flags (e.g., disabling hardening), or **unsupported** platforms.
- Issues solely in **downstream dependencies** (report upstream; we track & mitigate).
- Denial of service that requires **pathological inputs** with unrealistic resource assumptions.
- Problems outside this repository (e.g., hosting, mirrors we do not control).

---

## Exploit/PoC Handling

- Provide minimal PoC; we’ll reproduce in a **private** branch and CI.  
- If PoC includes sensitive data or private keys, **do not send**; share a redacted version and request a secure channel.

---

## Hardening & Supply Chain (What We Already Do)

- **No telemetry.**  
- Reproducible builds, deterministic source archives.  
- **Sanitizers** (ASan/UBSan/TSan), **fuzzing**, **Valgrind**, static analysis (CodeQL, clang-tidy, Semgrep) and policy checks (OPA on SBOM).  
- **SBOM** (SPDX/CycloneDX), **OpenSSF Scorecard**, **SLSA provenance**, **cosign** signatures/attestations.  
- License policy: allow MIT/BSD/Apache/ISC/MPL/LGPL; deny AGPL/SSPL; review GPL/EPL/CDDL.  
- Secure CI defaults (limited permissions, minimal PR surface).

---

## Secret Exposure

If you find exposed secrets (tokens/keys) related to this project:
1. Report privately as above.
2. We will rotate the secret, audit usage, and invalidate caches/artifacts if relevant.
3. Disclosures of **third-party** credentials should be reported to the owner/provider.

---

## How We Ship Fixes

1. Patch and tests merged privately into a security branch.
2. Backport to supported branches.
3. Release artifacts with **checksums**, **provenance**, **signatures**, updated **SBOMs**.
4. Publish the advisory + CVE and notify in release notes.

---

## Safe Harbor (Good-Faith Research)

We will not pursue action against researchers who:
- Follow this policy, act in **good faith**, and avoid privacy violations or service disruption.
- Do **not** access data beyond what is necessary to prove the vulnerability.
- Provide us a reasonable time to remediate before public disclosure.

---

## Contact & Keys

- Primary: **security@your-domain.example**  
- Backup: **security-backup@your-domain.example**  
- PGP: fingerprint `XXXX XXXX XXXX XXXX XXXX XXXX XXXX XXXX XXXX XXXX`

---

## Non-Security Issues

For bugs, feature requests, or questions, use GitHub **Issues** with the appropriate template. Security-only topics must use **Advisories** or the e-mail above.

---

## Credits

We appreciate responsible disclosures and will credit researchers in advisories (with consent). Thank you for helping keep HyperGrid-AI users safe.