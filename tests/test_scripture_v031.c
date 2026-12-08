/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "scripture_voice.h"
int main(void){
 unsigned cases=0,transitions=0;
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned profile=0;profile<8;profile++)for(unsigned from=0;from<SCRIPTURE_SIL;from++)for(unsigned to=0;to<SCRIPTURE_SIL;to++){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:mode;
  scripture_prepare(&v,from,profile,55,65);v.personality.roughness=100;v.personality.articulation=100;
  for(unsigned i=0;i<64;i++)scripture_tick(&v,0x01600000u);
  unsigned old=v.noise_shape;unsigned expected=from!=to&&scripture_color_crossfade(v.script_mode,profile,old,scripture_noise_shape_mode(to,v.script_mode,profile))&&(v.scaled_noise||v.scaled_direct);
  scripture_select(&v,to,profile);
  assert(v.noise_shape_left==(expected?128:0));
  if(expected){assert(v.noise_shape_from==old);transitions++;}
  for(unsigned i=0;i<128;i++){int32_t x=scripture_tick(&v,0x01600000u+(i%3)*0x00800000u);assert(x>=-30000&&x<=30000);assert(v.noise_shape_left==(expected?127-i:0));}
  cases++;
 }
 printf("PASS %u phone transition cases, %u active frication crossfades\n",cases,transitions);
 ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;scripture_prepare(&v,30,0,55,65);scripture_select(&v,0,0);assert(v.noise_shape_left==128);scripture_note_reset(&v);assert(!v.noise_shape_left);
 puts("PASS note reset cancels pending frication transition");
 return 0;
}
