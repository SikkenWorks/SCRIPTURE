#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v034.c -lm -o "$work/source"
"$work/source"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v031.c -o "$work/voice31"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v032.c -o "$work/voice32"
"$work/voice32"
"$work/voice31"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v028.c -o "$work/connected"
"$work/connected"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v029.c -o "$work/rhythm"
"$work/rhythm"
cc -std=c11 -O2 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -I"$src" tests/test_scripture_v030.c -o "$work/tract"
"$work/tract"
files=""; for f in audio_core native_fx native_cxs_q15 rupture_eq2 wave_editor native_performance native_wave_fx; do files="$files $src/$f.c"; done
cc -std=c11 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v026.c $files -lm -o "$work/mix"
"$work/mix"
for name in render v017 v021_live text; do
 cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" "tests/test_scripture_${name}.c" $files -lm -o "$work/$name"
 if [ "$name" = render ]; then "$work/$name" > "$work/cxs.pcm"; printf '%s  %s\n' 7998d5969da1731e2559da2dbd67c0dd2ed383d543b9f19bc7420dee44e9ee21 "$work/cxs.pcm" | sha256sum -c -; else "$work/$name"; fi
done
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -I"$src" tests/render_scripture_v028_ab.c $files -lm -o "$work/group"
"$work/group" grouped > "$work/group.pcm"
printf '%s  %s\n' 8ca0764a284f799c9ed870868c15fc76a44f2c42c699d375da7c81e62668922e "$work/group.pcm" | sha256sum -c -
python tools/build_scripture_installer.py
node tests/test_scripture_installer_v034.js
node tests/test_v258_ota_progress_runtime.js
python - "$work/head.bin" <<'PY'
import sys,pathlib
sys.path.insert(0,'vendor/etch-v1.88-source/tools');import fm1_fwsc as f
ref=pathlib.Path('reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc');d=f.parse_ufw(ref.read_bytes());pathlib.Path(sys.argv[1]).write_bytes(next(e['data'] for e in d['entries'] if e['name']=='flash.bin')[:0x4000])
PY
cc -std=c11 -O2 -I"$src" vendor/etch-v1.88-source/tests/test_scripture_ota_v024.c "$src/native_digest.c" -o "$work/ota"
"$work/ota" RUPTURE-SCRIPTURE-V0.34-TEST.fwsc "$work/head.bin"
python tools/check_scripture_intro.py

sh tools/run_scripture_memory_tests.sh
