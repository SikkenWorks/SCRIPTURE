#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src=vendor/etch-v1.88-source/firmware/fm1-native
work=$(mktemp -d); trap 'rm -rf "$work"' EXIT
cc -std=c11 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -DRUPTURE_BUILD=1 -I"$src" tests/test_scripture_v022.c -o "$work/v022"
"$work/v022"
sh tools/run_scripture_v021_tests.sh
