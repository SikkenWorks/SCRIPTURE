/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
#include "scripture_voice.h"
#include "scripture_memory.h"
static struct etch_native_audio a;static struct etch_native_controls c;static int16_t pcm[256];
static void block(void){etch_native_render_stereo(&a,&c,0,pcm,128);}
static void setup(unsigned mode,unsigned human,unsigned formant,unsigned glide){
 etch_native_reset(&a);memset(&c,0,sizeof c);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=32767;c.env_enabled=1;c.sustain_level=30000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=human;c.sub_octave[0]=0;c.sub_detune[0]=12;c.sub_drift[0]=60;c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=SCRIPTURE_DIRECT_SOURCE+formant;c.note_glide_ms=glide;c.note_glide_mode=2;c.note_env_retrigger=0;
 assert(scripture_compile("WE ARE NOT ALONE",&c.scripture_script)==0);c.scripture_script.mode=mode;scripture_set_sustain(&c.scripture_script,3);block();
}
static void note(unsigned n,unsigned on){etch_native_midi(&a,on?0x90:0x80,n,on?115:0);}
static void groups(void){
 for(unsigned mode=SCRIPTURE_SYLLABLE;mode<=SCRIPTURE_WORD;mode++)for(unsigned glide=0;glide<=80;glide+=80){
  setup(mode,100,0,glide);note(57,1);block();assert(a.scripture.script_group_start==0);unsigned next=a.scripture.script_next;
  note(64,1);block();assert(a.scripture.script_group_start==next);unsigned after=a.scripture.script_next;
  note(64,0);block();assert(a.scripture.script_group_start==next&&a.scripture.script_next==after);
  note(57,0);for(unsigned n=0;n<400&&!a.scripture.script_done;n++)block();assert(a.scripture.script_done);
  note(60,1);block();assert(a.scripture.script_group_start==after);note(60,0);for(unsigned n=0;n<400&&!a.scripture.script_done;n++)block();assert(a.scripture.script_done);
 }
 puts("PASS WORD/SYLLABLE short-note finish, overlap advance and fallback without consuming group, glide 0/80ms");
}
static void tails(void){unsigned cases=0;
 for(unsigned profile=0;profile<8;profile++)for(unsigned phone=16;phone<=22;phone+=6)for(unsigned dur=3;dur<=100;dur+=7)for(unsigned rate=50;rate<=200;rate+=50){
  ScriptureVoice v;scripture_reset(&v);ScriptureScript s={0};memset(s.phone,SCRIPTURE_END,sizeof s.phone);s.mode=SCRIPTURE_PHRASE;s.rate=rate;s.phone[0]=phone;s.duration[0]=dur;s.boundary[0]=3;scripture_script_prepare(&v,&s,0,profile,40,50);
  unsigned n=dur*44100u/rate;for(unsigned i=0;i<n;i++){scripture_script_tick(&v,&s,1);int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);assert(v.affricate_tail_shift>=8&&v.affricate_tail_shift<=10);unsigned shift=v.affricate_tail_shift-1u;if(v.script_left<(1u<<shift))assert(x<=((30000*(int32_t)v.script_left)>>shift)+1&&x>=-((30000*(int32_t)v.script_left)>>shift)-1);if(!v.script_left)assert(x==0);}
  scripture_script_tick(&v,&s,1);assert(v.script_done);cases++;
 }
 ScriptureScript s={0};assert(scripture_compile("BITCH",&s)<=1);assert(s.phone[0]==15&&s.phone[1]==12&&s.phone[2]==16&&s.phone[3]==SCRIPTURE_END);
 ScriptureVoice v;scripture_reset(&v);memset(&s,0,sizeof s);memset(s.phone,SCRIPTURE_END,sizeof s.phone);s.mode=SCRIPTURE_PHRASE;s.phone[0]=16;s.phone[1]=0;s.duration[0]=10;s.duration[1]=12;s.boundary[1]=3;scripture_script_prepare(&v,&s,0,0,20,50);scripture_script_tick(&v,&s,1);assert(!v.affricate_tail_shift);
 printf("PASS %u CH/JH end tapers, internal CH preserved and BITCH phonemes\n",cases);
}
static uint64_t hash_route(unsigned h,unsigned f){setup(SCRIPTURE_PHRASE,h,f,0);note(57,1);uint64_t hash=1469598103934665603ull;for(unsigned n=0;n<300;n++){block();for(unsigned i=0;i<256;i++){hash^=(uint16_t)pcm[i];hash*=1099511628211ull;}}return hash;}
int main(void){
 unsigned states=0;for(unsigned h=0;h<=100;h++)for(unsigned f=0;f<=100;f++){
  ScriptureRoute a=scripture_route_limit((ScriptureRoute){h,f},0),b=scripture_route_limit((ScriptureRoute){h,f},1);
  assert(a.human==h&&b.formant==f);assert(a.formant==(f>100-h?100-h:f));assert(b.human==(h>100-f?100-f:h));
  ScriptureRoute r=scripture_route(1,a.human,scripture_route_encode(a));assert(r.human==a.human&&r.formant==a.formant);
  assert(scripture_route_weight(r)==(h+a.formant)*32768u/100u);assert(scripture_route_source(r)<=256);
  ScriptureRoute old=scripture_route(1,h,f+2);assert(old.human==h&&old.formant==((100-h)*f+50)/100);
  assert(scripture_route(1,h,SCRIPTURE_DIRECT_SOURCE+f).formant==a.formant);
  if(h+f<=100){ScriptureMemory m={0},u;ScripturePackedMemory pack;m.enabled=1;m.personality=scripture_personality_default;m.personality.cxs_source=scripture_route_encode(a);m.blend=h;strcpy(m.text,"HELLO WORLD");assert(scripture_compile(m.text,&m.script)==0);assert(scripture_memory_pack(&pack,&m));scripture_memory_unpack(&u,&pack);assert(u.blend==h&&u.personality.cxs_source==m.personality.cxs_source);}
  states++;
 }
 assert(hash_route(100,0)==hash_route(100,100));assert(hash_route(0,0)!=hash_route(0,100));assert(hash_route(0,100)!=hash_route(100,0));assert(hash_route(50,50)!=hash_route(50,0));
 printf("PASS %u pairs, both knob priorities, direct routing, legacy mapping, valid storage and distinct PCM endpoints\n",states);groups();tails();return 0;
}
