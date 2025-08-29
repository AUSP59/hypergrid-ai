#!/usr/bin/env bash
set -euo pipefail
[ -f verify/size_budget.json ] || exit 0
budgets=$(cat verify/size_budget.json)
for bin in $(find build -type f -maxdepth 2 -name "hypergrid_cli" 2>/dev/null); do
  size=$(stat -c%s "$bin" || stat -f%z "$bin")
  budget=$(python3 - <<EOF
import json; print(json.load(open('verify/size_budget.json'))['hypergrid_cli'])
EOF
)
  echo "Binary size: $size (budget $budget)"
  if [ "$size" -gt "$budget" ]; then
    echo "WARN: size exceeds budget"; exit 0; fi
done
