#!/usr/bin/env python3
import sys, pathlib
OK=True
for p in pathlib.Path('.').rglob('*.*'):
    if any(s in str(p) for s in ['.git','build','docs/doxygen','CMakeFiles','.png','.jpg','.zip','.tgz']): continue
    try:
        txt = p.read_text(encoding='utf-8', errors='ignore').splitlines()
    except: 
        continue
    if not any('SPDX-License-Identifier:' in line for line in txt[:5]):
        print('Missing SPDX header:', p)
        OK=False
print('OK' if OK else 'FAIL')
sys.exit(0 if OK else 1)
