#!/usr/bin/env python3
import json, sys
from jsonschema import validate, Draft202012Validator

def load(p): 
    with open(p,'r',encoding='utf-8') as f: return json.load(f)

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("usage: validate_schemas.py schema.json payload.json")
        sys.exit(2)
    schema = load(sys.argv[1])
    payload = load(sys.argv[2])
    Draft202012Validator(schema).validate(payload)
    print("OK")
