/* SPDX-License-Identifier: GPL-3.0-only. Compare direct native voice kernel. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
/* 8192 samples
 * after 4096 warmup. Paired seeds isolate uncorrelated frication on DH.
 * Humanize, breath and vibrato disabled for the steady-state measurement. */
int main(void){
 for(unsigned mode=0;mode<2;mode++)for(unsigned profile=0;profile<8;profile++)for(unsigned phone=0;phone<3;phone++)for(unsigned pitch=0;pitch<3;pitch++)for(unsigned seed=0;seed<2;seed++){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=mode?SCRIPTURE_PHRASE:SCRIPTURE_MANUAL;
  ScripturePersonality q=scripture_personality_default;q.humanize=q.vibrato=q.roughness=0;scripture_personality_set(&v,&q);
  scripture_prepare(&v,phone==0?33u:phone==1?18u:30u,profile,0,65);v.noise=seed?0x12345678u:0x9e3779b9u;
  for(unsigned i=0;i<12288;i++){int16_t x=(int16_t)scripture_tick(&v,12740058u<<pitch);if(i>=4096)assert(fwrite(&x,sizeof x,1,stdout)==1);}
 }
 return 0;
}
