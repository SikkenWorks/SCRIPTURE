#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
for t in v016 v015 v014 v013 speech human text phonemes vocal_cxs kernel_ubsan personality; do
 cc -std=c11 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -DKERNEL_ONLY -DRUPTURE_BUILD=1 -I"$src" "tests/test_scripture_$t.c" -o "$work/$t"
 "$work/$t"
done
files=""
for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_render.c $files -lm -o "$work/render"
"$work/render" > "$work/cxs.pcm"
printf '%s  %s\n' 7998d5969da1731e2559da2dbd67c0dd2ed383d543b9f19bc7420dee44e9ee21 "$work/cxs.pcm" | sha256sum -c -
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_vocal_cxs.c $files -lm -o "$work/vocal"
"$work/vocal"
sh tools/run_scripture_memory_tests.sh
python3 tools/check_scripture_intro.py
