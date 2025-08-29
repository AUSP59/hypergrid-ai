import json, sys, pathlib, subprocess

th = json.loads(pathlib.Path("verify/coverage_thresholds.json").read_text())
# Users may adapt to parse llvm-cov summary; here we simply print desired thresholds.
print("Desired thresholds:", th)
