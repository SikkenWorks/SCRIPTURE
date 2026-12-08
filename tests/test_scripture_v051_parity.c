/* SPDX-License-Identifier: GPL-3.0-only. Exact V0.50 PCM regression and arithmetic. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
#include "rupture_shape.h"
static uint64_t frames;
static uint32_t rng=0x519ace42u;
static uint32_t random32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
#ifndef LEGACY
/* Exact baseline arithmetic, including 64-bit intermediates. */
static int32_t ref_clamp(int64_t x){return x>32767?32767:x< -32767?-32767:(int32_t)x;}
static int32_t ref_shape(int32_t *low,int32_t x,unsigned w,unsigned b,unsigned p,unsigned cyc){
 *low+=(x-*low)/32;
 if(w)x=ref_clamp((*low*(256+(int32_t)w*2)+(x-*low)*(256-(int32_t)w))>>8);
 if(b){int64_t v=x;x=ref_clamp(v+((v*(32767-((v*v)>>15))*b)>>22));}
 if(p){x=ref_clamp((*low*(256-(int32_t)p*2)+(x-*low)*(256+(int32_t)p))>>8);if(cyc<8)x=ref_clamp((int64_t)x+(((int64_t)x*p*(8-cyc))>>12));}
 return x;
}
static void combined_exact(void){
 uint32_t saved=rng;int32_t a=0,b=0;
 for(unsigned i=0;i<2000000u;i++){
  uint32_t r=random32();int32_t x=(int32_t)(random32()&65535u)-32768;
  unsigned w=r&255u,bi=(r>>8)&255u,p=(r>>16)&255u,cyc=r>>28;
  if(i%257u==0)a=b=(int32_t)(random32()&65535u)-32768;
  int32_t y=rupture_shape_sample(&a,x,w,bi,p,cyc),z=ref_shape(&b,x,w,bi,p,cyc);assert(a==b&&y==z);
 }
 rng=saved;fprintf(stderr,"PASS 2,000,000 combined CXS shape combinations\n");
}
static void bite_exact(void){
 for(int32_t x=-32768;x<=32767;x++)for(unsigned bite=0;bite<=255;bite++){
  int64_t v=x, square=(v*v)>>15;
  int32_t expected=bite?ref_clamp(v+((v*(32767-square)*bite)>>22)):x;
  int32_t low=0;assert(rupture_shape_sample(&low,x,0,bite,0,9)==expected);
 }
 fprintf(stderr,"PASS 16,777,216 signed-input/BITE combinations\n");
}
#endif
static void render(unsigned profile,unsigned mode,unsigned human,unsigned source,unsigned shape){
 ScriptureVoice s;ScriptureScript sc;memset(&s,0,sizeof s);scripture_reset(&s);
 assert(scripture_compile("WE ARE NOT ALONE. SIX BRIGHT STARS!",&sc)<=1);
 sc.mode=mode;sc.rate=shape?200:75;sc.loop=1;sc.sustain=shape?SCRIPTURE_SUSTAIN_HOLD:SCRIPTURE_SUSTAIN_FINISH;
 ScripturePersonality pers=scripture_personality_default;pers.humanize=human;pers.roughness=shape?100:0;pers.articulation=shape?100:20;
 scripture_personality_set(&s,&pers);ScriptureWordSettings w=scripture_word_default;w.enabled=(shape==1);w.sib_level=shape?100:30;scripture_word_configure(&s.word,w);
 scripture_script_prepare(&s,&sc,shape?30:2,profile,shape?90:15,shape?100:20);s.cxs_source_target=source;
 int16_t block[256];unsigned used=0;int32_t low=0;
 for(unsigned i=0;i<32768;i++){
  if(i==10000)s.cxs_source_target=256u-source;
  if(i==16000){pers.humanize=100-human;scripture_personality_set(&s,&pers);}
  uint32_t inc=0x00100000u+(i%6000u)*0x10000u;uint8_t held=(i<12000u||(i>=14000u&&i<27000u));
  int32_t cxs=(int32_t)(random32()&65535u)-32768;
  cxs=rupture_shape_sample(&low,cxs,shape?100:0,shape?100:0,shape?100:0,i/512u);
  scripture_script_tick(&s,&sc,held);int32_t out=scripture_tick_source(&s,inc,cxs);assert(out>=-30000&&out<=30000);
  block[used++]=(int16_t)out;frames++;
  if(used==256){assert(fwrite(block,sizeof block,1,stdout)==1);used=0;}
 }
 assert(used==0);
}
int main(void){
#ifndef LEGACY
 bite_exact();combined_exact();
#endif
 for(unsigned p=0;p<8;p++)for(unsigned m=0;m<8;m++)for(unsigned h=0;h<=100;h+=50)for(unsigned src=0;src<=256;src+=128)for(unsigned shape=0;shape<2;shape++)render(p,m,h,src,shape);
 fprintf(stderr,"PASS 1152 scenarios, %llu samples\n",(unsigned long long)frames);return 0;
}
