#!/usr/bin/env python3
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ok = True
for dp,_,fs in os.walk(ROOT):
  for f in fs:
    if f.endswith(('.cpp','.hpp','.h','.c','.cu','.cuh')):
      p = os.path.join(dp,f)
      with open(p,'r',encoding='utf-8',errors='ignore') as fh:
        head = fh.read(300)
      if 'SPDX-License-Identifier:' not in head:
        print('MISSING SPDX:', os.path.relpath(p, ROOT))
        ok = False
print('SPDX OK' if ok else 'SPDX MISSING')
sys.exit(0 if ok else 1)
