#!/usr/bin/env bash
set -euo pipefail
codespell || true
yamllint . || true
