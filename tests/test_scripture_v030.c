/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
static void stable(const ScriptureBand *b){assert(b->r>0&&b->r<16384);assert(b->a>0&&b->a<16384+b->r);assert(b->b>0&&b->b<2048);}
int main(void){
 unsigned cases=0;
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned voice=0;voice<8;voice++)for(unsigned phone=0;phone<15;phone++)for(unsigned throat=0;throat<=100;throat+=25){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:mode;
  v.personality.throat=throat;scripture_prepare(&v,phone,voice,35,65);
  for(unsigned j=0;j<3;j++){stable(&v.target[j]);if(!scripture_connected(v.script_mode)||voice>=SCRIPTURE_WHISPER){ScriptureStoredBand stored=scripture_base_band(scripture_tract(voice),phone,j);const ScriptureStoredBand *b=&stored;assert(v.target[j].r==b->r&&v.target[j].b==b->b);}}
  for(unsigned i=0;i<1024;i++){int32_t x=scripture_tick(&v,0x01000000u+(i%3)*0x00800000u);assert(x>=-30000&&x<=30000);for(unsigned j=0;j<3;j++)stable(&v.current[j]);}
  cases++;
 }
 printf("PASS %u mode/profile/vowel/throat scenarios\n",cases);
 unsigned glides=0;
 for(unsigned mode=0;mode<2;mode++)for(unsigned p=0;p<6;p++)for(unsigned phone=0;phone<15;phone++)if(scripture_articulation[phone].kind==3)for(unsigned rate=50;rate<=200;rate+=50){
  ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode?SCRIPTURE_SING:SCRIPTURE_PHRASE;sc.rate=rate;sc.phone[0]=phone;sc.duration[0]=20;sc.phone[1]=24;sc.duration[1]=8;sc.boundary[1]=3;
  ScriptureVoice v;scripture_reset(&v);scripture_script_prepare(&v,&sc,0,p,35,65);unsigned first=0,last=0;
  for(unsigned i=0;i<20000;i++){scripture_script_tick(&v,&sc,1);int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);if(v.script_pos!=0||!v.script_active)break;
   if(v.diph_done==1&&!first){first=i;assert(v.tract_blend==1);ScripturePersonality q=v.personality;q.throat=80;scripture_personality_set(&v,&q);assert(v.tract_blend==1&&v.tract_origin==phone);}
   if(v.diph_done==2&&!last){last=i;assert(v.tract_blend==(phone==3?2:4));}
   for(unsigned j=0;j<3;j++)stable(&v.current[j]);
  }
  assert(first&&last&&first<last);glides++;
 }
 printf("PASS %u two-stage diphthong scenarios including live THROAT changes\n",glides);
 ScriptureVoice v;ScriptureScript sc={0};scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;scripture_prepare(&v,0,0,35,65);assert(v.target[1].a==scripture_connected_targets[0][0][1].a);sc.mode=SCRIPTURE_MANUAL;scripture_script_prepare(&v,&sc,0,0,35,65);assert(v.target[1].a==scripture_base_band(0,0,1).a);puts("PASS connected to manual same-phone target refresh");
}
