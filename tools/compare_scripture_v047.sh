#!/bin/sh
# V0.46 fixture + identical V0.47 test inputs. No device interaction.
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
mkdir "$work/old"
unzip -q reference/scripture-v046-baseline.zip -d "$work/old"
cp "$src/audio_core.c" "$src/audio_core.h" "$work/old/"
cc -std=c11 -O2 -I"$work/old" -I"$src" tests/test_scripture_v047.c -o "$work/old-test"
cc -std=c11 -O2 -DREQUIRE_NEW -I"$src" tests/test_scripture_v047.c -o "$work/new-test"
printf 'V0.46 baseline (continuity eligibility, not new behavior):\n'; "$work/old-test"
printf 'V0.47 candidate:\n'; "$work/new-test"
files=""; for f in native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$work/old" -I"$src" tests/render_scripture_v046_ab.c "$work/old/audio_core.c" $files -lm -o "$work/old-render"
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v046_ab.c "$src/audio_core.c" $files -lm -o "$work/new-render"
for route in zero zerox grouped dry; do
 "$work/old-render" "$route" > "$work/old.pcm"; "$work/new-render" "$route" > "$work/new.pcm"
 cmp "$work/old.pcm" "$work/new.pcm"; printf 'PASS %s PCM parity\n' "$route"
done
