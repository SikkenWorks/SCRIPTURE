#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
files="audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx"
compile() {
 dir=$1; test=$2; out=$3; shift 3
 set -- "$@"; for f in $files; do set -- "$@" "$dir/$f.c"; done
 cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$dir" "$test" "$@" -lm -o "$out"
}
compile "$src" tests/test_scripture_render.c "$work/render"
"$work/render" > "$work/render.pcm"
printf '%s  %s\n' 7998d5969da1731e2559da2dbd67c0dd2ed383d543b9f19bc7420dee44e9ee21 "$work/render.pcm" | sha256sum -c -
compile "$src" tests/test_scripture_voice.c "$work/voice"
"$work/voice" "$work/demo.pcm"
cc -std=c11 -O1 -fsanitize=undefined -fno-sanitize-recover=all -I"$src" tests/test_scripture_kernel_ubsan.c -o "$work/ubsan"
"$work/ubsan"
sh tests/test_v1851_length_audio.sh
cc -std=c11 -O2 -I"$src" tests/test_v205_cxs_note_start.c -o "$work/cxs"
"$work/cxs"

compile "$src" tests/test_scripture_phonemes.c "$work/phonemes"
"$work/phonemes"
cc -std=c11 -O1 -fsanitize=undefined -fno-sanitize-recover=all -DKERNEL_ONLY -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_phonemes.c -o "$work/phones-ubsan"
"$work/phones-ubsan"
compile "$src" tests/test_scripture_text.c "$work/text"
"$work/text"
cc -std=c11 -O1 -fsanitize=undefined,address -fno-sanitize-recover=all -DKERNEL_ONLY -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_text.c -o "$work/text-ubsan"
"$work/text-ubsan"
compile "$src" tests/test_scripture_human.c "$work/human"
"$work/human"
cc -std=c11 -O1 -fsanitize=undefined,address -fno-sanitize-recover=all -DKERNEL_ONLY -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_human.c -o "$work/human-sanitized"
"$work/human-sanitized"
compile "$src" tests/test_scripture_personality.c "$work/personality"
"$work/personality"
cc -std=c11 -O1 -fsanitize=undefined,address -fno-sanitize-recover=all -DKERNEL_ONLY -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_personality.c -o "$work/personality-sanitized"
"$work/personality-sanitized"
cc -std=c11 -O2 -I"$src" tests/test_scripture_speech.c -o "$work/speech"
"$work/speech"
cc -std=c11 -O1 -fsanitize=undefined,address -fno-sanitize-recover=all -I"$src" tests/test_scripture_speech.c -o "$work/speech-sanitized"
"$work/speech-sanitized"
compile "$src" tests/test_scripture_vocal_cxs.c "$work/vocal-cxs"
"$work/vocal-cxs"
cc -std=c11 -O1 -fsanitize=undefined,address -fno-sanitize-recover=all -DKERNEL_ONLY -I"$src" tests/test_scripture_vocal_cxs.c -o "$work/vocal-cxs-san"
"$work/vocal-cxs-san"
