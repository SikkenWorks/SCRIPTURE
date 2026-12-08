#!/bin/sh
# V0.51 exact baseline checks; no device access.
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
mkdir "$work/old"
unzip -q reference/scripture-v050-baseline.zip -d "$work/old"
cc -O2 -std=c11 -DLEGACY -I"$work/old" -I"$src" tests/test_scripture_v051_parity.c -o "$work/oldtest"
cc -O2 -std=c11 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v051_parity.c -o "$work/newtest"
"$work/oldtest" > "$work/old.pcm"; "$work/newtest" > "$work/new.pcm"
cmp "$work/old.pcm" "$work/new.pcm"; sha256sum "$work/new.pcm"
files=""; for f in native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -O2 -std=c11 -DRUPTURE_BUILD=1 -I"$work/old" -I"$src" tests/render_scripture_v051_parity.c "$work/old/audio_core.c" $files -lm -o "$work/fullold"
cc -O2 -std=c11 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v051_parity.c "$src/audio_core.c" $files -lm -o "$work/fullnew"
for route in normal xnormal grouped dry dryshape held heldx multishape xshape; do
 "$work/fullold" "$route" > "$work/old.pcm"; "$work/fullnew" "$route" > "$work/new.pcm"; cmp "$work/old.pcm" "$work/new.pcm"; echo "PASS $route $(wc -c < "$work/new.pcm") PCM bytes"
done
python3 tests/test_scripture_v049_save.py
cc -std=c11 -O2 -DRUPTURE_BUILD -DSCRIPTURE_MEMORY=1 -DETCH_P05_MULTI=1 -DETCH_STORE_OWNED_ENABLED=1 -I"$src" tests/test_scripture_v043_storage.c "$src/wave_store.c" "$src/native_project_codec.c" "$src/native_pattern_bank.c" "$src/native_performance.c" "$src/native_fx.c" "$src/rupture_eq2.c" -lm -o "$work/storage"
"$work/storage"
node tests/test_scripture_installer_v051.js
python3 - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.51-TEST.fwsc "$work/head.bin"
printf '%s  %s\n' a29b06ca79c479d895dbdf9d07f6ef2a9033ce5e9d3c010193d25c25e7f06359 README.md | sha256sum -c -
