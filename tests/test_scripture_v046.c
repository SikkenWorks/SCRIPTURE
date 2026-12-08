/* SPDX-License-Identifier: GPL-3.0-only. Sustained vowel expression and isolation. */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "scripture_voice.h"
static unsigned count=0;static uint64_t samples=0;static unsigned maxdist[3];
static void check(ScriptureVoice *s,int32_t x){
 assert(x>=-30000&&x<=30000);assert(s->vowel_motion_q8<=25600u);
 for(unsigned j=0;j<3;j++){
  const ScriptureBand *b=&s->current[j];int32_t edge=16384+b->r;
  int32_t d=edge-b->a,offset=s->render_a[j]-b->a;
  assert(b->r>0&&b->r<16384&&s->render_a[j]>=0&&s->render_a[j]<edge);
  assert(d>0);if(offset<0)offset=-offset;
  assert(offset<=((d*100)>>(10u+j))+1);
  if(!s->vowel_motion_q8)assert(s->render_a[j]==b->a);
  unsigned ratio=(unsigned)(offset*10000/d);if(ratio>maxdist[j])maxdist[j]=ratio;
 }
 samples++;
}
static void run(unsigned p,unsigned phone,unsigned mode,unsigned human,unsigned source,unsigned inc){
 ScriptureVoice s;ScriptureScript sc={0};scripture_reset(&s);
 memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.phone[0]=phone;sc.phone[1]=30;sc.duration[0]=40;sc.duration[1]=10;sc.boundary[1]=3;sc.stress[0]=2;sc.mode=mode;sc.rate=100;sc.sustain=SCRIPTURE_SUSTAIN_HOLD;
 ScripturePersonality pers=scripture_personality_default;pers.humanize=human;scripture_personality_set(&s,&pers);
 scripture_word_configure(&s.word,scripture_word_default);scripture_script_prepare(&s,&sc,phone,p,20,65);s.cxs_source_target=source;
 unsigned moved=0;int32_t min[3]={32768,32768,32768},max[3]={0,0,0};
 for(unsigned i=0;i<49152;i++){
  scripture_script_tick(&s,&sc,1);int32_t x=scripture_tick_source(&s,inc,(int32_t)(i%64u)*512-16384);check(&s,x);
  if(i>=22050u)for(unsigned j=0;j<3;j++){if(s.render_a[j]<min[j])min[j]=s.render_a[j];if(s.render_a[j]>max[j])max[j]=s.render_a[j];}
  if(s.vowel_motion_q8>=256u)moved=1;
 }
 unsigned expected=human>0&&p<SCRIPTURE_WHISPER&&(mode==SCRIPTURE_PHRASE||mode==SCRIPTURE_SING||mode==SCRIPTURE_ONCE||mode==SCRIPTURE_LOOP);
 assert(moved==expected);if(expected){assert(s.hold_latched);assert(max[0]>min[0]&&max[1]>min[1]);}
 /* Disable live, then release: motion must return to the exact base coefficients. */
 pers.humanize=0;scripture_personality_set(&s,&pers);
 for(unsigned i=0;i<8192;i++){scripture_script_tick(&s,&sc,1);check(&s,scripture_tick_source(&s,inc,0));}
 assert(!s.vowel_motion_q8);
 for(unsigned i=0;i<8192;i++){scripture_script_tick(&s,&sc,0);check(&s,scripture_tick_source(&s,inc,0));}
 assert(!s.vowel_motion_q8);count++;
}
int main(void){
 for(unsigned p=0;p<6;p++)for(unsigned phone=0;phone<15;phone++)for(unsigned singing=0;singing<2;singing++)for(unsigned source=0;source<=256;source+=128)
  run(p,phone,singing?SCRIPTURE_SING:SCRIPTURE_PHRASE,100,source,0x01600000u);
 /* Verify grouped/character bypass and HUMANIZE zero; live knob disable above. */
 for(unsigned p=0;p<8;p++)for(unsigned mode=0;mode<8;mode++)for(unsigned human=0;human<=100;human+=100)
  run(p,2,mode,human,0,0x03000000u);
 printf("PASS %u sustained/release scenarios, %llu samples; maximum pole-distance shift (basis points) %u/%u/%u\n",count,(unsigned long long)samples,maxdist[0],maxdist[1],maxdist[2]);
 return 0;
}
