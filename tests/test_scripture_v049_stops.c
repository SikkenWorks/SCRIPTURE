/* SPDX-License-Identifier: GPL-3.0-only. Context-sensitive stop regression. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
int main(void){
 static const unsigned phones[]={15,17,20,23,28,32,16,22};
 static const unsigned previous[]={2,30,39,2}; /* vowel, S, silence, word end */
 static const unsigned depths[]={0,20,100};
 static const unsigned modes[]={SCRIPTURE_PHRASE,SCRIPTURE_SING,SCRIPTURE_WORD};
 unsigned long long frames=0;
 for(unsigned p=0;p<8;p++)for(unsigned m=0;m<3;m++)for(unsigned h=0;h<3;h++)for(unsigned f=0;f<8;f++)for(unsigned ctx=0;ctx<4;ctx++)for(unsigned r=100;r<=200;r+=100){
  ScriptureVoice s;ScriptureScript sc={0};scripture_reset(&s);memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=modes[m];sc.rate=r;sc.phone[0]=previous[ctx];sc.phone[1]=phones[f];sc.phone[2]=4;sc.duration[0]=8;sc.duration[1]=10;sc.duration[2]=12;sc.boundary[0]=ctx==3?3:0;sc.boundary[2]=3;
  ScripturePersonality pers=scripture_personality_default;pers.humanize=depths[h];scripture_personality_set(&s,&pers);scripture_word_configure(&s.word,scripture_word_default);scripture_script_prepare(&s,&sc,0,p,20,65);s.cxs_source_target=(ctx%2)*256;
  /* Start the stop with exact preceding context. WORD group may not advance
   * across an explicit boundary; direct start exercises its unchanged policy. */
  scripture_script_start(&s,&sc,0);scripture_script_start(&s,&sc,1);
  unsigned closure=s.stop_closure,floor=s.stop_floor,total=s.script_total;
  assert(total&&closure<=total/3&&floor<=256);
  for(unsigned i=0;i<total;i++){scripture_script_tick(&s,&sc,1);int32_t out=scripture_tick_source(&s,0x01600000u,(int32_t)(frames%64u)*512-16384);assert(out>=-30000&&out<=30000);frames++;}
  printf("%u,%u,%u,%u,%u,%u,%u,%u,%u\n",p,m,depths[h],phones[f],ctx,r,closure,floor,total);
 }
 fprintf(stderr,"PASS %llu bounded samples\n",frames);return 0;
}
