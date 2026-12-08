/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "scripture_voice.h"
#include "scripture_text.h"
static void kernel(void){
 ScriptureVoice v; ScriptureScript s={0}; ScripturePersonality q={1,50,50,0,0,0};
 unsigned cases=0;
 for(unsigned profile=0;profile<8;profile++)for(unsigned rate=50;rate<=200;rate+=50){
  assert(scripture_compile("MANY NEW WORDS",&s)==0);s.mode=SCRIPTURE_PHRASE;s.rate=rate;s.sustain=0;
  scripture_reset(&v);scripture_personality_set(&v,&q);scripture_script_prepare(&v,&s,0,profile,20,50);
  unsigned reverse=0, nasal=0;for(unsigned i=0;i<220500;i++){
   scripture_script_tick(&v,&s,1);int32_t y=scripture_tick(&v,0x00400000u);assert(y>=-30000&&y<=30000);
   assert(v.nasal_mix>=0&&v.nasal_mix<=256&&v.closure_left<=24);
   if(v.anticipating&&v.phone>=15&&v.target_phone<15)reverse=1;
   if(v.nasal_mix>200)nasal=1;
   if(v.script_done&&v.nasal_mix==0)break;
  }assert(reverse&&nasal&&v.script_done);cases++;
 }
 /* New free-running drift remains active beyond the saturated phone age. */
 q.humanize=100;scripture_reset(&v);scripture_personality_set(&v,&q);scripture_prepare(&v,0,0,20,50);
 unsigned changes=0;int32_t old=0;for(unsigned i=0;i<600000;i++){scripture_tick(&v,0x00400000u);if(i>450000&&v.wander_target!=old)changes++;old=v.wander_target;assert(v.pitch_wander>=-100&&v.pitch_wander<=100);}assert(changes>50);
 q.humanize=0;scripture_personality_set(&v,&q);for(unsigned i=0;i<20000;i++)scripture_tick(&v,0x00400000u);assert(v.pitch_wander==0&&v.pitch_delta==0);
 printf("PASS %u context/rate/profile cases, nasal ramp, bounded source transient, long sustain drift and modulation OFF\n",cases);
}
int main(void){kernel();return 0;}
