#!/usr/bin/env python3
import csv, sys, json, math
thr = json.load(open("verify/bench_thresholds.json"))
max_reg = float(thr.get("max_regression_pct", 5.0))
def load(path):
  d = {}
  with open(path) as f:
    r = csv.DictReader(f)
    for row in r:
      d[row["name"]] = float(row["ns_per_op"])
  return d
base = load(sys.argv[1]); new = load(sys.argv[2])
bad = []
for name, base_ns in base.items():
  if name in new:
    ns = new[name]
    if base_ns > 0:
      pct = (ns - base_ns) / base_ns * 100.0
      if pct > max_reg + 1e-9:
        bad.append((name, base_ns, ns, pct))
if bad:
  print("Regressions > %.2f%%:" % max_reg)
  for name, b, n, pct in bad:
    print(f"* {name}: {b:.2f} -> {n:.2f} ns/op (+{pct:.2f}%)")
  sys.exit(1)
print("No regressions beyond threshold (%.2f%%)." % max_reg)
