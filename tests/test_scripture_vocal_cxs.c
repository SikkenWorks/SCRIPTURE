/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_voice.h"
#include "scripture_text.h"
static void kernel(void){
 unsigned cases=0;
 for(unsigned p=0;p<8;p++)for(unsigned ph=0;ph<40;ph++)for(unsigned pitch=0;pitch<3;pitch++){
  ScriptureVoice a,b;scripture_reset(&a);scripture_reset(&b);
  ScripturePersonality q=scripture_personality_default;q.cxs_source=1;
  scripture_personality_set(&a,&q);scripture_personality_set(&b,&q);
  scripture_prepare(&a,ph,p,20,50);scripture_prepare(&b,ph,p,20,50);
  uint32_t inc=0x00400000u<<(pitch*2),phase=0;unsigned diff=0;
  for(unsigned i=0;i<4096;i++){
   phase+=inc;
   int32_t x=(int32_t)(phase>>16)-32768;
   int32_t y=scripture_tick_source(&a,inc,x),z=scripture_tick_source(&b,inc,0);
   assert(y>=-30000&&y<=30000);assert(z>=-30000&&z<=30000);
   if(i>=128&&y!=z)diff++;
   if(i==127)assert(a.cxs_source_mix==256);
   for(unsigned j=0;j<3;j++){assert(a.current[j].r<16384);assert(a.current[j].a<16384+a.current[j].r);}
  }
  if(p==SCRIPTURE_WHISPER||ph==SCRIPTURE_SIL)assert(!diff);
  if(p!=SCRIPTURE_WHISPER&&ph<15)assert(diff>100);
  q.cxs_source=0;scripture_personality_set(&a,&q);
  for(unsigned i=0;i<128;i++){scripture_tick_source(&a,inc,32767);assert(a.cxs_source_mix==254-2*i);}
  assert(a.cxs_dc_q8==0);cases++;
 }
 /* Default human path ignores external carrier exactly. */
 ScriptureVoice a,b;scripture_reset(&a);scripture_reset(&b);scripture_prepare(&a,0,1,20,50);scripture_prepare(&b,0,1,20,50);
 for(unsigned i=0;i<10000;i++)assert(scripture_tick(&a,0x01600000u)==scripture_tick_source(&b,0x01600000u,i&1?32767:-32767));
 printf("PASS %u vocal-source profile/phone/pitch combinations, whisper/silence isolation, source ramp, stable poles and exact human bypass\n",cases);
}
#ifndef KERNEL_ONLY
static struct etch_native_audio a;static struct etch_native_controls c;static int16_t pcm[256];
static void init(unsigned source,unsigned blend){etch_native_reset(&a);c=(struct etch_native_controls){0};etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.env_enabled=1;c.sustain_level=28000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=blend;c.sub_detune[0]=12;c.sub_drift[0]=60;c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=source;assert(scripture_compile("SPEAK SING DISTORT",&c.scripture_script)==0);c.scripture_script.mode=SCRIPTURE_PHRASE;}
static void block(FILE *f){etch_native_render_stereo(&a,&c,0,pcm,128);if(f)assert(fwrite(pcm,sizeof pcm,1,f)==1);}
static uint64_t sig(unsigned source,unsigned blend){init(source,blend);etch_native_midi(&a,0x90,48,115);uint64_t h=1469598103934665603ull;for(unsigned i=0;i<650;i++){block(0);for(unsigned j=0;j<256;j++)h=(h^(uint16_t)pcm[j])*1099511628211ull;}return h;}
static void native(const char *path){assert(sig(0,0)==sig(1,0));assert(sig(0,100)!=sig(1,100));assert(sig(1,50)!=sig(1,100));assert(sig(2,0)==sig(0,0));assert(sig(2,50)==sig(0,50));assert(sig(52,0)==sig(1,50));assert(sig(102,100)==sig(0,100));assert(sig(52,50)!=sig(2,50));assert(sig(52,50)!=sig(52,0));puts("PASS independent mixed-source native endpoint and interior signatures");init(1,100);for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,(uint8_t)j));for(unsigned j=0;j<1024;j++){if(j%64==0){etch_native_midi_panic(&a);etch_native_midi(&a,0x90,29+j/64,100);}c.scripture_personality.cxs_source=(j/8)%101+2;c.sub_octave[0]=j%8;c.sub_blend[0]=j%101;block(0);}etch_native_midi_panic(&a);for(unsigned j=0;j<20;j++)block(0);assert(!a.voice[0].active);puts("PASS native source routing, dry parity, blend signatures, 1024 eight-FX blocks and panic");
 if(path){FILE *f=fopen(path,"wb");assert(f);for(unsigned j=0;j<5;j++){const unsigned sources[]={2,2,102,2,52};const unsigned blends[]={0,100,0,50,50};init(sources[j],blends[j]);assert(scripture_compile("HELLO WORLD",&c.scripture_script)==0);etch_native_midi(&a,0x90,57,115);for(unsigned i=0;i<1050;i++)block(f);etch_native_midi_panic(&a);for(unsigned i=0;i<100;i++)block(f);}fclose(f);}}
#endif
int main(int argc,char **argv){kernel();
#ifndef KERNEL_ONLY
 native(argc>1?argv[1]:0);
#endif
 return 0;}
