#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
mkdir "$work/old"
unzip -q reference/scripture-v049-baseline.zip -d "$work/old"
cc -O2 -std=c11 -DLEGACY -I"$work/old" -I"$src" tests/test_scripture_v050_dynamics.c -o "$work/oldtest"
cc -O2 -std=c11 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v050_dynamics.c -o "$work/newtest"
"$work/oldtest" > "$work/old.csv"; "$work/newtest" > "$work/new.csv"
python3 - "$work/old.csv" "$work/new.csv" <<'PY'
import csv,sys
old,new=[list(csv.reader(open(p))) for p in sys.argv[1:]]
assert len(old)==len(new)==384
changed=0
for a,b in zip(old,new):
 assert a[:6]==b[:6]
 eligible=int(a[0])<6 and a[1]=='6' and int(a[2])>0
 if not eligible:assert a==b
 if a!=b:changed+=1
assert changed==96
print(f'PASS {changed} changed connected speech scenarios, {len(old)-changed} unchanged metrics')
PY
cp "$src/audio_core.c" "$src/audio_core.h" "$work/old/"
files=""; for f in native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$work/old" -I"$src" tests/render_scripture_v048_ab.c "$work/old/audio_core.c" $files -lm -o "$work/old-render"
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v048_ab.c "$src/audio_core.c" $files -lm -o "$work/new-render"
for route in zero zerox grouped dry held heldx; do
 "$work/old-render" "$route" > "$work/old.pcm"; "$work/new-render" "$route" > "$work/new.pcm"
 cmp "$work/old.pcm" "$work/new.pcm"; printf 'PASS %s PCM parity\n' "$route"
done
python3 tests/test_scripture_v049_save.py
node tests/test_scripture_installer_v050.js
python3 - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.50-TEST.fwsc "$work/head.bin"
printf '%s  %s\n' a29b06ca79c479d895dbdf9d07f6ef2a9033ce5e9d3c010193d25c25e7f06359 README.md | sha256sum -c -
