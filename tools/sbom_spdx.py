#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
import os, sys, datetime, hashlib
root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
def files():
    for base, _, fs in os.walk(root):
        for f in fs:
            if '.git' in base or '/build' in base: continue
            p = os.path.join(base, f)
            yield p
def sha256(p):
    h = hashlib.sha256()
    with open(p,'rb') as f:
        while True:
            b = f.read(65536)
            if not b: break
            h.update(b)
    return h.hexdigest()
print('SPDXVersion: SPDX-2.3')
print('DataLicense: CC0-1.0')
print('SPDXID: SPDXRef-DOCUMENT')
print('DocumentName: HyperGrid-AI')
print('DocumentNamespace: https://example.com/spdx/hypergrid-ai/' + datetime.datetime.utcnow().strftime('%Y%m%d%H%M%S'))
print('Creator: Tool: sbom_spdx.py')
print('Created: ' + datetime.datetime.utcnow().strftime('%Y-%m-%dT%H:%M:%SZ'))
for p in files():
    rid = 'SPDXRef-' + hashlib.sha1(p.encode()).hexdigest()
    print('\nFileName: ' + os.path.relpath(p, root))
    print('SPDXID: ' + rid)
    print('FileChecksum: SHA256: ' + sha256(p))
    print('LicenseConcluded: Apache-2.0')
    print('LicenseInfoInFile: Apache-2.0')
