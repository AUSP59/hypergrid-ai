# Formatting & Blame Hygiene

- Run `clang-format` before committing.
- When performing a repo-wide reformat, use a single commit with message:
  `clang-format: apply project-wide style`
  Then add its SHA to `.git-blame-ignore-revs` so `git blame` stays useful.

`git config blame.ignoreRevsFile .git-blame-ignore-revs`
