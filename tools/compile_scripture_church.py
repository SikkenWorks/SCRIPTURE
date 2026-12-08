#!/usr/bin/env python3
"""Lossless, random-access 1-bit screensaver. One base frame + masks/replacements."""
from pathlib import Path
from zipfile import ZipFile
from PIL import Image
import sys
root=Path(__file__).resolve().parents[1]
source=Path(sys.argv[1]) if len(sys.argv)>1 else root/'assets/scripture-church-source.zip'
with ZipFile(source) as z:
    names=[f'frame_{i:03}.png' for i in range(9)]
    assert sorted(z.namelist())==names
    frames=[]
    for name in names:
        with Image.open(z.open(name)) as im:
            assert im.mode=='1' and im.size==(240,240)
            frames.append(im.tobytes())
base=frames[0]; assert len(base)==7200
masks=[]; offsets=[0]; patches=bytearray()
for frame in frames[1:]:
    mask=bytearray(900)
    for i,(a,b) in enumerate(zip(base,frame)):
        if a!=b:
            mask[i//8]|=1<<(i%8); patches.append(b)
    masks.append(mask); offsets.append(len(patches))
    decoded=bytearray(base); j=offsets[-2]
    for i in range(7200):
        if mask[i//8] & (1<<(i%8)):
            decoded[i]=patches[j]; j+=1
    assert decoded==frame and j==offsets[-1]
assert offsets[-1]<65536

def arr(name,values,kind='uint8_t'):
    return f'static const {kind} {name}[]={{\n'+'\n'.join(' '+','.join(str(v) for v in values[i:i+24])+',' for i in range(0,len(values),24))+'\n};\n'
out=root/'vendor/etch-v1.88-source/firmware/fm1-native/scripture_church_frames.h'
out.write_text('/* Generated from exact user PNGs by tools/compile_scripture_church.py. */\n#ifndef SCR_CHURCH_FRAMES_H\n#define SCR_CHURCH_FRAMES_H\n#include <stdint.h>\n'+arr('scr_church_base',base)+arr('scr_church_masks',b''.join(masks))+arr('scr_church_offsets',offsets,'uint16_t')+arr('scr_church_patches',patches)+'''/* Independent random access; uses existing 7200-byte framebuffer only. */
static void scr_church_render(uint8_t frame,uint8_t *dst){
 if(frame>=9u)frame=0u;
 for(uint32_t i=0;i<7200u;i++)dst[i]=scr_church_base[i];
 if(!frame)return;
 const uint8_t *mask=scr_church_masks+(uint32_t)(frame-1u)*900u;
 const uint8_t *patch=scr_church_patches+scr_church_offsets[frame-1u];
 for(uint32_t i=0;i<900u;i++){
  uint8_t bits=mask[i];
  if(!bits)continue;
  for(uint32_t b=0;b<8u;bits>>=1,b++){
   if(bits&1u)dst[i*8u+b]=*patch++;
   if(bits==1u)break;
  }
 }
}
#endif
''')
print('Packed asset bytes:',len(base)+len(masks)*900+len(patches)+len(offsets)*2)
