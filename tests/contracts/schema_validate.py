
#!/usr/bin/env python3
import json, sys, os
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
import subprocess

schema = ROOT / "schemas" / "astar_request.schema.json"
payload = Path(__file__).parent / "astar_request.json"
subprocess.check_call([sys.executable, str(ROOT/"scripts"/"validate_schemas.py"), str(schema), str(payload)])
print("Schema OK")
