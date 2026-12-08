#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v019_parity.c -o "$work/parity"
"$work/parity" > "$work/parity.pcm"
printf '%s  %s\n' 844abaeeb210a6bdb6256b614bb1cbfe05c78b8b40d24cd6d62acf204655f1f2 "$work/parity.pcm" | sha256sum -c -
