#!/usr/bin/env python3
"""Conservative adult-vowel targets and bounded parallel spectral fit.
Reference: Hillenbrand et al. (1995), JASA 97:3099-3111, Table V, doi:10.1121/1.411872.
Input: unmodified V0.32 scripture_voice.h; output replaces only connected targets.
"""
import cmath, math, re, sys
from pathlib import Path
# American English adult means, Hz. UW/UH follow the rounded-vowel labels.
ref={0:((623,1200,2550),(753,1426,2933)),1:((580,1799,2605),(731,2058,2979)),2:((342,2322,3000),(437,2761,3372)),3:((497,910,2459),(555,1035,2828)),4:((378,997,2343),(459,1105,2735)),5:((588,1952,2601),(669,2349,2972)),6:((768,1333,2522),(936,1551,2815)),7:((652,997,2538),(781,1136,2824)),10:((474,1379,1710),(523,1588,1929)),11:((476,2089,2691),(536,2530,3047)),12:((427,2034,2684),(483,2365,3053)),14:((469,1122,2434),(519,1225,2827))}
pat=r'\{(-?\d+),(-?\d+),(-?\d+)\}'
def freq(a,r):return math.acos(a/(2*math.sqrt(r*16384)))*44100/(2*math.pi)
def rms(a):return math.sqrt(sum(x*x for x in a)/len(a))
def db(x):return 20*math.log10(max(abs(x),1e-12))
def fit(bands):
 fs=[freq(a,r) for a,r,b in bands];rows=[];desired=[]
 for f in fs:
  z=cmath.exp(-2j*math.pi*f/44100);ds=[1-a/16384*z+r/16384*z*z for a,r,b in bands]
  rows.append([(b/16384)*(1-z*z)/d*w for (a,r,b),d,w in zip(bands,ds,(1,129/128,81/256))]);desired.append(db(1/(ds[0]*ds[1]*ds[2])))
 desired=[x-desired[0] for x in desired]
 def err(f2,f3):
  got=[db(a+b*f2+c*f3) for a,b,c in rows];return rms([(x-got[0])-y for x,y in zip(got[1:3],desired[1:3])])
 old=err(1,1);best=(old,1.,1.)
 for f2 in [x/16 for x in range(12,21)]:
  for f3 in [x/16 for x in range(12,21)]:
   e=err(f2,f3)
   if e<best[0]:best=(e,f2,f3)
 e,f2,f3=best;out=[(a,r,round(b*g)) for (a,r,b),g in zip(bands,(1,f2,f3))];actual=err(out[1][2]/bands[1][2],out[2][2]/bands[2][2])
 if actual>old:return bands,old,old
 return out,old,actual
p=Path(sys.argv[1]);s=p.read_text();assert "SCRIPTURE V0.32:" in s, "Requires original V0.32 header";start=s.index('static const ScripturePackedBand scripture_connected_targets');end=s.index('/* Exact reconstruction',start)
old=[tuple(map(int,m)) for m in re.findall(pat,s[s.index('static const ScriptureStoredBand scripture_targets'):start])];prev=[tuple(map(int,m)) for m in re.findall(pat,s[start:end])];assert len(old)==480 and len(prev)==180
out=['static const ScripturePackedBand scripture_connected_targets[4][15][3]={'];before=[];after=[];fit_before=[];fit_after=[]
for row in range(4):
 out.append(' {')
 for i in range(15):
  legacy=old[(row*40+i)*3:(row*40+i+1)*3];last=prev[(row*15+i)*3:(row*15+i+1)*3];bands=[(a,r+dr,b+db_) for (a,dr,db_),(_,r,b) in zip(last,legacy)]
  if i in ref:
   human=ref[i][row>=2];scale=(.96,1.04,.97,1.03)[row];target=[f*scale for f in human];revised=[]
   for (a,r,b),f in zip(bands,target):
    prevf=freq(a,r);newf=(prevf+f)/2;aa=round(2*math.sqrt(r*16384)*math.cos(2*math.pi*newf/44100));revised.append((aa,r,b));before.append(abs(prevf-f));after.append(abs(freq(aa,r)-f))
   bands=revised
  bands,e0,e1=fit(bands);fit_before.append(e0);fit_after.append(e1)
  packed=[(a,r-lr,b-lb) for (a,r,b),(_,lr,lb) in zip(bands,legacy)];assert all(-32768<=a<32768 and -128<=r<=127 and -128<=b<=127 for a,r,b in packed)
  out.append('  {'+','.join('{%d,%d,%d}'%t for t in packed)+'}, /* '+str(i)+' */')
 out.append(' },')
out.append('};\n');result=s[:start]+'\n'.join(out)+s[end:];Path(sys.argv[2]).write_text(result) if len(sys.argv)>2 else p.write_text(result);print(f'{len(before)} pole frequencies; mean absolute deviation {sum(before)/len(before):.2f} -> {sum(after)/len(after):.2f} Hz (scaled reference). Parallel fit relative peak RMS error {sum(fit_before)/len(fit_before):.3f} -> {sum(fit_after)/len(fit_after):.3f} dB (model only).')
