#!/usr/bin/env python3
import json, sys, os
sbom = sys.argv[1] if len(sys.argv)>1 else "SBOM.cdx.json"
out = sys.argv[2] if len(sys.argv)>2 else "NOTICE-THIRDPARTY.txt"
if not os.path.exists(sbom):
    print("SBOM not found:", sbom); sys.exit(0)
with open(sbom,'r',encoding='utf-8') as f:
    data = json.load(f)
lines = ["THIRD-PARTY NOTICES\n"]
for c in data.get("components", []):
    name = c.get("name","unknown")
    lic = ",".join([l.get("license",{}).get("id","") for l in c.get("licenses",[])])
    lines.append(f"- {name} ({lic})")
with open(out,'w',encoding='utf-8') as f:
    f.write("\n".join(lines))
print("Wrote", out)
