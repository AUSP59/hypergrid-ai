#!/usr/bin/env python3
import os, json, sys, glob
thr = json.load(open("verify/size_budget.json"))
max_bin = int(thr.get("max_binary_bytes", 0))
max_lib = int(thr.get("max_lib_bytes", 0))
overs = []
for f in glob.glob("build/**", recursive=True):
    if os.path.isfile(f):
        sz = os.path.getsize(f)
        if f.endswith((".so",".dylib",".dll",".a",".lib")) and max_lib and sz > max_lib:
            overs.append((f, sz, max_lib))
        if os.access(f, os.X_OK) and not any(f.endswith(ext) for ext in (".sh",".py",".bat",".cmd")) and max_bin and sz > max_bin:
            overs.append((f, sz, max_bin))
if overs:
    print("Size budget exceeded:")
    for f, sz, lim in overs:
        print(f"* {f}: {sz} > {lim} bytes")
    sys.exit(1)
print("Size check OK.")
