/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
#include "scripture_word_store.h"
static struct etch_native_audio a;
static struct etch_native_controls c;
static int16_t pcm[256],reference[256];
static void block(void){etch_native_render_stereo(&a,&c,0,pcm,128);}
static void setup(unsigned mode,unsigned wet,unsigned vocal){
 etch_native_reset(&a);memset(&c,0,sizeof c);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.env_enabled=1;c.sustain_level=30000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=wet!=2;ru_chain_clear(&c.fx_chain);c.main_wave=vocal;c.sub_blend[0]=100;c.sub_detune[0]=12;c.sub_drift[0]=60;c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=SCRIPTURE_DIRECT_SOURCE;c.scripture_word=scripture_word_default;
 assert(scripture_compile("WE ARE NOT ALONE",&c.scripture_script)==0);c.scripture_script.mode=mode;c.scripture_script.rate=100;c.scripture_script.sustain=SCRIPTURE_SUSTAIN_NORMAL;
 if(wet){for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,j));c.drive=c.fx_chain_drive=c.chorus=c.delay=c.reverb=32767;memset(&c.fx_settings,127,sizeof c.fx_settings);}
 block();etch_native_midi(&a,0x90,50,115);
}
static void midi(unsigned pitch,unsigned on){etch_native_midi(&a,on?0x90:0x80,pitch,on?115:0);}
int main(void){
 unsigned cases=0;
 /* every setting range, including zero/full, and no discontinuous gain on begin */
 for(unsigned k=0;k<256;k++){
  ScriptureWordEnvelope w={0};ScriptureWordSettings q={1,k,255-k,k%101,k,k%101,(255-k)%101,(k*7)%101,k%101};scripture_word_configure(&w,q);
  scripture_word_begin(&w,2000,0,1,0);
  for(unsigned i=0;i<2000;i++){int32_t old=w.gain;int32_t v=scripture_word_apply(&w,30000,!(i&15),0);assert(w.gain>=0&&w.gain<=32768&&v>=0&&v<=30000);assert(w.gain-old<=2048&&old-w.gain<=2048);if(w.left)w.left--;}
  scripture_word_begin(&w,2000,1,0,0);scripture_word_stop(&w);for(unsigned i=0;i<12000;i++)scripture_word_apply(&w,30000,!(i&15),0);assert(!w.gain&&!w.active);cases++;
 }
 /* Test the actual script and DSP on all modes (manual included), all profiles,
  * and three distinct envelope configurations. Preserve nonzero audible output. */
 for(unsigned mode=0;mode<=SCRIPTURE_SING;mode++)for(unsigned voice=0;voice<8;voice++)for(unsigned variant=0;variant<3;variant++){
  setup(mode,0,1);c.sub_octave[0]=voice;c.scripture_word.sustain=variant==0?95:variant==1?50:100;c.scripture_word.attack=variant==2?0:8;c.scripture_word.release=variant==2?0:24;
  if(mode==SCRIPTURE_MANUAL)c.sub_type[0]=0;
  if(mode==SCRIPTURE_LOOP)c.scripture_script.loop=1;
  unsigned nonzero=0,active=0;for(unsigned i=0;i<360;i++){block();active+=a.scripture.word.active;assert(a.scripture.word.gain>=0&&a.scripture.word.gain<=32768);for(unsigned j=0;j<256;j++)nonzero+=pcm[j]!=0;}
  assert(active&&nonzero);midi(50,0);for(unsigned i=0;i<180;i++)block();assert(!a.voice[0].active);cases++;
 }
 /* Internal word joining keeps a nonzero gain at an ordinary word boundary.
  * In grouped mode each trigger is separately enveloped. */
 for(unsigned mode=0;mode<2;mode++){
  setup(mode?SCRIPTURE_SING:SCRIPTURE_PHRASE,0,1);unsigned joins=0;uint8_t last=255;
  for(unsigned i=0;i<500;i++){block();if(a.scripture.script_active&&a.scripture.script_pos!=last){if(last!=255&&(c.scripture_script.boundary[last]&SCRIPTURE_WORD_END)){assert(a.scripture.word.joined);assert(a.scripture.word.gain>24000);joins++;}last=a.scripture.script_pos;}}
  assert(joins>=2);cases++;
 }
 /* Note gap: 2 blocks < 25 ms, preserve position/phase/envelope/birth.
  * After a longer gap the normal new-note behavior is restored. */
 setup(SCRIPTURE_SING,0,1);for(unsigned i=0;i<10;i++)block();uint32_t birth=a.voice[0].birth;uint8_t pos=a.scripture.script_pos;midi(50,0);block();block();assert(a.scripture.sing_gap&&a.scripture.script_active&&a.voice[0].active&&!a.voice[0].held);midi(55,1);assert(a.voice[0].birth==birth&&a.scripture.script_pos>=pos&&a.voice[0].held);block();midi(55,0);for(unsigned i=0;i<30;i++)block();assert(!a.scripture.sing_gap&&!a.voice[0].active);midi(60,1);block();assert(a.voice[0].birth!=birth);etch_native_midi_panic(&a);for(unsigned i=0;i<20;i++)block();assert(!a.scripture.sing_gap&&!a.voice[0].active);cases++;
 /* Compare dry against hostile old FX configurations. Actual rendered PCM,
  * all ten effect families represented by stored slots/settings, both routing modes. */
 static int16_t capture[64][256];
 for(unsigned vocal=0;vocal<2;vocal++){
  setup(SCRIPTURE_PHRASE,0,vocal);for(unsigned i=0;i<64;i++){block();memcpy(capture[i],pcm,sizeof pcm);}
  for(unsigned legacy=1;legacy<=2;legacy++){setup(SCRIPTURE_PHRASE,legacy,vocal);for(unsigned i=0;i<64;i++){block();assert(!memcmp(capture[i],pcm,sizeof pcm));}cases++;}
 }
 /* Backward-compatible field codec; absent or invalid magic defaults. */
 struct etch_fx_settings fx;etch_fx_defaults(&fx);ScriptureWordSettings q=scripture_word_load(&fx);assert(!memcmp(&q,&scripture_word_default,sizeof q));
 for(unsigned i=0;i<251;i++){ScriptureWordSettings x={1,i,250-i,i%101,i,(i+2)%101,(i+3)%101,(i+4)%101,(i+5)%101,0,0,1,65,35,8,16};scripture_word_store(&fx,x);q=scripture_word_load(&fx);assert(!memcmp(&q,&x,sizeof q));cases++;}fx.reverse_feed=0;q=scripture_word_load(&fx);assert(!memcmp(&q,&scripture_word_default,sizeof q));
 printf("PASS %u envelope / mode / join / gap / FX-bypass / settings cases\n",cases);return 0;
}
