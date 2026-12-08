/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "audio_core.h"
static void kernel(void){
 ScriptureVoice s;uint32_t cases=0;
 for(unsigned profile=0;profile<4;profile++)for(unsigned phone=0;phone<SCRIPTURE_PHONEME_COUNT;phone++){
  for(unsigned j=0;j<3;j++){
   ScriptureStoredBand stored=scripture_base_band(profile,phone,j);const ScriptureStoredBand *b=&stored;
   assert(b->r>=0&&b->r<16384&&b->a<16384+b->r&&b->a> -16384-b->r);
  }
  for(unsigned note=0;note<4;note++){
   scripture_reset(&s);scripture_prepare(&s,phone,profile,note*30,100-note*30);
   int64_t energy=0;for(unsigned i=0;i<8192;i++){
    int32_t v=scripture_tick(&s,0x00400000u<<note);assert(v>=-30000&&v<=30000);energy+=(int64_t)v*v;
   }
   if(phone==SCRIPTURE_SIL)assert(!energy);else assert(energy>10000);
   scripture_prepare(&s,(phone+1u)%SCRIPTURE_PHONEME_COUNT,(profile+1)%4,100,100);
   for(unsigned i=0;i<2048;i++){
    int32_t v=scripture_tick(&s,0x00800000u);assert(v>=-30000&&v<=30000);
   }
   cases++;
  }
 }
 printf("PASS %u phoneme/profile/pitch cases, %u samples incl. transitions\n",cases,cases*10240);
}
static void tick(ScriptureVoice *s,ScriptureScript *script,unsigned n,uint8_t held){
 for(unsigned i=0;i<n;i++){scripture_script_tick(s,script,held);int32_t v=scripture_tick(s,0x00b00000u);assert(v>=-30000&&v<=30000);}
}
static void timing(void){
 ScriptureScript script={SCRIPTURE_ONCE,{21,1,SCRIPTURE_END,0,0,0,0,0},{3,5,3,3,3,3,3,3}};
 ScriptureVoice s;scripture_reset(&s);scripture_script_prepare(&s,&script,0,0,20,50);
 tick(&s,&script,1323,1);assert(s.script_pos==0&&s.script_left==0&&s.script_active);
 tick(&s,&script,1,1);assert(s.script_pos==1&&s.script_left==2204);
 tick(&s,&script,2204,1);assert(s.script_active&&s.script_left==0);
 tick(&s,&script,1,1);assert(s.script_done&&!s.script_active&&s.phone==SCRIPTURE_SIL);
 tick(&s,&script,4096,1);assert(s.script_done&&s.voice_gain_q8==0&&scripture_tick(&s,10000000)==0);
 scripture_note_reset(&s);tick(&s,&script,1,1);assert(s.script_pos==0&&s.script_active);
 script.mode=SCRIPTURE_LOOP;scripture_script_prepare(&s,&script,0,0,20,50);
 tick(&s,&script,1323+2205+1,1);assert(s.script_active&&s.script_pos==0);
 tick(&s,&script,1323,0);assert(!s.script_active&&s.script_done);
 script.mode=SCRIPTURE_STEP;scripture_script_prepare(&s,&script,0,0,20,50);
 tick(&s,&script,1324,1);assert(s.script_pos==0&&s.script_done);
 scripture_note_reset(&s);tick(&s,&script,2206,1);assert(s.script_pos==1&&s.script_done);
 scripture_note_reset(&s);tick(&s,&script,1,1);assert(s.script_pos==0&&s.script_active);
 /* Invalid phone/length data is safely bounded; all-END loop cannot spin. */
 script.mode=SCRIPTURE_LOOP;script.phone[0]=255;scripture_script_prepare(&s,&script,0,255,255,255);
 tick(&s,&script,10000,1);assert(s.script_done&&!s.script_active);
 scripture_reset(&s);scripture_prepare(&s,9,0,20,50);for(unsigned i=0;i<6000;i++)scripture_tick(&s,0x00b00000u);
 assert(s.diph_done);scripture_note_reset(&s);assert(!s.diph_done&&s.target[0].a==scripture_base_band(0,9,0).a);
 puts("PASS exact 44.1 kHz timing, ONCE, LOOP, release, STEP, restart, empty/invalid data, diphthong reset");
}
#ifndef KERNEL_ONLY
static struct etch_native_audio audio;static struct etch_native_controls c;static int16_t pcm[256];
static void init(void){
 etch_native_reset(&audio);c=(struct etch_native_controls){0};etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.sustain_level=28000;
 c.attack_step=0x20000000u;c.decay_step=0x8000;c.release_step=0x1000000;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=100;c.sub_octave[0]=1;c.sub_detune[0]=12;c.sub_drift[0]=60;
}
static void block(FILE *f){etch_native_render_stereo(&audio,&c,0,pcm,128);if(f)assert(fwrite(pcm,sizeof pcm,1,f)==1);}
static void integration(const char *demo){
 init();c.scripture_script=(ScriptureScript){SCRIPTURE_ONCE,{21,1,24,3,40,40,40,40},{10,18,8,24,12,12,12,12}};
 etch_native_midi(&audio,0x90,57,115);for(unsigned j=0;j<30;j++)block(0);assert(audio.scripture.script_active&&audio.scripture.script_pos==0);
 for(unsigned j=0;j<210;j++)block(0);assert(audio.scripture.script_done&&!audio.scripture.script_active);
 etch_native_midi(&audio,0x80,57,0);for(unsigned j=0;j<80;j++)block(0);
 c.scripture_script.mode=SCRIPTURE_LOOP;etch_native_midi(&audio,0x90,57,115);
 for(unsigned j=0;j<400;j++)block(0);assert(audio.scripture.script_active);
 etch_native_midi(&audio,0x80,57,0);for(unsigned j=0;j<200;j++)block(0);assert(!audio.voice[0].held&&!audio.voice[0].active);
 c.scripture_script.mode=SCRIPTURE_STEP;for(unsigned i=0;i<8;i++){
  etch_native_midi(&audio,0x90,57+i%2,115);block(0);assert(audio.scripture.script_pos==i%4);
  etch_native_midi(&audio,0x80,57+i%2,0);for(unsigned j=0;j<80;j++)block(0);
 }
 for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,(uint8_t)j));
 c.scripture_script.mode=SCRIPTURE_LOOP;c.sub_blend[0]=50;
 etch_native_midi(&audio,0x90,50,115);
 for(unsigned j=0;j<512;j++){c.sub_octave[0]=(j/64)%4;c.sub_detune[0]=j%101;block(0);assert(audio.mono_count<=6);}
 etch_native_midi_panic(&audio);puts("PASS native script render, retrigger, MIDI release, 8-slot FX chain with speech blend");
 if(demo){FILE *f=fopen(demo,"wb");assert(f);init();
  const ScriptureScript phrases[]={
   {SCRIPTURE_ONCE,{21,1,24,3,40,40,40,40},{10,18,8,24,12,12,12,12}}, /* HELLO approximation */
   {SCRIPTURE_ONCE,{30,28,2,23,40,40,40,40},{12,8,22,9,12,12,12,12}}, /* SPEAK approximation */
   {SCRIPTURE_ONCE,{35,2,6,29,26,6,32,40},{8,14,15,7,9,18,8,12}} /* WE ARE NOT */
  };
  for(unsigned mix=0;mix<=100;mix+=50){c.sub_blend[0]=mix;c.main_wave=mix!=0;
   for(unsigned i=0;i<3;i++){c.scripture_script=phrases[i];c.sub_octave[0]=i%2?2:1;
    etch_native_midi(&audio,0x90,57+i*2,115);for(unsigned j=0;j<370;j++)block(f);
    etch_native_midi(&audio,0x80,57+i*2,0);for(unsigned j=0;j<100;j++)block(f);
   }
  }fclose(f);
 }
}
#endif
int main(int argc,char **argv){kernel();timing();
#ifndef KERNEL_ONLY
 integration(argc>1?argv[1]:0);
#endif
 return 0;}
