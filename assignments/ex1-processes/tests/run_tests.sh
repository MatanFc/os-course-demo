#!/usr/bin/env bash
# Run every test case in tests/cases against the given binary.
#   tests/<name>.in        stdin for the program
#   tests/<name>.expected  exact expected stdout
#   tests/<name>.code      expected exit status (optional, default 0)
# Usage (from the assignment folder): tests/run_tests.sh build/myrun
# Works with the bash 3.2 that ships with macOS.

set -u
BIN="${1:?usage: run_tests.sh <binary>}"
CASES_DIR="$(dirname "$0")/cases"
TIMEOUT_SECS=10
pass=0
fail=0
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT

for input in "$CASES_DIR"/*.in; do
    name="$(basename "$input" .in)"
    expected="$CASES_DIR/$name.expected"
    want_code=0
    [ -f "$CASES_DIR/$name.code" ] && want_code="$(cat "$CASES_DIR/$name.code")"

    # Run with a timeout that works on macOS and Linux (no `timeout` needed).
    "$BIN" < "$input" > "$tmp/out" 2> "$tmp/err" &
    pid=$!
    ( sleep "$TIMEOUT_SECS"; kill -9 "$pid" 2>/dev/null ) &
    watcher=$!
    wait "$pid"
    got_code=$?
    kill "$watcher" 2>/dev/null
    wait "$watcher" 2>/dev/null

    if [ "$got_code" -ge 128 ] && [ "$got_code" -ne "$want_code" ]; then
        echo "FAIL $name: crashed or timed out (status $got_code)"
        sed 's/^/     /' "$tmp/err" | head -20
        fail=$((fail + 1))
    elif ! cmp -s "$tmp/out" "$expected"; then
        echo "FAIL $name: wrong output"
        diff "$expected" "$tmp/out" | head -20 | sed 's/^/     /'
        fail=$((fail + 1))
    elif [ "$got_code" -ne "$want_code" ]; then
        echo "FAIL $name: exit status $got_code, expected $want_code"
        fail=$((fail + 1))
    elif grep -q -E 'ERROR: (AddressSanitizer|LeakSanitizer)|runtime error:' "$tmp/err"; then
        echo "FAIL $name: sanitizer report"
        sed 's/^/     /' "$tmp/err" | head -20
        fail=$((fail + 1))
    else
        echo "PASS $name"
        pass=$((pass + 1))
    fi
done

echo "-----"
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
