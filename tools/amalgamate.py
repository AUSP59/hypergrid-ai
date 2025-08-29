#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
import os, re, sys
root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
incdir = os.path.join(root, 'include')
out = os.path.join(incdir, 'hypergrid_single.hpp')
seen=set()
order=[]
def collect(path):
    if path in seen: return
    seen.add(path); order.append(path)
    with open(path,'r',encoding='utf-8') as f:
        for line in f:
            m = re.match(r'\s*#\s*include\s+\"hypergrid/(.+)\"', line)
            if m:
                p = os.path.join(incdir, 'hypergrid', m.group(1))
                if os.path.exists(p): collect(p)
root_hdr = os.path.join(incdir, 'hypergrid', 'hex.hpp')
collect(root_hdr)
with open(out,'w',encoding='utf-8') as o:
    o.write('// SPDX-License-Identifier: Apache-2.0\n#pragma once\n')
    for p in order:
        with open(p,'r',encoding='utf-8') as f:
            for line in f:
                if line.strip().startswith('#include "hypergrid/'): continue
                o.write(line)
print('Wrote', out)
