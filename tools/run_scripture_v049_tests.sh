#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
mkdir "$work/old"
unzip -q reference/scripture-v048-baseline.zip -d "$work/old"
cc -O2 -std=c11 -I"$work/old" -I"$src" tests/test_scripture_v049_stops.c -o "$work/oldtest"
cc -O2 -std=c11 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v049_stops.c -o "$work/newtest"
"$work/oldtest" > "$work/old.csv"; "$work/newtest" > "$work/new.csv"
python tests/check_scripture_v049.py "$work/old.csv" "$work/new.csv"
python tests/test_scripture_v049_save.py
# Compare whole native render with exact previous voice header for disabled and grouped routes.
cp "$src/audio_core.c" "$src/audio_core.h" "$work/old/"
files=""; for f in native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$work/old" -I"$src" tests/render_scripture_v048_ab.c "$work/old/audio_core.c" $files -lm -o "$work/old-render"
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v048_ab.c "$src/audio_core.c" $files -lm -o "$work/new-render"
for route in zero zerox grouped dry held heldx; do
 "$work/old-render" "$route" > "$work/old.pcm"; "$work/new-render" "$route" > "$work/new.pcm"
 cmp "$work/old.pcm" "$work/new.pcm"; printf 'PASS %s PCM parity\n' "$route"
done
sh tools/run_scripture_memory_tests.sh
cc -std=c11 -O2 -DREQUIRE_NEW -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v047.c -o "$work/flow"
"$work/flow"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v046.c -o "$work/motion"
"$work/motion"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v045.c -o "$work/transition"
"$work/transition"
cc -std=c11 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v043.c -o "$work/sib"
"$work/sib"
cc -std=c11 -O2 -DRUPTURE_BUILD -DSCRIPTURE_MEMORY=1 -DETCH_P05_MULTI=1 -DETCH_STORE_OWNED_ENABLED=1 -I"$src" tests/test_scripture_v043_storage.c "$src/wave_store.c" "$src/native_project_codec.c" "$src/native_pattern_bank.c" "$src/native_performance.c" "$src/native_fx.c" "$src/rupture_eq2.c" -lm -o "$work/storage"
"$work/storage"
files=""; for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
for name in v017 v021_live v043_word; do
 cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" "tests/test_scripture_${name}.c" $files -lm -o "$work/$name"
 "$work/$name"
done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -DSIB_OVERRIDE -I"$src" tests/render_scripture_v043_ab.c $files -lm -o "$work/ab"
"$work/ab" dry > "$work/dry.pcm"
printf '%s  %s\n' e28c1b5d425d9a8a3cf6da70d34c1b07593b7244b9e15f6ec53f1360bd487a08 "$work/dry.pcm" | sha256sum -c -
python tests/test_scripture_v044_defaults.py
cc -std=c11 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v044_mouth.c -lm -o "$work/mouth"
"$work/mouth"
node tests/test_scripture_installer_v049.js
node tests/test_v258_ota_progress_runtime.js
python tools/check_scripture_intro.py
python - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.49-TEST.fwsc "$work/head.bin"
