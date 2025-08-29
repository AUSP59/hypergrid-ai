#!/usr/bin/env python3
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
paths = ["src","include","apps","tests","bench","fuzz","docs","web"]
codeowners = os.path.join(ROOT,".github","CODEOWNERS")
if not os.path.exists(codeowners):
    print("No CODEOWNERS; skip")
    sys.exit(0)
with open(codeowners,"r",encoding="utf-8",errors="ignore") as f:
    rules = [l.strip().split()[0] for l in f if l.strip() and not l.strip().startswith("#")]
missing = []
for p in paths:
    matched = any(re.fullmatch(r.replace(".", r"\.").replace("*",".*"), p) for r in rules)
    if not matched:
        missing.append(p)
print({"missing":missing})
sys.exit(1 if missing else 0)
