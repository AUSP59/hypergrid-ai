# GitHub Zero-Red Checklist

- [ ] Push this repo to GitHub.
- [ ] Settings → Branches → Branch protection (for `main`):
      - Enable **Require status checks to pass**.
      - Select only **CI Required (Baseline)** as **Required**.
      - (Optional) Require PR reviews.
- [ ] Add status badges once the repo slug is final (owner/repo).
- [ ] Re-enable strict gates when ready (see `docs/REENABLE_STRICT_CI.md`).
