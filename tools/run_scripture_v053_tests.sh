#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cc -O1 -g -std=c11 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v053_saver.c -lm -o "$work/saver"
"$work/saver" "$work/saver.bin"
python3 tests/check_scripture_v053_pixels.py "$work/saver.bin"
files=""; for f in audio_core native_fx native_cxs_q15 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -O2 -std=c11 -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v052_mouth.c $files -lm -o "$work/mouth"
"$work/mouth" "$work/frames.bin"
python3 tests/check_scripture_v052_pixels.py "$work/frames.bin"
cc -O1 -g -std=c11 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v052_mouth_ui.c -lm -o "$work/ui"
"$work/ui"
cc -O2 -std=c11 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v052_parity.c $files "$src/rupture_eq2.c" -lm -o "$work/old"
cc -O2 -std=c11 -DRUPTURE_BUILD=1 -DSCR_UI_POLL -I"$src" tests/render_scripture_v052_parity.c $files "$src/rupture_eq2.c" -lm -o "$work/new"
for route in normal xnormal grouped dry dryshape held heldx multishape xshape; do
 "$work/old" "$route" > "$work/old.pcm"; "$work/new" "$route" > "$work/new.pcm"; cmp "$work/old.pcm" "$work/new.pcm"; echo "PASS $route $(wc -c < "$work/new.pcm") PCM bytes"
done
python3 tests/test_scripture_v049_save.py
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -DSCRIPTURE_MEMORY=1 -DETCH_P05_MULTI=1 -DETCH_STORE_OWNED_ENABLED=1 -I"$src" tests/test_scripture_v043_storage.c "$src/wave_store.c" "$src/native_project_codec.c" "$src/native_pattern_bank.c" "$src/native_performance.c" "$src/native_fx.c" "$src/rupture_eq2.c" -lm -o "$work/storage"
"$work/storage"
node tests/test_scripture_installer_v053.js
python3 - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.53.fwsc "$work/head.bin"
printf '%s  %s\n' a29b06ca79c479d895dbdf9d07f6ef2a9033ce5e9d3c010193d25c25e7f06359 README.md | sha256sum -c -
