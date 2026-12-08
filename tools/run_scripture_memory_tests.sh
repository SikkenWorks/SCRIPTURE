#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
for mode in normal sanitized; do
 flags=-O2
 if [ "$mode" = sanitized ]; then flags='-O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -no-pie'; fi
 cc -std=c11 $flags -DRUPTURE_BUILD -DSCRIPTURE_MEMORY=1 -DETCH_P05_MULTI=1 -DETCH_STORE_OWNED_ENABLED=1 -I"$src" tests/test_scripture_memory.c "$src/wave_store.c" "$src/native_project_codec.c" "$src/native_pattern_bank.c" "$src/native_performance.c" "$src/native_fx.c" "$src/rupture_eq2.c" -lm -o "$work/memory"
 "$work/memory"
done
