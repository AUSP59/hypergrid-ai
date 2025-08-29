# CI Surface Policy

- We keep a single **required** PR check: `CI Required (Baseline)`.
- All heavy scanners run **scheduled/manual** to avoid PR noise and red Xs.
- We **avoid `pull_request_target`** for security and to reduce PR check surface.
