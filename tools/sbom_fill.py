#!/usr/bin/env python3
import hashlib, pathlib, re
doc = pathlib.Path('sbom/hypergrid.spdx')
if not doc.exists():
    print('SBOM not found'); raise SystemExit(1)
txt = doc.read_text(encoding='utf-8')
paths = ['include/hypergrid/hex.hpp']
for p in paths:
    data = pathlib.Path(p).read_bytes()
    h = hashlib.sha256(data).hexdigest()
    txt = txt.replace('SHA256: TO_BE_FILLED_POST_BUILD', 'SHA256: '+h)
doc.write_text(txt, encoding='utf-8')
print('SBOM updated')
