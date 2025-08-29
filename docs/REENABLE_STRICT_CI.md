# Re-enable Strict CI Gates

This repo defaults to **advisory** scanners to keep PRs green. To enforce them:
1. Edit each workflow in `.github/workflows/` and re-add `pull_request:` triggers.
2. Remove `continue-on-error: true` from the jobs you want to be **blocking**.
3. In **Settings → Branches**, add those jobs as **Required** status checks.
