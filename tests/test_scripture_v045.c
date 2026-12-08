/* SPDX-License-Identifier: GPL-3.0-only. Excitation recovery, independent of tract crossfades. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static void tick(ScriptureVoice *v,unsigned source,unsigned i){
 int32_t x=scripture_tick_source(v,0x01600000u,(int32_t)(i%64u)*512-16384);
 assert(x>=-30000&&x<=30000);assert(v->cxs_source_mix==source||i<128u);
 assert(v->voiced_q8>=0&&v->voiced_q8<=65280);
 for(unsigned j=0;j<3;j++){assert(v->current[j].r>0&&v->current[j].r<16384);assert(v->current[j].a<16384+v->current[j].r);}
}
int main(void){
 unsigned cases=0,frames=0,max_recovery=0,max_tail=0,max_release=0;
 const unsigned phones[]={19,21,30,31,33};
 const unsigned next[]={0,2,3,24,25,26,29,35,36};
 for(unsigned p=0;p<6;p++)for(unsigned singing=0;singing<2;singing++)for(unsigned source=0;source<=256;source+=128)for(unsigned xf=0;xf<=100;xf+=25)for(unsigned f=0;f<5;f++)for(unsigned j=0;j<9;j++){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;v.singing=singing;
  ScriptureWordSettings w=scripture_word_default;w.phone_xfade=xf;w.word_xfade=xf;scripture_word_configure(&v.word,w);
  v.word_phone_shift=scripture_xfade_shift(xf);v.cxs_source_target=source;
  scripture_prepare(&v,phones[f],p,20,65);
  for(unsigned i=0;i<256;i++)tick(&v,source,i);
  assert(v.voiced_q8==0);int32_t noise=v.noise_q8,direct=v.direct_q8;
  scripture_select(&v,next[j],p);
  uint32_t phase=v.phase;
  unsigned recovery=0,tail=0;
  for(unsigned i=0;i<1024;i++){
   tick(&v,source,256+i);if(!recovery&&v.voiced_q8>=v.target_voiced_q8-v.target_voiced_q8/8)recovery=i+1;
   if(!tail&&v.noise_q8<=noise/8+1&&v.direct_q8<=direct/8+1)tail=i+1;
  }
  assert(v.phase!=phase);assert(recovery&&recovery<=560);assert(tail&&tail<=300);if(recovery>max_recovery)max_recovery=recovery;if(tail>max_tail)max_tail=tail;
  scripture_select(&v,phones[f],p);unsigned release=0;
  for(unsigned i=0;i<1024;i++){tick(&v,source,1280+i);if(!release&&v.voiced_q8<=v.target_voiced_q8+8160)release=i+1;}
  assert(release&&release<=560);if(release>max_release)max_release=release;cases++;frames+=2304;
 }
 printf("PASS %u excitation transition cases, %u rendered samples; worst 87.5%% voice recovery %u samples, 87.5%% noise-tail reduction %u samples, voice release %u samples\n",cases,frames,max_recovery,max_tail,max_release);
 return 0;
}
