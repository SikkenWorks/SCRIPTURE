/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
int main(void){
 unsigned count=0;
 for(unsigned p=0;p<8;p++)for(unsigned vowel=0;vowel<15;vowel++)for(unsigned rate=50;rate<=200;rate+=50)for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned boundary=0;boundary<4;boundary++){
  ScriptureVoice v;scripture_reset(&v);ScriptureScript s={0};memset(s.phone,SCRIPTURE_END,sizeof s.phone);
  s.mode=mode;s.rate=rate;s.phone[0]=21;s.phone[1]=vowel;s.duration[0]=8;s.duration[1]=10;s.boundary[0]=boundary;s.boundary[1]=SCRIPTURE_WORD_END;
  scripture_script_prepare(&v,&s,21,p,40,50);
  scripture_script_tick(&v,&s,1);
  int expected=mode!=SCRIPTURE_STEP&&!(boundary&SCRIPTURE_WORD_END)&&!(mode==SCRIPTURE_SYLLABLE&&(boundary&SCRIPTURE_SYLL_END));
  assert(v.phone==21&&v.script_pos==0&&v.target_voiced_q8==0);
  assert(v.target_phone==(expected?vowel:21));assert(v.anticipating==expected);
  assert(v.script_total==8u*44100u/rate);assert(v.script_left==v.script_total-1);
  for(unsigned j=0;j<128;j++){int32_t y=scripture_tick(&v,0x01600000u);assert(y>=-30000&&y<=30000);scripture_script_tick(&v,&s,1);}
  count++;
 }
 printf("PASS %u HH-to-vowel contexts, group boundaries, duration and bounded output\n",count);return 0;
}
