#!/usr/bin/env python3
import sys, json
ALLOWED = {"MIT","BSD-2-Clause","BSD-3-Clause","Apache-2.0","ISC","MPL-2.0","LGPL-2.1-only","LGPL-2.1-or-later","LGPL-3.0-only","LGPL-3.0-or-later"}
DENY = {"SSPL-1.0","AGPL-3.0-only","AGPL-3.0-or-later"}
WARN = {"GPL-3.0-only","GPL-3.0-or-later","EPL-2.0","CDDL-1.0"}
def main(path):
    data = json.load(open(path))
    bad = []; warn = []
    comps = data.get("components") or data.get("packages") or []
    for c in comps:
        name = c.get("name") or c.get("PackageName") or "UNKNOWN"
        ver = c.get("version") or c.get("PackageVersion") or ""
        licenses = []
        for l in c.get("licenses", []):
            lic = l.get("license",{}).get("id") or l.get("license",{}).get("name")
            if lic: licenses.append(lic)
        if not licenses:
            # try licenseDeclared (spdx 2.2 package)
            licdecl = c.get("licenseDeclared")
            if licdecl: licenses.append(licdecl)
        s = set(licenses)
        if s & DENY:
            bad.append((name,ver, (s & DENY).pop()))
        elif s & WARN or not s:
            lic = (s & WARN).pop() if (s & WARN) else "UNKNOWN"
            warn.append((name,ver, lic))
    if bad:
        print("Disallowed licenses detected:")
        for n,v,l in bad: print(f"* {n} {v} : {l}")
        sys.exit(1)
    if warn:
        print("Licenses requiring review:")
        for n,v,l in warn: print(f"* {n} {v} : {l}")
    else:
        print("All component licenses allowed.")
if __name__=="__main__":
    if len(sys.argv)<2:
        print("Usage: sbom_license_check.py <sbom.spdx.json>"); sys.exit(2)
    main(sys.argv[1])
