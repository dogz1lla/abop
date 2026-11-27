#!/bin/sh
# Build each unit test with warnings and sanitizers, run them, and clean up.
# Exits non-zero if a build fails or any test fails.

set -e

# raylib is only needed for its headers (data_structures.h includes raylib.h);
# the code under test does not call into the library, so we do not link it.
CFLAGS="-g -Wall -Wextra -fsanitize=address,undefined -fno-omit-frame-pointer $(pkg-config --cflags raylib)"

BIN_DIR=$(mktemp -d)
trap 'rm -rf "$BIN_DIR"' EXIT

echo "== hash map"
cc $CFLAGS test_hash_map.c hash_map.c -o "$BIN_DIR/test_hash_map"
"$BIN_DIR/test_hash_map"

echo "== generator parser"
cc $CFLAGS test_generator_parser.c generator_parser.c hash_map.c -o "$BIN_DIR/test_generator_parser"
"$BIN_DIR/test_generator_parser"
