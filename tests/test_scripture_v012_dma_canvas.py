#!/usr/bin/env python3
"""Run the actual target LCD commit function against the reduced scratch buffer.
The host LCD adapter validates every DMA read, captures the framebuffer, and
compares the result with independently rendered pixel values. No physical DMA."""
from pathlib import Path
import tempfile, subprocess, re
root=Path(__file__).resolve().parents[1]
src=root/'vendor/etch-v1.88-source/firmware/fm1-native'
text=(src/'bringup.c').read_text()
height=int(re.search(r'#ifdef RUPTURE_BUILD\s*#define ETCH_SCOPE_MAX_HEIGHT (\d+)u',text).group(1))
body=text[text.index('static uint32_t ru_band_crc[15];'):text.index('/* Play both intros from the foreground startup loop.')]
with tempfile.TemporaryDirectory() as td:
 p=Path(td)/'test.c'; exe=Path(td)/'test'
 p.write_text('''#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "native_display_bands.h"
static struct { uint32_t before[16]; uint16_t canvas[240*HEIGHT]; uint32_t after[16]; } scratch;
#define etch_scope_canvas scratch.canvas
#define RU_BITS_EXTERNAL 1
#include "rupture_ui.c"
#include "rupture_eq2.c"
static struct etch_display_band_cache etch_panel_cache;
static uint8_t ru_crt_active;
static uint16_t display[240*240];
static unsigned transfers;
static void lcd_blit(unsigned x,unsigned y,unsigned w,unsigned h,const uint16_t *px){
 assert(x==0 && w==240 && h<=48 && y+h<=240);
 assert(px>=scratch.canvas && px+w*h<=scratch.canvas+240*HEIGHT);
 memcpy(display+y*240,px,w*h*sizeof(uint16_t));transfers++;
}
static void lcd_sync(void){}
static void guards(void){for(unsigned j=0;j<16;j++)assert(scratch.before[j]==0xdeadbeef && scratch.after[j]==0xdeadbeef);}
'''.replace('HEIGHT',str(height))+body+'''
int main(void){
 for(unsigned i=0;i<16;i++)scratch.before[i]=scratch.after[i]=0xdeadbeef;
 RuState v={0};v.page=RU_PAGE_LOADING;
 for(unsigned f=0;f<RU_INTRO_FRAMES;f++){
  v.boot_step=f+1;ru_render(&v);ru_commit();guards();
  if(f<RU_INTRO_LOGO_COUNT){uint8_t idx[240*48];for(unsigned b=0;b<5;b++){ru_intro_unpack(ru_intro_logo_offsets[f*5+b],idx,sizeof idx);for(unsigned j=0;j<sizeof idx;j++)assert(display[b*240*48+j]==ru_intro_palettes[f*256+idx[j]]);}}
  else for(unsigned y=0;y<240;y++)for(unsigned x=0;x<240;x++){uint16_t w=ru_crt_pixel(ru_bits,x,y,0);assert(display[y*240+x]==(uint16_t)((w>>8)|(w<<8)));}
 }
 for(unsigned crt=0;crt<2;crt++)for(unsigned p=0;p<RU_PAGE_COUNT;p++){
  if(p==RU_PAGE_LOADING)continue;v=(RuState){0};v.page=p;v.seq_length=16;v.show_battery=1;v.battery=100;v.script_rate=200;v.script_stress=2;v.script_roughness=100;v.sub_blend=100;v.main_wave=1;ru_crt_active=crt;ru_render(&v);ru_commit();guards();
  for(unsigned y=0;y<240;y++)for(unsigned x=0;x<240;x++){uint16_t w=ru_crt_pixel(ru_bits,x,y,crt);assert(display[y*240+x]==(uint16_t)((w>>8)|(w<<8)));}
  unsigned n=transfers;ru_commit();assert(n==transfers);guards();
 }
 printf("PASS 143 intro frames + 108 page/CRT states, native commit, DMA bounds and unchanged-frame bypass (%u transfers)\\n",transfers);
 return 0;
}
''')
 subprocess.run(['cc','-std=c11','-O1','-fsanitize=address,undefined','-fno-sanitize-recover=all','-no-pie','-I',str(src),str(p),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
