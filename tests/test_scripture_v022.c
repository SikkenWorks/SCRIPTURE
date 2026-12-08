/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "scripture_voice.h"
int main(void){
 assert(scripture_creak_window(0)==0&&scripture_creak_window(UINT32_MAX)==0);
 int32_t prev=0;
 for(unsigned i=0;i<65536;i++){int32_t v=scripture_creak_window(i<<16);assert(v>=0&&v<=256&&v-prev<=1&&prev-v<=1);prev=v;}
 assert(scripture_air_color(4,8000,2000,12000)<8000);
 assert(scripture_air_color(5,8000,2000,12000)>8000);
 const uint32_t increments[]={0x00400000u,0x01600000u,0x08000000u,0x30000000u};
 unsigned count=0;
 for(unsigned p=0;p<8;p++)for(unsigned ph=0;ph<40;ph++)for(unsigned k=0;k<4;k++)for(unsigned route=0;route<2;route++){
  ScriptureVoice v;scripture_reset(&v);
  ScripturePersonality q=scripture_personality_default;q.roughness=100;q.humanize=100;q.articulation=100;q.cxs_source=route;
  scripture_personality_set(&v,&q);scripture_prepare(&v,ph,p,100,100);
  for(unsigned j=0;j<2048;j++){
   if(j==512){q.articulation=0;scripture_personality_set(&v,&q);}
   if(j==1024){q.roughness=0;scripture_personality_set(&v,&q);scripture_prepare(&v,(ph+1)%40,p,0,50);}
   int32_t y=scripture_tick_source(&v,increments[k],(int32_t)(j*31%32768)-16384);
   assert(y>=-30000&&y<=30000);
   if((v.clock&15u)==1u){int32_t ng=v.scaled_noise,dg=v.scaled_direct;scripture_noise_gains(&v);assert(ng==v.scaled_noise&&dg==v.scaled_direct);}
  }
  count++;
 }
 printf("PASS 65536 creak continuity checks, %u extreme dynamic vocal cases (5242880 samples), cached noise gains exact at control ticks\n",count);
 return 0;
}
