#!/usr/bin/env python3
"""Regenerate the measured Q7 singing table from the committed RMS fixture."""
import csv,statistics,math,re,sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]
source=root/'reference/v036-singing-rms.csv'
header=root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_sing_balance.h'
rows={(int(p),int(k),int(f)):float(rms) for p,k,f,rms in csv.reader(source.open())}
phones=[*range(15),24,25,26,27,29,35,36]
assert len(rows)==660
banks=[]
for p in range(6):
 bank=[]
 for k in range(5):
  med=statistics.median(rows[p,k,f] for f in range(15)); gains=[]
  for f in phones:
   ref=med*(0.84 if f in (25,26,27) else 0.94 if f>=15 else 1.0)
   ratio=(ref/max(rows[p,k,f],1.0))**0.75
   gains.append(round(128*min(1.35,max(0.78,ratio))))
  bank.append('  {'+','.join(map(str,gains))+'}')
 banks.append(' {\n'+',\n'.join(bank)+'\n }')
a=header.read_text();start=a.index('static const uint8_t scripture_sing_table');end=a.index('static inline uint8_t scripture_sing_index',start)
b=a[:start]+'static const uint8_t scripture_sing_table[6][5][22]={\n'+',\n'.join(banks)+'\n};\n'+a[end:]
if '--write' in sys.argv:header.write_text(b)
else:assert a==b,'calibration table mismatch'
print('PASS 660 reproducible bounded singing calibration values')
