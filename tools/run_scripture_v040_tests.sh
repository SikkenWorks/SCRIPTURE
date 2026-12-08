#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
for flags in '-O2' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie'; do
 cc -std=c11 $flags -I"$src" tests/test_scripture_v040.c -o "$work/syllable"
 "$work/syllable"
done
cc -std=c11 -O2 -DRUPTURE_BUILD -DSCRIPTURE_MEMORY=1 -DETCH_P05_MULTI=1 -DETCH_STORE_OWNED_ENABLED=1 -I"$src" tests/test_scripture_v040_storage.c "$src/wave_store.c" "$src/native_project_codec.c" "$src/native_pattern_bank.c" "$src/native_performance.c" "$src/native_fx.c" "$src/rupture_eq2.c" -lm -o "$work/storage"
"$work/storage"
sh tools/run_scripture_memory_tests.sh
files=""; for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
for name in v017 v021_live v035; do
 cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" "tests/test_scripture_${name}.c" $files -lm -o "$work/$name"
 "$work/$name"
done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v036_ab.c $files -lm -o "$work/ab"
"$work/ab" dry > "$work/dry.pcm"
printf '%s  %s\n' e28c1b5d425d9a8a3cf6da70d34c1b07593b7244b9e15f6ec53f1360bd487a08 "$work/dry.pcm" | sha256sum -c -
python tools/build_scripture_installer.py
node tests/test_scripture_installer_v040.js
node tests/test_v258_ota_progress_runtime.js
python - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.40-TEST.fwsc "$work/head.bin"
python tools/check_scripture_intro.py
