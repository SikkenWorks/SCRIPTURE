#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v019_parity.c -o "$work/parity"
"$work/parity" > "$work/parity.pcm"
sha256sum "$work/parity.pcm"
if [ -n "${1:-}" ]; then printf '%s  %s\n' "$1" "$work/parity.pcm" | sha256sum -c -; fi
