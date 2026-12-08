#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
for name in v038 v037 v031 v032; do
 cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" "tests/test_scripture_${name}.c" -o "$work/$name"
 "$work/$name"
done
python tools/generate_scripture_v036_balance.py
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v036.c -o "$work/articulation"
"$work/articulation"
files=""; for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
for flags in '-O2' '-O1 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie'; do
 cc -std=c11 $flags -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v035.c $files -lm -o "$work/word"
 "$work/word"
done
for name in v017 v021_live text v026; do
 cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" "tests/test_scripture_${name}.c" $files -lm -o "$work/$name"
 "$work/$name"
done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v036_ab.c $files -lm -o "$work/ab"
"$work/ab" grouped > "$work/group.pcm"
printf '%s  %s\n' 58f1fb08ffe4afdb2701824ac252a74657d5d26993be57ff517e948b4ac8cbfe "$work/group.pcm" | sha256sum -c -
"$work/ab" dry > "$work/dry.pcm"
printf '%s  %s\n' e28c1b5d425d9a8a3cf6da70d34c1b07593b7244b9e15f6ec53f1360bd487a08 "$work/dry.pcm" | sha256sum -c -
sh tools/run_scripture_memory_tests.sh
python tools/build_scripture_installer.py
node tests/test_scripture_installer_v038.js
node tests/test_v258_ota_progress_runtime.js
python - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.38-TEST.fwsc "$work/head.bin"
python tools/check_scripture_intro.py
