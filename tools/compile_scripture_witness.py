#!/usr/bin/env python3
from pathlib import Path
from zipfile import ZipFile
from PIL import Image
import io
root=Path(__file__).resolve().parents[1]
with ZipFile(root/'assets/scripture-witness-source.zip') as z:
 names=sorted(z.namelist()); assert names==[f'witness_{i:02}.png' for i in range(1,10)]
 frames=[Image.open(io.BytesIO(z.read(n))).copy() for n in names]
 assert all(im.size==(224,30) and im.mode=='1' for im in frames)
 assert len({im.tobytes() for im in frames})==9
bounds=[im.getbbox() for im in frames]; x0=min(b[0] for b in bounds)//8*8; x1=(max(b[2] for b in bounds)+7)//8*8; w=(x1-x0)//8
lines=['/* Generated losslessly by compile_scripture_witness.py. */','#ifndef SCRIPTURE_WITNESS_FRAMES_H','#define SCRIPTURE_WITNESS_FRAMES_H','#include <stdint.h>','#define SCR_WITNESS_COUNT 9u','#define SCR_WITNESS_HEIGHT 30u',f'#define SCR_WITNESS_BYTES {w}u',f'#define SCR_WITNESS_XBYTE {1+x0//8}u','static const uint8_t scr_witness_frames[SCR_WITNESS_COUNT][SCR_WITNESS_HEIGHT][SCR_WITNESS_BYTES]={']
for im in frames:
 data=im.crop((x0,0,x1,30)).tobytes(); lines.append(' {')
 for y in range(30):lines.append('  {'+','.join(f'0x{x:02x}' for x in data[y*w:(y+1)*w])+ '},')
 lines.append(' },')
lines+=['};','#endif',''];(root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_witness_frames.h').write_text('\n'.join(lines))
print(f'9 exact frames, {9*w*30} stored bytes')
