#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
files=""
for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v017.c $files -lm -o "$work/sing"
"$work/sing"
cc -std=c11 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v017.c $files -lm -o "$work/sing-san"
"$work/sing-san"
sh tools/run_scripture_v016_tests.sh
