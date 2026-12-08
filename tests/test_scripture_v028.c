/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
static void boundary(unsigned mode,int pause){
 ScriptureScript sc={0};ScriptureVoice v;memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode;sc.rate=100;sc.phone[0]=0;sc.duration[0]=12;sc.boundary[0]=3;sc.stress[0]=2;sc.phone[1]=pause?SCRIPTURE_SIL:24;sc.duration[1]=8;sc.phone[2]=3;sc.duration[2]=12;sc.boundary[2]=3;
 scripture_reset(&v);scripture_script_prepare(&v,&sc,0,0,0,50);int anticipated=0;
 for(unsigned i=0;i<5292;i++){scripture_script_tick(&v,&sc,1);scripture_tick(&v,0x01600000u);if(v.anticipating)anticipated=1;}
 assert(anticipated==((mode==SCRIPTURE_PHRASE||mode==SCRIPTURE_SING||mode==SCRIPTURE_ONCE||mode==SCRIPTURE_LOOP)&&!pause));
 assert(v.script_left==0);if(scripture_connected(v.script_mode)){assert(v.connected_stress_q8>0);scripture_script_tick(&v,&sc,1);int32_t old=v.connected_stress_q8;scripture_tick(&v,0x01600000u);assert(v.connected_stress_q8<=old&&v.connected_stress_q8>0);}
}
int main(void){
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++){boundary(mode,0);boundary(mode,1);}
 ScriptureScript sc={0};assert(scripture_compile("GET THE MOTHERLODE",&sc)==0);unsigned n=0;while(sc.phone[n]<SCRIPTURE_END)n++;assert(n==12);assert(sc.phone[5]==25&&sc.phone[7]==18&&sc.phone[10]==3);
 unsigned cases=0;
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned rate=50;rate<=200;rate+=50)for(unsigned p=0;p<8;p++)for(unsigned sus=0;sus<3;sus++){
  ScriptureVoice v;scripture_reset(&v);sc.mode=mode;sc.rate=rate;sc.sustain=sus;scripture_script_prepare(&v,&sc,0,p,35,65);uint32_t prev=v.phase;
  for(unsigned i=0;i<30000;i++){scripture_script_tick(&v,&sc,i<25000);int32_t sample=scripture_tick(&v,0x01800000u);assert(sample>=-30000&&sample<=30000);if(i)assert(v.phase-prev>0x01400000u&&v.phase-prev<0x01c00000u);prev=v.phase;assert(v.connected_stress_q8>=0&&v.connected_stress_q8<=512);if(mode==SCRIPTURE_SING)assert(v.prosody_goal==0&&v.prosody==0);}
  cases++;
 }
 printf("PASS %u mode/rate/profile/sustain combinations; word-boundary coarticulation, explicit pauses, stress slew, phase continuity and MOTHERLODE dictionary\n",cases);
}
