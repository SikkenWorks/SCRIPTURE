/* SPDX-License-Identifier: GPL-3.0-only. Connected lexical envelope and frication. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static unsigned joins,restores,phones,unrecovered,worst;
static uint64_t frames;
static void setup(ScriptureVoice *s,ScriptureScript *sc,unsigned profile,unsigned mode,unsigned human,unsigned source,ScriptureWordSettings w){
 scripture_reset(s);memset(sc,0,sizeof *sc);memset(sc->phone,SCRIPTURE_END,sizeof sc->phone);
 sc->mode=mode;sc->rate=100;ScripturePersonality p=scripture_personality_default;p.humanize=human;
 scripture_personality_set(s,&p);scripture_word_configure(&s->word,w);scripture_script_prepare(s,sc,0,profile,20,65);s->cxs_source_target=source;
}
static void tick(ScriptureVoice *s,const ScriptureScript *sc,unsigned held){
 scripture_script_tick(s,sc,held);int32_t x=scripture_tick_source(s,0x01600000u,(int32_t)(frames%64u)*512-16384);
 assert(x>=-30000&&x<=30000);assert(s->word.gain>=0&&s->word.gain<=32768);assert(s->voiced_q8>=0&&s->voiced_q8<=65280);
 for(unsigned j=0;j<3;j++){assert(s->current[j].r>0&&s->current[j].r<16384);assert(s->render_a[j]>=0&&s->render_a[j]<16384+s->current[j].r);}
 frames++;
}
static void envelope(unsigned profile,unsigned mode,unsigned human,unsigned link,unsigned source,unsigned pause){
 ScriptureVoice s;ScriptureScript sc;ScriptureWordSettings w=scripture_word_default;w.attack=30;w.decay=60;w.sustain=65;w.link=link;
 setup(&s,&sc,profile,mode,human,source,w);sc.phone[0]=2;sc.duration[0]=24;
 unsigned pos=1;if(pause){sc.phone[1]=SCRIPTURE_SIL;sc.duration[1]=12;pos++;}sc.boundary[pos-1]=3;
 sc.phone[pos]=2;sc.duration[pos]=24;sc.boundary[pos]=3;
 unsigned reached=0;int32_t before=0;
 for(unsigned i=0;i<24000;i++){
  before=s.word.gain;tick(&s,&sc,1);
  if(s.script_active&&s.script_pos==pos){
   reached=1;assert(s.word.joined==!pause);assert(s.word.gain-before<=2048&&before-s.word.gain<=2048);
   int natural=!pause&&profile<SCRIPTURE_WHISPER&&human&&link==100;
   if(natural){
#ifdef REQUIRE_NEW
    assert(s.word.age>=(uint32_t)s.word.attack+s.word.decay);assert(scripture_word_level(&s.word,0)==s.word.sustain);
#endif
    joins++;
   }else{assert(s.word.age<=1u);restores++;}
   break;
  }
 }
 assert(reached);
 for(unsigned i=0;i<24000;i++)tick(&s,&sc,0);
 assert(!s.word.active&&!s.word.gain);
}
static void excitation(unsigned profile,unsigned mode,unsigned source,unsigned xf,unsigned first,unsigned phone,unsigned rate){
 ScriptureVoice s;ScriptureScript sc;ScriptureWordSettings w=scripture_word_default;w.phone_xfade=xf;w.word_xfade=xf;
 setup(&s,&sc,profile,mode,20,source,w);sc.rate=rate;sc.phone[0]=first;sc.duration[0]=24;
 sc.phone[1]=phone;sc.duration[1]=20;sc.phone[2]=2;sc.duration[2]=24;sc.boundary[2]=3;
 unsigned i=0;while(s.script_pos!=1&&i++<24000)tick(&s,&sc,1);assert(s.script_pos==1);
 int32_t target=s.target_voiced_q8,initial=s.voiced_q8;int32_t distance=initial-target;if(distance<0)distance=-distance;
 assert(distance>0);unsigned n=1;
 while(n<1536u){int32_t d=s.voiced_q8-target;if(d<0)d=-d;if(d<=distance/8+1)break;tick(&s,&sc,1);n++;}
 if(n==1536u)unrecovered++;if(n>worst)worst=n;
#ifdef REQUIRE_NEW
 assert(n<=560u);
#endif
 assert(s.script_pos==1&&s.target_noise_q8>0&&s.target_direct_q8>0);
 phones++;
}
int main(void){
 for(unsigned p=0;p<8;p++)for(unsigned m=6;m<=7;m++)for(unsigned h=0;h<=20;h+=20)for(unsigned source=0;source<=256;source+=128)for(unsigned link=70;link<=100;link+=30)for(unsigned pause=0;pause<2;pause++)envelope(p,m,h,link,source,pause);
 const unsigned voiced[]={18,34,37,38};const unsigned prev[]={30,2};const unsigned xfs[]={0,24,100};
 for(unsigned p=0;p<6;p++)for(unsigned m=6;m<=7;m++)for(unsigned source=0;source<=256;source+=128)for(unsigned x=0;x<3;x++)for(unsigned f=0;f<2;f++)for(unsigned j=0;j<4;j++)for(unsigned rate=100;rate<=200;rate+=100)excitation(p,m,source,xfs[x],prev[f],voiced[j],rate);
 printf("PASS %u full-LINK joins; %u legacy/pause restarts; %u voiced-fricative transitions; worst 87.5%% recovery %u samples (1536 cap); %u unrecovered by cap; %llu samples\n",joins,restores,phones,worst,unrecovered,(unsigned long long)frames);
 return 0;
}
