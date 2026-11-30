#!/usr/bin/env bash
# Checks that every given .simple program PARSES (milestone M1 DoD).
# A syntax error is reported by yyparse() as "error: ..." on stderr before
# anything runs, so a program passes if stderr has no such line. Runtime
# behavior is ignored: array statements are still stubs, so programs may
# hit runtime errors or loop forever (cut off by the timeout).
#
# Usage: scripts/parse_check.sh [path/to/simple] file.simple ...

set -u
BIN="${1:-./simple}"; shift || true
[ -x "$BIN" ] || { echo "parse_check: '$BIN' not found (run 'make' first)" >&2; exit 2; }
[ $# -gt 0 ] || { echo "usage: $0 path/to/simple file.simple ..." >&2; exit 2; }

fail=0
for prog in "$@"; do
  err="$(timeout 2 "$BIN" "$prog" 2>&1 >/dev/null)"
  if printf '%s\n' "$err" | grep -q '^error:'; then
    echo "FAIL $prog: $(printf '%s\n' "$err" | grep '^error:' | head -1)"
    fail=$((fail + 1))
  else
    echo "ok   $prog"
  fi
done
echo
echo "Parse check: $(( $# - fail ))/$# parsed"
[ "$fail" -eq 0 ]
