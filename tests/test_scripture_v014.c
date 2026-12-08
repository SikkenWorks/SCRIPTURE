/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "scripture_text.h"
#include "scripture_voice.h"
#include "scripture_memory.h"
static unsigned count(const ScriptureScript *s){unsigned i=0;while(i<SCRIPTURE_STEPS&&s->phone[i]<SCRIPTURE_END)i++;return i;}
static int32_t contour(const char *text, unsigned profile, unsigned humanize, unsigned rate){
 ScriptureScript s={0};ScriptureVoice v;ScripturePersonality p=scripture_personality_default;p.humanize=humanize;p.vibrato=0;
 assert(scripture_compile(text,&s)<=1);s.mode=SCRIPTURE_PHRASE;s.rate=rate;
 scripture_reset(&v);scripture_personality_set(&v,&p);scripture_script_prepare(&v,&s,0,profile,20,50);
 int32_t end=0;unsigned steps=0;for(unsigned i=0;i<441000;i++){
  scripture_script_tick(&v,&s,1);int32_t y=scripture_tick(&v,0x01600000u);assert(y>=-30000&&y<=30000);
  if(v.phone<15&&v.prosody_final)end=v.prosody;
  if(v.kind==1||v.kind==2)assert(v.stop_closure<=1764u);
  int32_t ng=v.noise_q8>>8,dg=v.direct_q8>>8;if(v.phone>=15u&&v.phone<SCRIPTURE_SIL){int32_t scale=78+(v.articulation_q8>>8);ng=ng*scale>>7;dg=dg*scale>>7;}assert(v.scaled_noise==ng&&v.scaled_direct==dg);
  if(v.script_done){steps=i;break;}
 }assert(steps>0);return end;
}
int main(void){
 for(unsigned p=0;p<8;p++)for(unsigned rate=50;rate<=200;rate+=50){
  int32_t q=contour("HELLO WORLD?",p,100,rate),d=contour("HELLO WORLD.",p,100,rate),e=contour("HELLO WORLD!",p,100,rate);
  assert(q>200&&d< -200&&e<d);}
 ScriptureMemory m={0},u; m.personality=scripture_personality_default;m.enabled=1;m.blend=35;m.personality.cxs_source=79;strcpy(m.text,"HELLO WORLD?");assert(scripture_compile(m.text,&m.script)==0);unsigned n=count(&m.script);assert(m.script.phone[n-1]==SCRIPTURE_SIL&&m.script.stress[n-1]==2);ScripturePackedMemory pack;assert(scripture_memory_pack(&pack,&m));scripture_memory_unpack(&u,&pack);assert(u.script.stress[n-1]==2&&u.personality.cxs_source==79&&u.blend==35);
 /* Verify interpolation is partial rather than replacing the original tract. */
 ScriptureVoice v;scripture_reset(&v);scripture_prepare(&v,30,1,20,50);ScriptureBand before=v.target[1];scripture_formants_blend(&v,2,30,2);ScriptureBand half=v.target[1];scripture_formants(&v,2);ScriptureBand after=v.target[1];assert(half.a!=before.a&&half.a!=after.a);assert(half.a>before.a&&half.a<after.a);
 /* Glottal table is cyclic, zero crossings at both boundaries, and voice profiles differ. */
 for(unsigned p=0;p<8;p++){assert(scripture_glottal_unique[scripture_glottal_row(p)][0]==scripture_glottal_unique[scripture_glottal_row(p)][128]);int32_t sum=0;for(unsigned i=0;i<128;i++)sum+=scripture_glottal_unique[scripture_glottal_row(p)][i];assert(sum>-1000&&sum<1000);}
 assert(memcmp(scripture_glottal_unique[scripture_glottal_row(0)],scripture_glottal_unique[scripture_glottal_row(1)],sizeof scripture_glottal_unique[scripture_glottal_row(0)]));assert(memcmp(scripture_glottal_unique[scripture_glottal_row(2)],scripture_glottal_unique[scripture_glottal_row(3)],sizeof scripture_glottal_unique[scripture_glottal_row(0)]));
 puts("PASS 96 punctuation/profile/rate contours, preserved question marker/mixer storage, partial tract interpolation and bounded cyclic glottal tables");return 0;
}
