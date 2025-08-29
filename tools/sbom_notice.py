#!/usr/bin/env python3
import json, sys
spdx = json.load(open(sys.argv[1]))
print("THIRD-PARTY NOTICES")
print("====================\n")
for c in spdx.get("components", []):
    name = c.get("name"); ver = c.get("version","")
    lic = None
    for l in c.get("licenses", []):
        if "id" in l.get("license", {}):
            lic = l["license"]["id"]
    if name:
        print(f"- {name} {ver} : {lic or 'UNKNOWN'}")
