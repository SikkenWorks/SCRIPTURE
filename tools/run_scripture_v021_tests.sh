#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
files=""
for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v021_live.c $files -lm -o "$work/live"
"$work/live"
sh tools/run_scripture_memory_tests.sh
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_render.c $files -lm -o "$work/cxs"
"$work/cxs" > "$work/cxs.pcm"
printf '%s  %s\n' 7998d5969da1731e2559da2dbd67c0dd2ed383d543b9f19bc7420dee44e9ee21 "$work/cxs.pcm" | sha256sum -c -
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v017.c $files -lm -o "$work/sing"
"$work/sing"
python tools/check_scripture_intro.py
