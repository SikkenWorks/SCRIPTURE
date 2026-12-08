/* SPDX-License-Identifier: GPL-3.0-only. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static void stable(const ScriptureVoice *v){
 assert(v->flow_level_gain>=112&&v->flow_level_gain<=144);
 assert(v->flow_level_count<=16);
 assert(v->flow_pressure_q7>=230u*128&&v->flow_pressure_q7<=270u*128);
 assert(v->flow_level_fast>=0&&v->flow_level_ref>=0);
 assert(v->prosody>=-1800&&v->prosody<=1800);
 for(unsigned j=0;j<3;j++){assert(v->current[j].a>0&&v->current[j].a<16384+v->current[j].r);assert(v->current[j].r>0&&v->current[j].r<16384);}
}
int main(void){
 unsigned contours=0,live=0,level=0;
 /* Explicit clause and lexical boundaries: punctuation goals persist through
  * the next consonant, reset at silence, and never steer sung notes. */
 for(unsigned profile=0;profile<6;profile++)for(unsigned singing=0;singing<2;singing++)for(unsigned punct=0;punct<3;punct++){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;v.singing=singing;v.profile=profile;
  ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);uint8_t seq[]={0,25,1,37,2,24,39,3,29};memcpy(sc.phone,seq,sizeof seq);sc.boundary[1]=sc.boundary[3]=sc.boundary[5]=3;sc.stress[0]=2;sc.stress[2]=1;sc.stress[6]=punct;
  for(unsigned j=0;j<sizeof seq;j++){
   v.stress=sc.stress[j];int16_t goal=v.prosody_goal;scripture_flow_phone(&v,&sc,j);
   if(j<6){assert(v.flow_nuclei==3&&v.flow_seen==j/2+1&&v.flow_valid);if(j&1)assert(goal==v.prosody_goal);}
   if(j==4)assert(v.prosody_goal==(singing?0:punct==2?1800:punct==1?-1600:-1100));
   if(j==6)assert(!v.flow_valid&&!v.prosody_goal&&v.flow_pressure_goal==32768);
   if(j>=7)assert(v.flow_nuclei==1&&v.flow_seen==1&&v.flow_valid);
  }contours++;
 }
 /* Synthetic level changes, bounds, silence exclusion, no sample-rate
  * division. Correction must respond to a sustained louder/softer source. */
 for(unsigned initial=500;initial<=2500;initial+=500)for(unsigned change=0;change<2;change++){
  ScriptureVoice v;scripture_reset(&v);
  for(unsigned i=0;i<1200;i++){
   unsigned x=i<300?initial:change?initial*3:initial/3;
   v.flow_level_count=16;v.flow_level_sum=16*x;v.clock=(uint8_t)(i*16u+1u);int32_t g=scripture_flow_level(&v,256);
   assert(g>=224&&g<=288);assert(!v.flow_level_count&&!v.flow_level_sum);assert(v.flow_level_gain>=112&&v.flow_level_gain<=144);
  }
  assert(change?v.flow_level_gain<128:v.flow_level_gain>128);
  uint8_t prev=v.flow_level_gain;for(unsigned i=0;i<50;i++)scripture_flow_level(&v,256);assert(v.flow_level_gain==prev);
  scripture_flow_level_reset(&v);assert(v.flow_level_gain==128&&!v.flow_level_ticks);level++;
 }
 for(unsigned profile=0;profile<8;profile++)for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned rate=50;rate<=200;rate+=50)for(unsigned source=0;source<3;source++)for(unsigned hum=0;hum<=100;hum+=50){
  ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);uint8_t seq[]={0,34,2,18,3,37,39,1,38,4};memcpy(sc.phone,seq,sizeof seq);sc.mode=mode;sc.rate=rate;sc.boundary[3]=sc.boundary[5]=sc.boundary[9]=3;sc.stress[0]=2;sc.stress[6]=2;for(unsigned i=0;i<sizeof seq;i++)sc.duration[i]=3;
  ScriptureVoice v;scripture_reset(&v);ScripturePersonality q=scripture_personality_default;q.humanize=hum;scripture_personality_set(&v,&q);scripture_word_configure(&v.word,scripture_word_default);scripture_script_prepare(&v,&sc,0,profile,25,65);v.cxs_source_target=source*128u;
  unsigned samples=10u*3u*44100u/rate+512u;for(unsigned i=0;i<samples;i++){
   scripture_script_tick(&v,&sc,1);int32_t x=scripture_tick_source(&v,6370029u<<((i>>10)&3u),(i&31u)*512-8192);assert(x>=-30000&&x<=30000);stable(&v);
   if(mode==SCRIPTURE_SING)assert(!v.prosody_goal);
   if(mode!=SCRIPTURE_SING||source||profile>=6)assert(v.flow_level_gain==128);
   if(v.script_active&&v.phone==18u&&profile!=SCRIPTURE_WHISPER)assert(v.target_voiced_q8==175*256);
   if(v.script_active&&profile<6&&scripture_connected(v.script_mode)&&scripture_voiced_fricative(v.phone))assert(v.target_voiced_q8==(scripture_articulation[v.phone].voiced+(255-scripture_articulation[v.phone].voiced)/4)*256);
   if(v.script_done)break;
  }
  scripture_note_reset(&v);assert(v.flow_level_gain==128&&!v.flow_valid);live++;
 }
 printf("PASS %u clause contours, %u bounded synthetic singing level tests, %u live mode/profile/rate/source/humanize combinations; state %zu B\n",contours,level,live,sizeof(ScriptureVoice));return 0;
}
