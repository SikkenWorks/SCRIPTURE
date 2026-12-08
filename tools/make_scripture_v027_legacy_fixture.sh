#!/bin/sh
set -eu
# Run from SCRIPTURE root; pass the extracted original RUPTURE V2.1.5 root.
base=$(cd "$1" && pwd); s="$base/vendor/etch-v1.88-source/firmware/fm1-native"
w=$(mktemp -d); trap 'rm -rf "$w"' EXIT
cat > "$w/make.c" <<EOC
#define main prior_test
#include "$base/tests/test_v127_global_settings.c"
#undef main
int main(void){memset(flashbuf,255,sizeof flashbuf);save_project(0);save_project(1);check_project(0);check_project(1);assert(fwrite(flashbuf+ETCH_STORE_OWNED_BASE,2*ETCH_STORE_OWNED_BANK_BYTES,1,stdout)==1);return 0;}
EOC
cc -std=c11 -O2 -DRUPTURE_BUILD=1 -DETCH_P05_MULTI=1 -DETCH_STORE_OWNED_ENABLED=1 -I"$s" "$w/make.c" "$s/wave_store.c" "$s/native_project_codec.c" "$s/native_pattern_bank.c" "$s/native_performance.c" "$s/native_fx.c" "$s/rupture_eq2.c" -lm -o "$w/make"
"$w/make" > tests/rupture-v215-owned-banks.bin
