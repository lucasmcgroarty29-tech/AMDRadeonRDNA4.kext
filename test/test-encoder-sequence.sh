#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
TMP_BASE=${TMPDIR:-/tmp}
BIN=$(mktemp "${TMP_BASE%/}/rdna4-encoder-sequence.XXXXXX")
trap 'rm -f "$BIN"' EXIT HUP INT TERM

${CXX:-c++} -std=c++17 -Wall -Wextra -Werror -pedantic \
    -I"$ROOT/tools/metal/native" \
    -o "$BIN" "$ROOT/test/test-encoder-sequence.cpp"
"$BIN"
