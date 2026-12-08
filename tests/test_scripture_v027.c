/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
int main(void){
 unsigned cases=0;
 for(unsigned p=0;p<8;p++)for(unsigned rate=50;rate<=200;rate+=50)for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned sustain=0;sustain<=2;sustain++){
  ScriptureScript sc={0};ScriptureVoice v;assert(!scripture_compile("HELLO",&sc));assert(sc.phone[0]==21&&sc.phone[1]==0&&sc.phone[2]==24&&sc.phone[3]==3&&sc.phone[4]==SCRIPTURE_END);
  sc.mode=mode;sc.sustain=sustain;sc.rate=rate;scripture_reset(&v);scripture_script_prepare(&v,&sc,0,p,0,65);
  uint8_t prev=255;unsigned seen=0;uint32_t prev_phase=0;
  for(unsigned i=0;i<100000;i++){
   unsigned held=i<60000;scripture_script_tick(&v,&sc,held);
   if(v.script_active&&v.script_pos!=prev){prev=v.script_pos;
    if(v.phone==21){assert(v.target_direct_q8==0);assert(v.noise_shape==9);assert(v.target_voiced_q8==0);assert(v.target_phone==(mode==SCRIPTURE_STEP?21:0));seen|=1;}
    if(v.phone==3){assert(v.diph_at==v.script_total*2u/3u);seen|=2;}
   }
   int32_t x=scripture_tick(&v,0x00d00000u);assert(x>=-30000&&x<=30000);
   if(i){uint32_t diff=v.phase-prev_phase;assert(diff>0x00c00000u&&diff<0x00e00000u);}prev_phase=v.phase;
   if(v.phone==3&&v.diph_done){assert(v.target_phone==4&&v.tract_shift==6);seen|=4;}
   if(v.script_done&&!held)break;
  }
  assert(seen&1);if(mode==SCRIPTURE_ONCE||mode==SCRIPTURE_LOOP||mode==SCRIPTURE_PHRASE||mode==SCRIPTURE_SING)assert((seen&6)==6);cases++;
 }
 printf("PASS %u HELLO profile/rate/mode/sustain combinations, correct phones, soft HH, delayed OH, bounded pitch and PCM\n",cases);return 0;
}
