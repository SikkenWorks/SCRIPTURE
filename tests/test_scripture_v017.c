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
 unsigned cases=0;
 for(unsigned route=0;route<3;route++)for(unsigned glide=0;glide<2;glide++){
  setup(SCRIPTURE_SING,route==0?2:route==1?102:52,route==0?100:route==1?0:50,2,glide?80:0);
  midi(48,1);held_vowel();unsigned pos=a.scripture.script_pos;uint32_t birth=a.voice[0].birth,phase=a.scripture.phase,old=a.mono_current_inc;int32_t env=a.voice[0].env;
  midi(55,1);assert(a.voice[0].birth==birth&&a.scripture.phase==phase&&a.voice[0].env==env&&a.scripture.hold_latched&&!a.scripture.script_pending);assert(a.mono_target_inc>old&&a.mono_glide_left==(glide?3520u:880u));
  block(0);assert(a.mono_current_inc>old&&a.mono_current_inc<a.mono_target_inc);blocks(40,0);assert(a.mono_current_inc==a.mono_target_inc&&a.scripture.script_pos==pos&&a.scripture.hold_latched);
  midi(60,1);blocks(40,0);assert(a.voice[0].birth==birth&&a.scripture.script_pos==pos);midi(60,0);assert(a.voice[0].note==183);blocks(40,0);midi(55,0);assert(a.voice[0].note==176);blocks(40,0);assert(a.scripture.hold_latched&&a.voice[0].birth==birth);
  midi(48,0);blocks(200,0);assert(!a.voice[0].active&&!a.scripture.script_active);midi(48,1);block(0);assert(a.voice[0].birth!=birth&&a.scripture.script_pos==0);etch_native_midi_panic(&a);blocks(20,0);assert(!a.voice[0].active);cases++;
 }
 /* Live panel ownership/fallback. */
 setup(SCRIPTURE_SING,2,100,2,0);blocks(200,1u);assert(a.scripture.hold_latched);uint32_t birth=a.voice[0].birth;blocks(20,1u|1u<<7);assert(a.voice[0].note==7&&a.voice[0].birth==birth&&a.scripture.hold_latched);blocks(20,1u);assert(a.voice[0].note==0&&a.voice[0].birth==birth);blocks(200,0);assert(!a.voice[0].active);cases++;
 /* Phrase continues through changing notes before the sustained vowel. */
 setup(SCRIPTURE_SING,2,100,2,0);midi(48,1);blocks(5,0);uint32_t left=a.scripture.script_left;birth=a.voice[0].birth;midi(52,1);block(0);assert(a.scripture.script_left==left-128&&a.voice[0].birth==birth);held_vowel();cases++;
 /* Existing PHRASE and dry CXS are not silently converted to legato. */
 for(unsigned dry=0;dry<2;dry++){setup(dry?SCRIPTURE_SING:SCRIPTURE_PHRASE,2,dry?0:100,2,0);midi(48,1);block(0);birth=a.voice[0].birth;midi(55,1);assert(a.voice[0].birth!=birth);cases++;}
 /* Sung notes suppress speech prosody but keep the original text timing. */
 ScriptureScript pros={0};ScriptureVoice voice;assert(scripture_compile("HELLO?",&pros)==0);pros.mode=SCRIPTURE_SING;scripture_reset(&voice);scripture_script_prepare(&voice,&pros,0,0,20,50);for(unsigned i=0;i<50000;i++){scripture_script_tick(&voice,&pros,1);scripture_tick(&voice,0x01600000u);assert(voice.singing&&voice.prosody_goal==0&&voice.prosody==0);}assert(voice.script_done);
 /* Stored mode is lossless with the existing record sizes. */
 ScriptureMemory m={0},out;ScripturePackedMemory p;assert(scripture_compile("SING",&m.script)==0);m.script.mode=SCRIPTURE_SING;scripture_set_sustain(&m.script,2);m.personality=scripture_personality_default;strcpy(m.text,"SING");m.enabled=1;m.blend=100;assert(scripture_memory_pack(&p,&m));scripture_memory_unpack(&out,&p);assert(!memcmp(&m,&out,sizeof m));
 printf("PASS %u native SING/legacy note scenarios: phase, script, ADSR, pitch ramp, fallback, release, panic and compact preset roundtrip\n",cases);
 if(argc>1){demo=fopen(argv[1],"wb");assert(demo);setup(SCRIPTURE_SING,2,100,2,55);midi(57,1);held_vowel();blocks(80,0);midi(61,1);blocks(130,0);midi(64,1);blocks(130,0);midi(69,1);blocks(140,0);midi(69,0);blocks(130,0);midi(64,0);blocks(130,0);midi(61,0);blocks(130,0);midi(57,0);blocks(200,0);fclose(demo);}
 return 0;
}
