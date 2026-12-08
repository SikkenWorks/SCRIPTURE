/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_v036_reference.h"
static void stable(ScriptureBand b){assert(b.r>0&&b.r<16384&&b.a>0&&b.a<16384+b.r&&b.b>0&&b.b<2048);}
static void contains(int32_t v,int32_t a,int32_t b){assert(v>=(a<b?a:b)&&v<=(a>b?a:b));}
int main(void){
 unsigned packed=0,gestures=0,live=0,balances=0,cache=0;
 for(unsigned p=0;p<4;p++)for(unsigned f=0;f<40;f++)for(unsigned j=0;j<3;j++){
  ScriptureStoredBand a=scripture_base_band(p,f,j),b=scripture_v035_reference[p][f][j];assert(a.a==b.a&&a.r==b.r&&a.b==b.b);packed++;
 }
 assert(sizeof scripture_base_a+sizeof scripture_base_rb+sizeof scripture_base_pairs==1664u);
 assert(scripture_gesture_blend(35,0,2,0)==1&&scripture_gesture_blend(35,0,2,1)==3&&scripture_gesture_blend(29,0,2,2)==3);
 for(unsigned p=0;p<6;p++)for(unsigned f=0;f<39;f++)if(scripture_sonorant(f))for(unsigned t=0;t<39;t++)if(scripture_sonorant(t))for(unsigned ms=0;ms<=100;ms+=50){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;scripture_prepare(&v,f,p,12,65);v.script_active=1;v.script_total=4410;v.gesture_samples=scripture_word_samples(ms);scripture_formants(&v,t);assert(v.gesture_active);
  ScriptureBand start[3];memcpy(start,v.current,sizeof start);unsigned ticks=0,limit=(65536u+v.gesture_step-1u)/v.gesture_step;
  while(v.gesture_active){assert(ticks++<limit);scripture_gesture_tick(&v);for(unsigned j=0;j<3;j++){stable(v.current[j]);contains(v.current[j].a,start[j].a,v.target[j].a);contains(v.current[j].r,start[j].r,v.target[j].r);contains(v.current[j].b,start[j].b,v.target[j].b);}}
  assert(ticks==limit&&v.tract_settled&&!memcmp(v.current,v.target,sizeof v.target));gestures++;
 }
 /* Actual word-boundary scheduler, interrupted gesture, and every sonorant pair.
  * Short explicit durations deliberately stress arrival and retargeting. */
 for(unsigned p=0;p<6;p++)for(unsigned f=0;f<39;f++)if(scripture_sonorant(f))for(unsigned t=0;t<39;t++)if(scripture_sonorant(t))for(unsigned mode=0;mode<2;mode++){
  ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode?SCRIPTURE_SING:SCRIPTURE_PHRASE;sc.rate=200;sc.phone[0]=f;sc.phone[1]=t;sc.duration[0]=3;sc.duration[1]=3;sc.boundary[0]=sc.boundary[1]=3;
  ScriptureVoice v;scripture_reset(&v);scripture_word_configure(&v.word,scripture_word_default);scripture_script_prepare(&v,&sc,0,p,12,65);uint8_t reached=0;
  for(unsigned i=0;i<1400;i++){scripture_script_tick(&v,&sc,1);int32_t sample=scripture_tick(&v,0x01600000u);assert(sample>=-30000&&sample<=30000);for(unsigned j=0;j<3;j++)stable(v.current[j]);if(v.script_pos==1)reached=1;}
  assert(reached&&v.script_done);live++;
 }
 const uint32_t base=6370029u;
 for(unsigned p=0;p<8;p++)for(unsigned f=0;f<40;f++)for(unsigned k=0;k<5;k++){
  uint32_t inc=base<<k;int32_t a=scripture_sing_balance(p,f,inc),lo=scripture_sing_balance(p,f,inc-1),hi=scripture_sing_balance(p,f,inc+1);
  assert(a>=100&&a<=173&&lo>=100&&lo<=173&&hi>=100&&hi<=173);assert(a-lo<=1&&lo-a<=1&&a-hi<=1&&hi-a<=1);
  uint8_t idx=scripture_sing_index(f);if(p<6&&idx<22)assert(a==scripture_sing_table[p][k][idx]);else assert(a==128);balances++;
 }
 /* Cached source coefficient must be exact at all representative increments,
  * including initial zero, changing pitch, and held pitch. */
 for(unsigned p=0;p<6;p++){
  ScriptureVoice v;scripture_reset(&v);int32_t a=0,b=0;
  for(unsigned k=0;k<4096;k++){uint32_t inc=k%3==0?(uint32_t)k*1048573u:v.glottal_inc;scripture_glottal_band(&v,inc);assert(v.glottal_alpha==scripture_human_alpha(inc));int32_t x=(int32_t)((k*2654435761u)>>17)-16384;assert(scripture_human_source(x,&a,inc,p)==scripture_human_source_alpha(x,&b,v.glottal_alpha,p));assert(a==b);cache++;}
 }
 printf("PASS %u exact base bands; %u bounded cubic gestures; %u live sonorant pairs; %u gain anchor cases; %u cache parity samples; Voice state %zu B\n",packed,gestures,live,balances,cache,sizeof(ScriptureVoice));
 return 0;
}
