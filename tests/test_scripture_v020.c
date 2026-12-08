/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "scripture_voice.h"
static void setup(ScriptureVoice *v, unsigned p, unsigned singing, unsigned depth){
 scripture_reset(v);ScripturePersonality q=scripture_personality_default;q.humanize=0;q.vibrato=depth;scripture_personality_set(v,&q);scripture_prepare(v,0,p,35,50);v->singing=singing;
}
int main(void){
 int32_t old=scripture_vibrato_shape(0);
 for(unsigned i=1;i<=65536;i++){int32_t y=scripture_vibrato_shape((uint32_t)i<<16);assert(y>=-32767&&y<=32767);assert(y-old<=5&&old-y<=5);old=y;}
 unsigned checks=0;
 for(unsigned p=0;p<8;p++)for(unsigned depth=0;depth<=100;depth+=25){
  ScriptureVoice a,b;setup(&a,p,0,depth);setup(&b,p,1,depth);
  int32_t pa=0,pb=0;
  for(unsigned i=0;i<32000;i++){scripture_tick(&a,0x01600000u);scripture_tick(&b,0x01600000u);int32_t x=a.pitch_delta<0?-a.pitch_delta:a.pitch_delta,y=b.pitch_delta<0?-b.pitch_delta:b.pitch_delta;if(x>pa)pa=x;if(y>pb)pb=y;}
  if(p==SCRIPTURE_WHISPER||!depth)assert(!pa&&!pb);else {assert(pa>0&&pb>=2*pa-2&&pb<=2*pa+2&&pb<=520);}
  checks++;
 }
 for(unsigned p=0;p<8;p++)for(unsigned rate=100;rate<=200;rate+=50)for(unsigned mode=0;mode<3;mode++){
  ScriptureVoice v;ScriptureScript s={0};for(unsigned i=0;i<SCRIPTURE_STEPS;i++)s.phone[i]=SCRIPTURE_END;
  s.phone[0]=0;s.phone[1]=30;s.duration[0]=s.duration[1]=3;s.rate=rate;s.mode=mode==2?SCRIPTURE_STEP:SCRIPTURE_PHRASE;s.sustain=mode==1?SCRIPTURE_SUSTAIN_HOLD:0;
  scripture_reset(&v);scripture_script_prepare(&v,&s,0,p,25,50);unsigned saw=0;
  unsigned len=3*44100u/rate;for(unsigned i=0;i<len+8;i++){scripture_script_tick(&v,&s,1);if(v.anticipating){assert(v.script_pos==0&&v.target_phone==30);saw=1;}scripture_tick(&v,0x01600000u);}
  assert(saw==(mode==0));checks++;
 }
 assert(scripture_noise_shape(32)!=scripture_noise_shape(30));assert(scripture_noise_shape(28)!=scripture_noise_shape(32));assert(scripture_noise_shape(15)==scripture_noise_shape(28));
 printf("PASS 65536 vibrato continuity steps, %u profile/depth and short coarticulation scenarios, distinct stop noise routes\n",checks);return 0;
}
