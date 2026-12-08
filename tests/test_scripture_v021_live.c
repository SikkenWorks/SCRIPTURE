/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
#include "scripture_memory.h"
static struct etch_native_audio a;
static struct etch_native_controls c;
static int16_t pcm[256];
static FILE *demo;
static void block(uint32_t keys){etch_native_render_stereo(&a,&c,keys,pcm,128);if(demo)assert(fwrite(pcm,sizeof pcm,1,demo)==1);}
static void blocks(unsigned n,uint32_t keys){while(n--)block(keys);}
static void setup(unsigned mode,unsigned source,unsigned blend,unsigned sustain,unsigned glide){
 etch_native_reset(&a);memset(&c,0,sizeof c);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.env_enabled=1;c.sustain_level=28000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=blend;c.sub_detune[0]=12;c.sub_drift[0]=60;c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=source;c.note_glide_ms=glide;c.note_env_retrigger=1;
 assert(scripture_compile("SING",&c.scripture_script)==0);c.scripture_script.mode=mode;scripture_set_sustain(&c.scripture_script,sustain);block(0);
}
static void midi(unsigned pitch,unsigned on){etch_native_midi(&a,on?0x90:0x80,pitch,on?110:0);}
static void held_vowel(void){for(unsigned j=0;j<800&&!a.scripture.hold_latched;j++)block(0);assert(a.scripture.hold_latched);}
int main(int argc,char **argv){
 ScripturePhraseBank bank={0};ScriptureScript script={0};char text[64];
 const char *names[]={"SING","HELLO WORLD","I AM ALIVE"};
 for(unsigned j=0;j<3;j++){assert(scripture_compile(names[j],&script)<=1);assert(scripture_phrase_store(&bank,j,names[j],&script));}
 if(argc>1){demo=fopen(argv[1],"wb");assert(demo);}
 for(unsigned scenario=0;scenario<6;scenario++){
  unsigned route=scenario%3;
  setup(SCRIPTURE_SING,route==0?2:route==1?102:52,route==0?100:route==1?0:50,2,55);
  if(scenario>=3){for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,(uint8_t)j));assert(c.fx_chain.enabled==255); }
  assert(scripture_phrase_recall(&bank,0,text,&c.scripture_script));midi(57,1);held_vowel();blocks(40,0);
  unsigned birth=a.voice[0].birth;int32_t env=a.voice[0].env;
  for(unsigned j=1;j<3;j++){
   assert(scripture_phrase_recall(&bank,j,text,&c.scripture_script));assert(!strcmp(text,names[j]));assert(c.scripture_script.mode==SCRIPTURE_SING&&c.scripture_script.sustain==SCRIPTURE_SUSTAIN_HOLD);
   block(0);assert(a.voice[0].birth==birth&&a.voice[0].held&&a.scripture.script_active&&a.scripture.script_pos==0&&a.voice[0].env==env);
   held_vowel();midi(64,1);blocks(50,0);assert(a.voice[0].birth==birth&&a.scripture.hold_latched);midi(64,0);blocks(40,0);assert(a.scripture.hold_latched);
  }
  /* Deleting the currently sounding stored phrase must not alter live synthesis. */
  ScripturePhraseBank copy=bank;ScriptureScript before=c.scripture_script;
  assert(scripture_phrase_delete_press(&copy,2,0)==4&&scripture_phrase_delete_press(&copy,2,4)==5);
  assert(!memcmp(&before,&c.scripture_script,sizeof before));blocks(40,0);assert(a.voice[0].birth==birth&&a.scripture.hold_latched);
  midi(57,0);blocks(200,0);assert(!a.voice[0].active&&!a.scripture.script_active);etch_native_midi_panic(&a);
 }
 if(demo)fclose(demo);puts("PASS six live phrase switch/delete SING scenarios in HUMAN, CXS FORMANT and hybrid, dry and eight FX; ADSR/birth unchanged, legato and release retained");return 0;
}
