#!/bin/sh
# Build the unit tests with warnings and sanitizers, run them, and clean up.
# Exits non-zero if the build fails or any test fails.

set -e

# raylib is only needed for its headers (data_structures.h includes raylib.h);
# the hash map code does not call into the library, so we do not link it.
CFLAGS="-g -Wall -Wextra -fsanitize=address,undefined -fno-omit-frame-pointer $(pkg-config --cflags raylib)"

BIN_DIR=$(mktemp -d)
trap 'rm -rf "$BIN_DIR"' EXIT

cc $CFLAGS test_hash_map.c hash_map.c -o "$BIN_DIR/test_hash_map"
"$BIN_DIR/test_hash_map"
