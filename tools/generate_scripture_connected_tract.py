#!/usr/bin/env python3
"""Generate engineering reference vowel Q14 coefficients at 44.1 kHz."""
import math, re
from pathlib import Path
source=Path(__file__).resolve().parents[1]/"vendor/etch-v1.88-source/firmware/fm1-native/scripture_voice.h"
s=source.read_text();legacy=re.findall(r"\{(\d+),(\d+),(\d+)\}",s[s.index("static const ScriptureStoredBand scripture_targets"):s.index("static const ScripturePackedBand scripture_connected_targets")]);assert len(legacy)==480
vowels=[(570,1350,2450),(530,1750,2500),(280,2250,3000),(500,900,2450),(300,870,2250),(710,1800,2550),(730,1090,2450),(550,850,2450),(690,1220,2500),(710,1250,2500),(450,1350,1700),(480,1900,2600),(400,1950,2700),(500,900,2500),(440,1100,2350)]
print('static const ScripturePackedBand scripture_connected_targets[4][15][3]={')
for row,scale in enumerate((1.0,1.08,1.20,1.27)):
 print(' {')
 for i,fs in enumerate(vowels):
  bands=[]
  for j,(f,bw) in enumerate(zip(fs,(110,145,205))):
   rad=math.exp(-math.pi*bw/44100)
   a=round(2*rad*math.cos(2*math.pi*f*scale/44100)*16384);r=round(rad*rad*16384);b=round((1-rad*rad)*16384/2)
   old=tuple(map(int,legacy[(row*40+i)*3+j]));target=tuple(round((x+y)/2) for x,y in zip(old,(a,r,b)));bands.append('{%d,%d,%d}'%(target[0],target[1]-old[1],target[2]-old[2]))
  print('  {'+','.join(bands)+'}, /* '+str(i)+' */')
 print(' },')
print('};')
