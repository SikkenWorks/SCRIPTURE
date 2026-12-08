/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "scripture_voice.h"
static void seq(ScriptureScript *s, unsigned mode,unsigned rate){
 *s=(ScriptureScript){0};for(unsigned i=0;i<SCRIPTURE_STEPS;i++)s->phone[i]=SCRIPTURE_END;
 s->mode=mode;s->rate=rate;s->phone[0]=0;s->phone[1]=25;s->phone[2]=2;s->phone[3]=30;s->phone[4]=1;
 for(unsigned i=0;i<5;i++)s->duration[i]=18;
 s->boundary[4]=SCRIPTURE_WORD_END|SCRIPTURE_SYLL_END;
}
int main(void){
 unsigned cases=0;
 const unsigned stops[]={15,17,20,28,32,23,16,22};
 for(unsigned p=0;p<8;p++)for(unsigned i=0;i<8;i++)for(unsigned rate=50;rate<=200;rate+=50){
  ScriptureVoice v;ScriptureScript s={0};scripture_reset(&v);
  for(unsigned j=0;j<SCRIPTURE_STEPS;j++)s.phone[j]=SCRIPTURE_END;
  s.phone[0]=stops[i];s.duration[0]=3;s.mode=SCRIPTURE_PHRASE;s.rate=rate;
  scripture_script_prepare(&v,&s,0,p,20,50);scripture_script_tick(&v,&s,1);
  assert(v.stop_closure<=v.script_total/3&&v.stop_closure>0);
  assert(v.stop_decay==(1u<<v.stop_shift)&&v.stop_floor<256);
  unsigned len=v.script_total;for(unsigned j=0;j<len+8;j++){int32_t y=scripture_tick(&v,0x01600000u);assert(y>=-30000&&y<=30000);scripture_script_tick(&v,&s,1);}
  assert(v.script_done);cases++;
 }
 ScriptureVoice a,b;scripture_reset(&a);scripture_reset(&b);
 scripture_stop_profile(&a,15);scripture_stop_profile(&b,28);assert(a.stop_closure<b.stop_closure&&a.stop_decay<b.stop_decay);
 scripture_stop_profile(&a,17);scripture_stop_profile(&b,32);assert(a.stop_closure<b.stop_closure);
 scripture_stop_profile(&a,20);scripture_stop_profile(&b,23);assert(a.stop_closure<b.stop_closure&&a.stop_decay<b.stop_decay);
 for(unsigned p=0;p<8;p++)for(unsigned rate=50;rate<=200;rate+=50){
  ScriptureVoice v;ScriptureScript s;ScripturePersonality q=scripture_personality_default;q.humanize=100;q.vibrato=100;
  seq(&s,SCRIPTURE_PHRASE,rate);scripture_reset(&v);scripture_personality_set(&v,&q);scripture_script_prepare(&v,&s,0,p,30,50);
  unsigned nasal=0,continued=0,reset=0,anticipation=0,reduced=0,shimmer=0;uint16_t prior=0;
  for(unsigned i=0;i<100000;i++){
   scripture_script_tick(&v,&s,1);scripture_tick(&v,0x01600000u);
   assert(v.pulse_gain>=243&&v.pulse_gain<=269&&v.reduction<=100&&v.voiced_run<=832);
   if(v.script_pos==1&&v.voiced_run>0)nasal=1;
   if(v.script_pos==2&&prior>0&&v.voiced_run>=prior)continued=1;
   if(v.script_pos==3&&!v.voiced_run)reset=1;
   if(v.anticipating){assert(v.tract_shift==4);anticipation=1;}
   if(v.reduction>0)reduced=1;if(v.pulse_gain!=256)shimmer=1;
   prior=v.voiced_run;if(v.script_done)break;
  }
  assert(v.script_done&&reset&&anticipation&&reduced&&shimmer);if(p!=SCRIPTURE_WHISPER)assert(nasal&&continued);else assert(!nasal&&!continued);
  q.humanize=0;q.vibrato=0;scripture_personality_set(&v,&q);for(unsigned i=0;i<30000;i++)scripture_tick(&v,0x01600000u);assert(v.pulse_gain==256&&v.reduction==0);
 }
 printf("PASS %u stop/profile/rate cases, 32 connected voicing and shimmer cases, control-rate reduction and full modulation OFF\n",cases);return 0;
}
