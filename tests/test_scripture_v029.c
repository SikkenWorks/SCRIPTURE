/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
int main(void){
 ScriptureScript sc={0}; unsigned cases=0;
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned phone=0;phone<40;phone++)for(unsigned stress=0;stress<3;stress++)for(unsigned d=3;d<=100;d++){
  memset(&sc,0,sizeof(sc));memset(sc.phone,SCRIPTURE_END,sizeof(sc.phone));sc.phone[0]=phone;sc.phone[1]=0;sc.duration[0]=d;sc.stress[0]=stress;
  unsigned real_mode=mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:mode;
  unsigned eff=scripture_connected_duration(&sc,0,real_mode,mode==SCRIPTURE_SING);
  assert(eff>=3&&eff<=100);
  if(!scripture_connected(real_mode)||phone==SCRIPTURE_SIL||d!=scripture_default_duration(phone,stress)||(mode==SCRIPTURE_SING&&phone<15))assert(eff==d);
  sc.phone[1]=SCRIPTURE_END;assert(scripture_connected_duration(&sc,0,real_mode,mode==SCRIPTURE_SING)==d);cases++;
 }
 assert(scripture_compile("GET THE MOTHERLODE",&sc)==0);unsigned orig=0,speech=0,song=0;
 for(unsigned i=0;sc.phone[i]<SCRIPTURE_END;i++){orig+=sc.duration[i];speech+=scripture_connected_duration(&sc,i,SCRIPTURE_PHRASE,0);song+=scripture_connected_duration(&sc,i,SCRIPTURE_PHRASE,1);}
 assert(speech<song&&song<orig);printf("PASS %u timing cases; MOTHERLODE timing %u -> %u ms speech, %u ms sung\n",cases,orig*10,speech*10,song*10);
 for(unsigned p=0;p<8;p++)for(unsigned ph=0;ph<40;ph++){
  int32_t g=scripture_phone_gain(ph,p,SCRIPTURE_PHRASE),base=scripture_phone_gain(ph,p,SCRIPTURE_WORD);
  assert(g>=0&&g<=288);if(p>=SCRIPTURE_WHISPER||ph==SCRIPTURE_SIL)assert(g==base);
  if(ph==30||ph==37){if(p<SCRIPTURE_WHISPER)assert(g<base);}
  ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;scripture_prepare(&v,ph,p,50,50);
  for(unsigned i=0;i<8192;i++){int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);}
  assert(v.voice_gain_q8==g);
 }
 puts("PASS 320 gain/phone/profile cases and bounded output");
}
