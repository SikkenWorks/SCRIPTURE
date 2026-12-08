/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include "scripture_voice.h"
int main(void){for(unsigned profile=0;profile<6;profile++)for(unsigned pitch=0;pitch<3;pitch++)for(unsigned j=0;j<5;j++){
 unsigned phones[]={30,31,37,38,2};ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;
 ScripturePersonality q=scripture_personality_default;q.humanize=q.vibrato=q.roughness=0;scripture_personality_set(&v,&q);ScriptureWordSettings w=scripture_word_default;w.enabled=0;scripture_word_configure(&v.word,w);scripture_prepare(&v,phones[j],profile,0,65);
 for(unsigned i=0;i<12288;i++){int16_t x=(int16_t)scripture_tick(&v,12740058u<<pitch);if(i>=4096)assert(fwrite(&x,sizeof x,1,stdout)==1);}
 }return 0;}
