#!/usr/bin/env python3
"""Reproducible reference-derived coefficients; legacy DSP path unchanged."""
from pathlib import Path
import subprocess,sys,tempfile,re
root=Path(__file__).resolve().parents[1]
base=root/'reference/v033-baseline/scripture_voice_v032.h'
actual=root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_voice.h'
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'generated.h'
 result=subprocess.check_output([sys.executable,str(root/'tools/refine_scripture_v033.py'),str(base),str(p)],text=True)
 assert p.read_text().replace('SCRIPTURE V0.32:','SCRIPTURE V0.33:')==actual.read_text()
 print(result.strip())
start='static const ScripturePackedBand scripture_connected_targets';end='/* Exact reconstruction'
a=actual.read_text();b=base.read_text().replace('SCRIPTURE V0.32:','SCRIPTURE V0.33:')
assert a[:a.index(start)]==b[:b.index(start)] and a[a.index(end):]==b[b.index(end):]
assert len(re.findall(r'\{(-?\d+),(-?\d+),(-?\d+)\}',a[a.index(start):a.index(end)]))==180
print('PASS reproducible 180 packed bands; runtime source and legacy coefficients unchanged')
