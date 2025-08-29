#!/usr/bin/env python3
import json, subprocess, sys, pathlib, re
th = json.loads(pathlib.Path("verify/coverage_thresholds.json").read_text())
build = pathlib.Path("build")
unit = list(build.rglob("unit_tests"))
if not unit:
    print("No unit_tests binary found; skipping coverage gate."); sys.exit(0)
binpath = str(unit[0])
cmd = ["llvm-cov","report",binpath,"-instr-profile=coverage/coverage.profdata"]
out = subprocess.check_output(cmd, text=True, stderr=subprocess.STDOUT)
m = re.search(r'lines\.*:\s+(\d+\.\d+)%.*functions\.*:\s+(\d+\.\d+)%.*regions\.*:\s+(\d+\.\d+)%', out, re.S)
if not m:
    print(out)
    print("Could not parse llvm-cov report."); sys.exit(1)
lines, funcs, regions = map(float, m.groups())
ok = (lines>=th.get("lines",0)) and (funcs>=th.get("functions",0)) and (regions>=th.get("branches",0))
print(f"Coverage: lines={lines:.1f}% functions={funcs:.1f}% regions={regions:.1f}% (thresholds {th})")
sys.exit(0 if ok else 2)
