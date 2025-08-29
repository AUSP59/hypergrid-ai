#!/usr/bin/env python3
import sys, pathlib
header = "// SPDX-License-Identifier: MIT\n"
for p in sys.argv[1:]:
    path = pathlib.Path(p)
    txt = path.read_text(encoding="utf-8", errors="ignore")
    if "SPDX-License-Identifier" not in txt.splitlines()[0:3]:
        path.write_text(header + txt, encoding="utf-8")
        print("Updated", p)
