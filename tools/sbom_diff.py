#!/usr/bin/env python3
import json, sys
def comps(sbom):
  items = set()
  for c in sbom.get("components", []):
    name = c.get("name"); version = c.get("version")
    items.add((name, version))
  return items
a = json.load(open(sys.argv[1]))
b = json.load(open(sys.argv[2]))
A = comps(a); B = comps(b)
added = B - A; removed = A - B
print("Added components:"); [print(f"+ {n} {v}") for n,v in sorted(added) if n]
print("Removed components:"); [print(f"- {n} {v}") for n,v in sorted(removed) if n]
