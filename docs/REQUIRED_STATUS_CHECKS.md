# Required Status Checks (GitHub)

To keep PRs green while still surfacing advisory findings:

1. Go to **Settings → Branches → Branch protection rules** (choose your default branch, e.g., `main`).  
2. Enable **Require status checks to pass before merging**.  
3. **Select only** this check as required:  
   - `CI Required (Baseline)`  
4. (Optional) Also require `Require pull request reviews before merging`.
5. Leave all other CI jobs **not required** (they run in *warn‑only* mode and never block merges).
