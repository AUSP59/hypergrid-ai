package sbom

default allow = true

deny[msg] {
  some c
  c := input.components[_]
  some v
  v := c.vulnerabilities[_]
  sev := lower(v.severity)
  sev == "critical" or sev == "high"
  msg := sprintf("vulnerability %s@%s %s", [c.name, c.version, v.id])
}

deny[msg] {
  some c
  c := input.components[_]
  some l
  l := c.licenses[_]
  lic := l.license.id
  lic == "AGPL-3.0-only" or lic == "AGPL-3.0-or-later" or lic == "SSPL-1.0"
  msg := sprintf("disallowed license %s in %s@%s", [lic, c.name, c.version])
}
