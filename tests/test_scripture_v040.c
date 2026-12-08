/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_word_store.h"
#include "scripture_text.h"
static void stable(ScriptureBand b){assert(b.r>0&&b.r<16384&&b.a>0&&b.a<16384+b.r&&b.b>0&&b.b<2048);}
static ScriptureScript sample_script(unsigned mode,unsigned first_boundary){
 ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode;sc.rate=100;sc.phone[0]=0;sc.phone[1]=2;sc.phone[2]=24;sc.duration[0]=12;sc.duration[1]=12;sc.duration[2]=10;sc.boundary[0]=first_boundary;sc.boundary[2]=SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END;return sc;
}
static uint32_t render(unsigned mode,unsigned p,unsigned xfin,unsigned xfout,unsigned boundary){
 ScriptureScript sc=sample_script(mode,boundary);ScriptureVoice v;scripture_reset(&v);
 ScriptureWordSettings q=scripture_word_default;q.syll_in=xfin;q.syll_out=xfout;q.phone_xfade=17;q.word_xfade=33;
 scripture_word_configure(&v.word,q);scripture_script_prepare(&v,&sc,0,p,12,65);
 scripture_script_tick(&v,&sc,1);assert(v.script_pos==0&&v.script_active);uint16_t out=scripture_word_samples(boundary&SCRIPTURE_WORD_END?33:boundary&SCRIPTURE_SYLL_END?xfout:17);
 if(scripture_connected(v.script_mode))assert(v.anticipate_left==(v.script_total/2u<out?v.script_total/2u:out));
 if(mode==SCRIPTURE_SYLLABLE)assert(v.word.syllable_unit);else assert(!v.word.syllable_unit);
 uint8_t reached=0;uint32_t hash=2166136261u;unsigned frames=0;
 for(unsigned i=0;i<20000;i++){
  scripture_script_tick(&v,&sc,1);int32_t z=scripture_tick(&v,0x01600000u);z=scripture_word_apply(&v.word,z,!(i&15u),v.word_hold);
  assert(z>=-30000&&z<=30000);assert(v.word.gain>=0&&v.word.gain<=32768);for(unsigned j=0;j<3;j++)stable(v.current[j]);
  hash=(hash^(uint32_t)z)*16777619u;frames+=(z!=0);
  if(v.script_pos==1&&!reached){reached=1;
   if(boundary==SCRIPTURE_SYLL_END&&(scripture_connected(v.script_mode)||v.script_mode==SCRIPTURE_WORD)){assert(v.syllable_entry);assert(v.word_phone_shift==scripture_xfade_shift(xfin));if(scripture_connected(v.script_mode)&&p<SCRIPTURE_WHISPER)assert(v.gesture_samples==scripture_word_samples(xfin));}
   else assert(!v.syllable_entry);
  }
 }
 assert(frames>100u&&v.script_done);
 assert(reached==(mode!=SCRIPTURE_SYLLABLE&&mode!=SCRIPTURE_STEP&&!(mode==SCRIPTURE_WORD&&(boundary&SCRIPTURE_WORD_END))));
 if(mode==SCRIPTURE_SYLLABLE){scripture_script_tick(&v,&sc,0);scripture_script_tick(&v,&sc,1);assert(v.script_pos==1&&v.word.syllable_unit);}
 return hash;
}
int main(void){
 unsigned codec=0,rendered=0;
 for(unsigned a=0;a<=100;a++)for(unsigned b=0;b<=100;b++){
  struct etch_fx_settings f;etch_fx_defaults(&f);ScriptureWordSettings q=scripture_word_default;q.syll_in=a;q.syll_out=b;scripture_word_store(&f,q);ScriptureWordSettings r=scripture_word_load(&f);assert(!memcmp(&r,&q,sizeof q));
  assert(scripture_boundary_xfade(&q,0,0)==q.phone_xfade);assert(scripture_boundary_xfade(&q,3,1)==q.word_xfade);assert(scripture_boundary_xfade(&q,3,0)==q.word_xfade);assert(scripture_boundary_xfade(&q,1,1)==a);assert(scripture_boundary_xfade(&q,1,0)==b);codec++;
 }
 for(unsigned a=0;a<=100;a++){struct etch_fx_settings f;etch_fx_defaults(&f);ScriptureWordSettings q=scripture_word_default;q.phone_xfade=a;scripture_word_store(&f,q);f.rotary_drive=f.rotary_mix=0;ScriptureWordSettings r=scripture_word_load(&f);assert(r.syll_in==a&&r.syll_out==a&&r.phone_xfade==a&&r.word_xfade==q.word_xfade);}
 unsigned modes[]={SCRIPTURE_ONCE,SCRIPTURE_PHRASE,SCRIPTURE_SING,SCRIPTURE_WORD,SCRIPTURE_SYLLABLE};
 for(unsigned m=0;m<5;m++)for(unsigned p=0;p<8;p++){
  uint32_t fast=render(modes[m],p,0,0,1),slow=render(modes[m],p,80,80,1);assert(fast!=slow);rendered+=2;
  if(m<3){assert(render(modes[m],p,0,0,3)==render(modes[m],p,80,80,3));rendered+=2;}
 }
 ScriptureWordEnvelope w={0};ScriptureWordSettings q=scripture_word_default;q.attack=0;q.release=0;q.syll_in=80;q.syll_out=70;scripture_word_configure(&w,q);scripture_word_begin(&w,10000,0,0,0);w.syllable_unit=1;w.age=100;assert(scripture_word_level(&w,0)<2000);assert(scripture_word_release(&w)==scripture_word_samples(70));w.syllable_unit=0;assert(scripture_word_release(&w)==0&&scripture_word_level(&w,0)>30000);
 printf("PASS %u independent boundary/codec combinations; 101 legacy migrations; %u rendered boundary/mode/profile cases; independent syllable envelope\n",codec,rendered);return 0;
}
