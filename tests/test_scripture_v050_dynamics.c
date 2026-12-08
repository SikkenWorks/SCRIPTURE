/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static unsigned count=0;static unsigned long long frames=0;
#ifndef LEGACY
static void direct(void){
 for(unsigned profile=0;profile<8;profile++)for(unsigned singing=0;singing<2;singing++)for(unsigned h=0;h<=100;h+=20)for(unsigned hold=0;hold<3;hold++)for(unsigned total=768;total<=6144;total+=768){
 ScriptureVoice s={0};s.profile=profile;s.singing=singing;s.personality.humanize=h;s.humanize_q8=h*256;s.script_pos=1;s.hold_pos=hold==1?1:255;s.word_hold=hold==2;s.script_total=total;
 int32_t prev=0;for(unsigned left=0;left<=total;left+=16){s.script_left=left;int32_t g=scripture_spoken_stress(&s,512);assert(g>=256&&g<=512&&g>=prev);prev=g;if(!h||singing||profile>=SCRIPTURE_WHISPER||hold)assert(g==512);if(left==0&&!singing&&profile<SCRIPTURE_WHISPER&&!hold)assert(g==512-(512*h/200));}assert(prev==512);
 for(unsigned age=0;age<=total;age+=16){unsigned tail=total-age;unsigned edge=scripture_pause_edge(&s,age,tail);assert(edge<=512);if(!age||!tail)assert(!edge);unsigned legacy=age<tail?age:tail;if(legacy>512)legacy=512;if(!h||singing||profile>=SCRIPTURE_WHISPER)assert(edge==legacy);}
 count++;
 }
}
#endif
static void render(unsigned profile,unsigned mode,unsigned depth,unsigned source,unsigned pause,unsigned stress){
 ScriptureVoice s;ScriptureScript sc={0};scripture_reset(&s);memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode;sc.rate=100;sc.phone[0]=2;sc.duration[0]=12;sc.stress[0]=stress;sc.phone[1]=SCRIPTURE_SIL;sc.duration[1]=pause;sc.phone[2]=4;sc.duration[2]=12;sc.stress[2]=stress;sc.boundary[2]=3;
 ScripturePersonality pers=scripture_personality_default;pers.humanize=depth;scripture_personality_set(&s,&pers);scripture_word_configure(&s.word,scripture_word_default);scripture_script_prepare(&s,&sc,0,profile,20,65);s.cxs_source_target=source;
 unsigned breath=0,maxbreath=0;int32_t stressmin=512,stressmax=0;
 for(unsigned i=0;i<22000;i++){scripture_script_tick(&s,&sc,i<18000);int32_t out=scripture_tick_source(&s,0x01600000u,(int32_t)(frames%64u)*512-16384);assert(out>=-30000&&out<=30000);assert(s.connected_stress_q8>=0&&s.connected_stress_q8<=512);assert(s.pause_breath_gain<=64);if(s.pause_breath_gain){assert(s.pause_breath&&s.script_active&&s.phone==SCRIPTURE_SIL);breath++;if(s.pause_breath_gain>maxbreath)maxbreath=s.pause_breath_gain;}if(s.script_pos==0&&s.script_active&&s.phone_age>1000&&s.phone==2){if(s.connected_stress_q8<stressmin)stressmin=s.connected_stress_q8;if(s.connected_stress_q8>stressmax)stressmax=s.connected_stress_q8;}frames++;}
 printf("%u,%u,%u,%u,%u,%u,%u,%u,%d,%d\n",profile,mode,depth,source,pause,stress,breath,maxbreath,stressmin,stressmax);
}
int main(void){
#ifndef LEGACY
 direct();
#endif
 for(unsigned p=0;p<8;p++)for(unsigned m=0;m<2;m++)for(unsigned h=0;h<=100;h+=50)for(unsigned src=0;src<=256;src+=256)for(unsigned pause=6;pause<=14;pause+=8)for(unsigned stress=1;stress<=2;stress++)render(p,m?SCRIPTURE_SING:SCRIPTURE_PHRASE,h,src,pause,stress);
 fprintf(stderr,"PASS %u direct policy combinations, %llu bounded samples\n",count,frames);return 0;
}
