#!/usr/bin/env python3
import json, sys, math

def load(path):
    with open(path,"r",encoding="utf-8") as f:
        return json.load(f)

def extract(bjson):
    # expect google-benchmark JSON
    res = {}
    for b in bjson.get("benchmarks", []):
        name = b["name"]
        time = b.get("cpu_time", b.get("real_time"))
        res[name] = time
    return res

def compare(cur, base, allowed=1.10):
    regressions = []
    for k,v in cur.items():
        if k in base:
            ratio = v / base[k] if base[k] else float('inf')
            if ratio > allowed:
                regressions.append((k, ratio))
    return regressions

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("usage: bench_compare.py CUR.json BASELINE.json [allowed_ratio=1.10]")
        sys.exit(2)
    cur = extract(load(sys.argv[1]))
    base = extract(load(sys.argv[2]))
    allowed = float(sys.argv[3]) if len(sys.argv)>3 else 1.10
    reg = compare(cur, base, allowed)
    if reg:
        print("REGRESSIONS:", reg)
        sys.exit(1)
    print("OK: no regressions vs baseline (allowed ratio %.2f)" % allowed)
