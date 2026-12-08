/* SPDX-License-Identifier: GPL-3.0-only */
#include <stdint.h>
#include <stdio.h>
#include "scripture_voice.h"
int main(void){
 const uint32_t pitches[]={0x00400000u,0x01000000u,0x01600000u,0x05000000u,0x0a000000u,0x14000000u,0x30000000u};
 for(unsigned p=0;p<8;p++)for(unsigned k=0;k<7;k++){
  ScriptureVoice v;scripture_reset(&v);ScripturePersonality q=scripture_personality_default;q.humanize=80;q.roughness=60;q.vibrato=70;scripture_personality_set(&v,&q);
  for(unsigned ph=0;ph<40;ph++){
   scripture_prepare(&v,ph,p,40,60);q.throat=(ph*7)%101;q.cxs_source=(ph%3==0);scripture_personality_set(&v,&q);
   for(unsigned i=0;i<4096;i++){int32_t sample=scripture_tick_source(&v,pitches[k]+(i<2048?0:i*4096u),(int32_t)((i*953u)&32767u)-16384);if(fwrite(&sample,4,1,stdout)!=1)return 1;}
  }
 }
 return 0;
}
