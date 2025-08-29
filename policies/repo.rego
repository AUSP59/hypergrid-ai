package repo.policy

deny[msg] {
  input.pr_title == ""
  msg := "PR title must not be empty"
}
