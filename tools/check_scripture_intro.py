#!/usr/bin/env python3
"""Compile the native renderer and compare each boot frame to its source PNG."""
from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile
from PIL import Image
import subprocess
root=Path(__file__).resolve().parents[1]
with TemporaryDirectory() as t:
 exe=Path(t)/'intro'
 subprocess.run(['cc','-O2','-std=c11',str(root/'tools/export_scripture_v08_intro.c'),'-o',str(exe)],check=True)
 raw=subprocess.check_output([str(exe)])
 assert len(raw)==143*172800
 with ZipFile(root/'assets/scripture-boot-intro-v055.zip') as z, ZipFile(root/'assets/rupture-boot-intro-v262.zip') as orig:
  for j in range(143):
   name=f'Intro1/frame-{j+1:02}.png' if j<8 else f'Intro2/frame_{j-8:03}.png'
   with Image.open(z.open(name)) as im: expected=im.convert('RGB').tobytes()
   if j<8: expected=bytes(c&(252 if i%3==1 else 248) for i,c in enumerate(expected))
   assert raw[j*172800:(j+1)*172800]==expected,name
   if j<32: assert z.read(name)==orig.read(name),name
   if j==142: assert expected==Image.open(orig.open(name)).convert("RGB").tobytes()
 print('PASS 143 rendered frames; original logo and initial BIOS frames preserved')
