#!/usr/bin/env python3
"""Regenerate the original fixed-point glottal derivative table (no external assets)."""
from pathlib import Path
import math
profiles=[(.48,.19,15000),(.43,.15,17000),(.54,.18,15500),(.49,.16,18000),(.40,.12,18500),(.59,.22,13500),(.48,.19,15000),(.40,.15,18000)]
rows=[]
base=[]
for op,cl,amp in profiles:
 vals=[]
 for i in range(129):
  t=(i%128)/128
  x=(math.sin(math.pi*t/op)*cl/op if t<op else -math.sin(math.pi*(t-op)/cl) if t<op+cl else 0)*amp
  vals.append(round(x))
 base.append(vals[:128])
 if len(base)!=7: rows.append(' {'+','.join(map(str,vals))+'}')
root=Path(__file__).resolve().parents[1]
(root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_glottal.h').write_text('/* SPDX-License-Identifier: GPL-3.0-only\n * Offline raised-cosine glottal-flow derivative; phase-indexed Q15. */\n#ifndef SCRIPTURE_GLOTTAL_H\n#define SCRIPTURE_GLOTTAL_H\n#include <stdint.h>\nstatic const int16_t scripture_glottal_unique[7][129]={\n'+',\n'.join(rows)+'\n};\nstatic inline unsigned scripture_glottal_row(unsigned profile){return profile==6u?0u:profile==7u?6u:profile;}\n#endif\n')

# Harmonic-limited, phase-aligned copies. Preserve the existing fundamental.
banks=[]
for limit in (16,8,4,1):
 profiles_out=[]
 for pi,vals in enumerate(base):
  if pi==6:continue
  co=[(2/128*sum(v*math.cos(2*math.pi*k*i/128) for i,v in enumerate(vals)),2/128*sum(v*math.sin(2*math.pi*k*i/128) for i,v in enumerate(vals))) for k in range(1,limit+1)]
  out=[round(sum(a*math.cos(2*math.pi*k*i/128)+b*math.sin(2*math.pi*k*i/128) for k,(a,b) in enumerate(co,1))) for i in range(128)]
  out.append(out[0]);assert max(map(abs,out))<32768
  profiles_out.append(' {'+','.join(map(str,out))+'}')
 banks.append('{\n'+',\n'.join(profiles_out)+'\n}')
(root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_glottal_bands.h').write_text('/* SPDX-License-Identifier: GPL-3.0-only */\n#ifndef SCRIPTURE_GLOTTAL_BANDS_H\n#define SCRIPTURE_GLOTTAL_BANDS_H\n#include <stdint.h>\nstatic const int16_t scripture_glottal_banks[4][7][129]={\n'+',\n'.join(banks)+'\n};\n#endif\n')
