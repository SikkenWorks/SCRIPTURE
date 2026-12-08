/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "scripture_voice.h"
#include "scripture_text.h"
int main(void){
 ScriptureScript s={0};assert(scripture_compile("HELLO WORLD",&s)==0);
 for(unsigned j=0;j<SCRIPTURE_STEPS;j++){uint8_t p=scripture_stress_index(&s,j);if(p<SCRIPTURE_STEPS)assert(s.phone[p]<15u);if(s.phone[j]>=SCRIPTURE_END||s.phone[j]==SCRIPTURE_SIL)assert(p==SCRIPTURE_STEPS);}
 assert(scripture_stress_index(&s,0)==1); assert(scripture_stress_index(&s,255)==SCRIPTURE_STEPS);
 ScriptureVoice a,b;ScripturePersonality q=scripture_personality_default; q.cxs_source=1;
 scripture_reset(&a);scripture_reset(&b);scripture_personality_set(&a,&q);q.roughness=100;scripture_personality_set(&b,&q);scripture_prepare(&a,0,1,20,50);scripture_prepare(&b,0,1,20,50);
 unsigned diff=0;uint32_t phase=0;for(unsigned i=0;i<20000;i++){phase+=0x01600000;int32_t c=(int32_t)(phase>>16)-32768;int32_t x=scripture_tick_source(&a,0x01600000,c),y=scripture_tick_source(&b,0x01600000,c);assert(x>=-30000&&x<=30000&&y>=-30000&&y<=30000);if(i>128&&x!=y)diff++;}assert(diff>1000);puts("PASS syllable stress bounds, HELLO onset mapping, VOCAL CXS roughness difference and bounded output");
 return 0;
}
