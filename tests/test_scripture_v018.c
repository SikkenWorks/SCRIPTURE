/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "scripture_voice.h"
int main(void){
 ScriptureVoice s; scripture_reset(&s);
 const uint32_t edges[]={0x01000000u,0x01800000u,0x04000000u,0x06000000u,0x08000000u,0x0c000000u,0x10000000u,0x18000000u};
 unsigned cases=0;
 for(unsigned p=0;p<8;p++)for(unsigned j=0;j<8;j++){
  uint32_t edge=edges[j];int32_t old=0;
  for(int d=-1;d<=1;d++){
   scripture_glottal_band(&s,edge+(uint32_t)d);
   assert(s.glottal_band<=4u&&(!s.glottal_mix||s.glottal_band<4u));
   unsigned bank=s.glottal_band;
   const int16_t *a=bank?scripture_glottal_banks[bank-1][scripture_glottal_row(p)]:scripture_glottal_unique[scripture_glottal_row(p)];
   int32_t x=scripture_glottal_read(a,37,96);
   if(s.glottal_mix)x+=((scripture_glottal_read(scripture_glottal_banks[bank][scripture_glottal_row(p)],37,96)-x)*s.glottal_mix)>>8;
   if(d>-1)assert(x-old<150&&old-x<150);old=x;
  }
  cases++;
 }
 for(unsigned p=0;p<8;p++)for(unsigned ph=0;ph<SCRIPTURE_PHONEME_COUNT;ph++)for(unsigned pitch=0;pitch<5;pitch++){
  const uint32_t inc[]={0x00400000u,0x01000000u,0x04600000u,0x0a000000u,0x30000000u};
  ScripturePersonality q=scripture_personality_default;q.humanize=100;q.roughness=100;q.vibrato=100;q.throat=100;q.articulation=100;
  scripture_reset(&s);scripture_personality_set(&s,&q);scripture_prepare(&s,ph,p,100,100);
  for(unsigned k=0;k<4096;k++){int32_t y=scripture_tick_source(&s,inc[pitch],(int32_t)(k%32768)-16384);assert(y>=-30000&&y<=30000);}
  cases++;
 }
 /* After a voiced vowel, unvoiced closure injects zero new excitation,
    voiced closure retains a small periodic component. */
 const unsigned stops[]={15,17,20,22,28,32,23,16};
 for(unsigned i=0;i<8;i++){
  scripture_reset(&s);scripture_prepare(&s,0,0,60,50);
  for(unsigned k=0;k<2048;k++)scripture_tick(&s,0x00800000u);
  scripture_select(&s,stops[i],0);assert(s.stop_voiced==(i<4));unsigned nonzero=0;
  for(unsigned k=0;k<128;k++){scripture_tick(&s,0x00800000u);if(s.x1)nonzero++;}
  if(i<4)assert(nonzero>0);else assert(nonzero==0);cases++;
 }
 printf("PASS %u cases: 64 band edges, 1600 phoneme/profile/pitch extremes, 8 voiced/unvoiced closures\n",cases);return 0;
}
