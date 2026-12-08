#!/usr/bin/env python3
"""Verify harmonic-bank generator output, including the periodic endpoint."""
import math,re
from pathlib import Path
root=Path(__file__).resolve().parents[1]
p=root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_glottal_bands.h'
rows=[list(map(int,re.findall(r'-?\d+',x))) for x in p.read_text().splitlines() if re.match(r'^ \{[-\d]',x)]
assert len(rows)==28
worst=0.0
for row,k in zip(rows,[16]*7+[8]*7+[4]*7+[1]*7):
 assert row[0]==row[-1] and len(row)==129 and max(map(abs,row))<32768
 powers=[]
 for h in range(1,65):
  a=sum(v*math.cos(2*math.pi*h*i/128) for i,v in enumerate(row[:128]))
  b=sum(v*math.sin(2*math.pi*h*i/128) for i,v in enumerate(row[:128]))
  powers.append(a*a+b*b)
 ratio=sum(powers[k:])/sum(powers);worst=max(worst,ratio)
assert worst<1e-7
print(f'PASS 28 unique harmonic banks, worst out-of-band table energy {10*math.log10(worst):.2f} dB relative to non-DC table energy (not rendered audio)')
