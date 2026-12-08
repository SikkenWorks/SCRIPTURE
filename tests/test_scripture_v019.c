/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "scripture_voice.h"
#include "scripture_text.h"
int main(void){
 assert(sizeof scripture_targets==2880);
 const char *words[]={"ABYSS","ACOUSTICS","REVERBERATION","WHISPERED","VIBRATO","PHONEMES","SUSTAINED","VORTEX"};
 for(unsigned i=0;i<sizeof words/sizeof *words;i++){ScriptureScript sc={0};assert(scripture_compile(words[i],&sc)==0);assert(sc.phone[0]<SCRIPTURE_END);}
 unsigned checks=0;
 for(unsigned p=0;p<8;p++)for(unsigned ph=0;ph<40;ph++){
  ScriptureVoice v;scripture_reset(&v);scripture_prepare(&v,ph,p,50,50);
  for(unsigned i=0;i<16000;i++)scripture_tick(&v,0x01000000u);
  assert(v.tract_settled);
  ScripturePersonality q=v.personality;q.throat=99;scripture_personality_set(&v,&q);assert(!v.tract_settled);
  for(unsigned i=0;i<16000;i++)scripture_tick(&v,0x01000000u);
  assert(v.tract_settled);
  scripture_select(&v,(ph+1)%40,p);assert(!v.tract_settled);
  for(unsigned i=0;i<16000;i++)scripture_tick(&v,0x01000000u);
  assert(v.tract_settled);
  for(unsigned j=0;j<3;j++)assert(v.current[j].a==v.target[j].a&&v.current[j].r==v.target[j].r&&v.current[j].b==v.target[j].b);
  checks++;
 }
 printf("PASS %u tract-settle/invalidate scenarios, compact coefficient size, 8 new dictionary entries\n",checks);return 0;
}
