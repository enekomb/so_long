#!/bin/bash
# Checks that so_long refuses each kind of wrong map with its own message.
# Usage: make test
set -u
cd "$(dirname "$0")/.." || exit 1

FOLDER=$(mktemp -d)
trap 'rm -rf "$FOLDER"' EXIT
failures=0

# expect_error MESSAGE MAP
expect_error() {
	local message=$1 map=$2 output
	printf '%b' "$map" > "$FOLDER/map.ber"
	if output=$(./so_long "$FOLDER/map.ber" 2>&1) || [ "$output" != "Error"$'\n'"$message" ]; then
		printf 'FAIL: "%s", but the program said: %s\n' "$message" "$output"
		failures=$((failures + 1))
	else
		printf 'OK: %s\n' "$message"
	fi
}

expect_error "The map is empty" ""
expect_error "The map has an empty line" "11111\n\n1PCE1\n11111\n"
expect_error "The map has to be a rectangle" "11111\n1PCE1\n1111\n"
expect_error "The map has to be closed by walls" "11111\n1PCE0\n11111\n"
expect_error "The map can only have the characters 01CEPX" "111111\n1PCEZ1\n111111\n"
expect_error "The map needs exactly one player" "111111\n1PCEP1\n111111\n"
expect_error "The map needs exactly one exit" "111111\n1PCEE1\n111111\n"
expect_error "The map needs something to collect" "11111\n1P0E1\n11111\n"
expect_error "The player cannot reach the exit" "1111111\n1PC01E1\n1111111\n"
expect_error "The player cannot collect everything" "111111\n1CXPE1\n111111\n"

printf '%d failures\n' "$failures"
[ "$failures" -eq 0 ]
