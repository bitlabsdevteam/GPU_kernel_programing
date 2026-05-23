#!/usr/bin/env bash
set -u

failures=0

require_file() {
  if [ ! -f "$1" ]; then
    echo "[missing] $1"
    failures=$((failures + 1))
  else
    echo "[ok] $1"
  fi
}

require_dir() {
  if [ ! -d "$1" ]; then
    echo "[missing] $1"
    failures=$((failures + 1))
  else
    echo "[ok] $1"
  fi
}

echo "== Repository Structure =="
require_file AGENTS.MD
require_file PRODUCTION_READINESS.md
require_file scripts/env_check.sh
require_file scripts/verify_repository.sh

for n in $(seq 1 12); do
  session_dir=$(find . -maxdepth 1 -type d -name "session_${n}_*" | sort | head -n 1)
  if [ -z "$session_dir" ]; then
    echo "[missing] session_${n}_*"
    failures=$((failures + 1))
    continue
  fi
  require_dir "$session_dir"
  require_file "$session_dir/README.md"
done

echo
echo "== Static Content Checks =="
if grep -R "0[6]66" AGENTS.MD PRODUCTION_READINESS.md session_* >/dev/null 2>&1; then
  echo "[fail] found world-writable permissions"
  failures=$((failures + 1))
else
  echo "[ok] no world-writable permissions"
fi

if grep -R "TO""DO\\|FIX""ME" AGENTS.MD PRODUCTION_READINESS.md session_* >/dev/null 2>&1; then
  echo "[fail] found unfinished-work markers"
  failures=$((failures + 1))
else
  echo "[ok] no unfinished-work markers"
fi

if grep -R "%p[x]" session_* >/dev/null 2>&1; then
  echo "[fail] found raw pointer logging"
  failures=$((failures + 1))
else
  echo "[ok] no raw pointer logging"
fi

echo
if [ "$failures" -eq 0 ]; then
  echo "Repository verification passed."
else
  echo "Repository verification failed: $failures issue(s)."
fi

exit "$failures"
