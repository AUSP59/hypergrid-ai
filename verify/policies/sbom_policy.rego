package sbom.policy

deny[msg] {
  input.components[_].licenses[_].license.id == "GPL-3.0-only"
  msg := "GPL-3.0-only disallowed for core linkage"
}
