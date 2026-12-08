/* Compile once against V0.11 and again against V0.12; compare stdout.
 * Includes every phone, all eight profiles, both excitations and three pitches. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "scripture_voice.h"
int main(void){
 uint64_t hash=1469598103934665603ull;unsigned cases=0;
 for(unsigned p=0;p<8;p++)for(unsigned ph=0;ph<40;ph++)for(unsigned k=0;k<3;k++)for(unsigned source=0;source<2;source++){
  ScriptureVoice v;scripture_reset(&v);ScripturePersonality q=scripture_personality_default;q.cxs_source=source;scripture_personality_set(&v,&q);scripture_prepare(&v,ph,p,50,50);
  uint32_t inc=0x00400000u<<(k*2),phase=0;
  for(unsigned i=0;i<2048;i++){
   phase+=inc;if(i==1024){q.articulation=100;q.roughness=70;scripture_personality_set(&v,&q);}
   int32_t y=scripture_tick_source(&v,inc,(int32_t)(phase>>16)-32768);assert(y>=-30000&&y<=30000);hash=(hash^(uint32_t)y)*1099511628211ull;
  }cases++;
 }
 printf("%u cases, %u samples, FNV64 %016llx\n",cases,cases*2048u,(unsigned long long)hash);return 0;
}
