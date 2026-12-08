/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
#include "scripture_word_store.h"
int main(void){
 ScriptureScript sc={0};assert(scripture_compile("SEE",&sc)<=1);assert(sc.phone[0]==30&&sc.phone[1]==2);printf("PASS SEE maps to S + EE\n");
 unsigned combinations=0,renders=0;
 for(unsigned a=0;a<=100;a++)for(unsigned b=0;b<=100;b++){
  struct etch_fx_settings f;etch_fx_defaults(&f);ScriptureWordSettings q=scripture_word_default;q.sib_in=a;q.sib_out=b;q.sib_soft=a;q.sib_level=b;scripture_word_store(&f,q);ScriptureWordSettings r=scripture_word_load(&f);assert(!memcmp(&r,&q,sizeof q));
  ScriptureVoice v;scripture_reset(&v);scripture_word_configure(&v.word,q);v.phone=30;v.script_active=1;v.script_total=1000;v.phone_age=500;v.script_left=500;assert(scripture_sib_gain(&v)==v.word.sib_level_q8);v.phone_age=0;assert(scripture_sib_gain(&v)==(a?0:v.word.sib_level_q8));v.phone_age=999;v.script_left=0;assert(scripture_sib_gain(&v)==(b?0:v.word.sib_level_q8));v.phone=2;assert(scripture_sib_gain(&v)==256);combinations++;
 }
 struct etch_fx_settings f;etch_fx_defaults(&f);ScriptureWordSettings q=scripture_word_default;scripture_word_store(&f,q);f.wah_sens=f.wah_attack=f.wah_reso=f.wah_mix=0;assert(!memcmp(&q,&(ScriptureWordSettings){1,8,35,95,24,24,40,100,25,24,24,1,65,35,8,16},sizeof q));ScriptureWordSettings r=scripture_word_load(&f);assert(!memcmp(&r,&q,sizeof q));
 unsigned phones[]={30,31,37,38};
 for(unsigned m=0;m<8;m++)for(unsigned p=0;p<8;p++)for(unsigned j=0;j<4;j++)for(unsigned level=0;level<=100;level+=50){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=m==SCRIPTURE_SING?SCRIPTURE_PHRASE:m;v.singing=m==SCRIPTURE_SING; q=scripture_word_default;q.enabled=0;q.sib_level=level;scripture_word_configure(&v.word,q);scripture_prepare(&v,phones[j],p,20,65);
  for(unsigned i=0;i<4096;i++){int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);}
  if(!level)assert(v.scaled_noise==0&&v.scaled_direct==0);if(level)assert(v.scaled_direct>0);
  int32_t voiced=v.target_voiced_q8; q.sib_level=100-level;q.sib_soft=100;scripture_word_configure(&v.word,q);for(unsigned i=0;i<1024;i++)scripture_tick(&v,0x01600000u);assert(v.target_voiced_q8==voiced);scripture_select(&v,2,p);for(unsigned i=0;i<1024;i++)scripture_tick(&v,0x01600000u);renders++;
 }
 unsigned scheduled=0;
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned profile=0;profile<8;profile++)for(unsigned j=0;j<4;j++)for(unsigned timing=0;timing<3;timing++){
  ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode;sc.rate=200;sc.phone[0]=phones[j];sc.phone[1]=2;sc.duration[0]=sc.duration[1]=5;sc.boundary[1]=3;
  ScriptureVoice v;scripture_reset(&v);q=scripture_word_default;q.sib_in=q.sib_out=timing==0?0:timing==1?16:100;scripture_word_configure(&v.word,q);scripture_script_prepare(&v,&sc,0,profile,20,65);
  unsigned seen=0;for(unsigned i=0;i<3000;i++){scripture_script_tick(&v,&sc,1);if(v.script_done)break;if(v.script_pos==1)seen=1;int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);}
  if(mode!=SCRIPTURE_STEP)assert(seen);scheduled++;
 }
 printf("PASS %u parameter/codec/envelope cases; %u rendered mode/profile/phone/live edit cases; %u scheduled contexts\n",combinations,renders,scheduled);return 0;
}
