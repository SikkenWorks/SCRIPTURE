#!/usr/bin/env python3
"""Compile user source PNG sequence into deduplicated native 1-bit mouth frames."""
import io,json,sys,zipfile,hashlib
from pathlib import Path
from PIL import Image,ImageChops
root=Path(__file__).resolve().parents[1]
source=Path(sys.argv[1]) if len(sys.argv)>1 else root/'assets/scripture-mouth-source.zip'
output=root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_mouth_frames.h'
frames=[]; lookup={}; timeline=[]
with zipfile.ZipFile(source) as z:
    meta=json.loads(z.read('animation.json'))
    assert meta['fps']==30 and meta['width']==1920 and meta['height']==300
    names=sorted(n for n in z.namelist() if n.startswith('frames/') and n.endswith('.png'))
    assert len(names)==meta['frameCount']==622
    for name in names:
        im=Image.open(io.BytesIO(z.read(name))).convert('RGB')
        # Fixed 8:1 crop/scale, no stretching. Retain all non-black mouth pixels.
        im=im.crop((704,30,1216,270)).resize((64,30),Image.Resampling.NEAREST)
        r,g,b=im.split(); bright=ImageChops.lighter(ImageChops.lighter(r,g),b)
        # Preserve violet ASCII glyphs on the monochrome screen; no dithering.
        packed=bright.point(lambda p:255 if p>32 else 0,'1').tobytes()
        assert len(packed)==240
        if packed not in lookup: lookup[packed]=len(frames);frames.append(packed)
        timeline.append(lookup[packed])
assert len(frames)<65536
lines=['/* Generated from the supplied ASCII mouth animation. NEAREST, 1-bit, deduplicated. */','#ifndef SCRIPTURE_MOUTH_FRAMES_H','#define SCRIPTURE_MOUTH_FRAMES_H','#include <stdint.h>',f'#define SCR_MOUTH_COUNT {len(timeline)}u',f'#define SCR_MOUTH_UNIQUE {len(frames)}u','#define SCR_MOUTH_WIDTH 64u','#define SCR_MOUTH_HEIGHT 30u','#define SCR_MOUTH_BYTES 8u',f'static const uint16_t scr_mouth_timeline[SCR_MOUTH_COUNT]={{']
for i in range(0,len(timeline),24):lines.append(' '+','.join(map(str,timeline[i:i+24]))+',')
lines+=['};','static const uint8_t scr_mouth_frames[SCR_MOUTH_UNIQUE][SCR_MOUTH_HEIGHT][SCR_MOUTH_BYTES]={']
for frame in frames:
    lines.append(' {')
    for i in range(0,240,8): lines.append('  {'+','.join(f'0x{x:02x}' for x in frame[i:i+8])+'},')
    lines.append(' },')
lines+=['};','#endif','']; output.write_text('\n'.join(lines))
print(f'{len(timeline)} timeline frames; {len(frames)} unique; {len(frames)*240+len(timeline)*2} bytes; source SHA256 {hashlib.sha256(source.read_bytes()).hexdigest()}')
if len(sys.argv)>2:
    preview=Path(sys.argv[2]); preview.mkdir(exist_ok=True,parents=True)
    ims=[]
    for i in [0,8,23,38,77,111,200,300,400,500,600,621]:
        panel=Image.new('1',(224,30)); panel.paste(Image.frombytes('1',(64,30),frames[timeline[i]]),(80,0)); ims.append(panel)
    sheet=Image.new('1',(224,30*len(ims)))
    for i,im in enumerate(ims):sheet.paste(im,(0,i*30))
    sheet.resize((448,60*len(ims)),Image.Resampling.NEAREST).save(preview/'mouth-preview.png')
