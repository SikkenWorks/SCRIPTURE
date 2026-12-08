/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static void pair(unsigned mode,unsigned profile,unsigned from,unsigned to,unsigned rate){
 ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode;sc.rate=rate;sc.phone[0]=from;sc.phone[1]=to;sc.duration[0]=sc.duration[1]=12;sc.boundary[1]=3;
 ScriptureVoice v;scripture_reset(&v);scripture_script_prepare(&v,&sc,0,profile,35,65);
 unsigned seen=0;uint8_t connected=scripture_connected(v.script_mode),natural=connected&&profile<SCRIPTURE_WHISPER;
 for(unsigned i=0;i<24000;i++){
  scripture_script_tick(&v,&sc,1);if(v.script_done)break;
  if(v.script_pos==0&&v.anticipating){assert(v.target_phone==to);assert(v.tract_blend==(natural?scripture_connected_blend(from,to):2));seen=1;}
  if(v.script_pos==1&&v.phone_age==0&&natural&&to<15&&from>=15&&!scripture_sonorant(from))assert(v.tract_shift==5);
  int32_t x=scripture_tick(&v,0x01600000u+(i%3)*0x00800000u);assert(x>=-30000&&x<=30000);
  for(unsigned j=0;j<3;j++){assert(v.current[j].r>0&&v.current[j].r<16384);assert(v.current[j].a>0&&v.current[j].a<16384+v.current[j].r);}
 }
 assert(seen);
}
int main(void){
 unsigned colors=0, pairs=0;
 const unsigned phones[]={19,34,18,33,31,38,16,22,20,23};
 for(unsigned p=0;p<8;p++)for(unsigned i=0;i<10;i++){
  unsigned ph=phones[i];ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;scripture_prepare(&v,ph,p,35,65);
  assert(v.noise_shape==(p<6?10+i/2:scripture_noise_shape(ph)));
  for(unsigned n=0;n<256;n++)scripture_tick(&v,0x01600000u);
  v.script_mode=SCRIPTURE_WORD;scripture_prepare(&v,ph,p,35,65);assert(v.noise_shape==scripture_noise_shape(ph));assert(v.noise_shape_left==((p<6&&scripture_dental(ph))?128u:0u));
  v.script_mode=SCRIPTURE_PHRASE;scripture_prepare(&v,ph,p,35,65);assert(v.noise_shape==(p<6?10+i/2:scripture_noise_shape(ph)));colors++;
 }
 const unsigned from[]={0,0,0,24,25,29,30,19,32},to[]={30,32,24,0,0,0,0,0,0};
 for(unsigned m=0;m<2;m++)for(unsigned p=0;p<8;p++)for(unsigned rate=50;rate<=200;rate+=50)for(unsigned j=0;j<9;j++){pair(m?SCRIPTURE_SING:SCRIPTURE_PHRASE,p,from[j],to[j],rate);pairs++;}
 printf("PASS %u consonant color/mode cases, %u connected trajectory cases\n",colors,pairs);
 return 0;
}
