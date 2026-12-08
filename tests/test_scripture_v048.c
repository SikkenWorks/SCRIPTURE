/* SPDX-License-Identifier: GPL-3.0-only. Contextual late gestures and gain settling. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static unsigned long long frames;
static void setup(ScriptureVoice *s,ScriptureScript *sc,unsigned profile,unsigned mode,unsigned depth,unsigned source,unsigned xf){
 scripture_reset(s);memset(sc,0,sizeof *sc);memset(sc->phone,SCRIPTURE_END,sizeof sc->phone);
 sc->mode=mode;sc->rate=100;ScripturePersonality p=scripture_personality_default;p.humanize=depth;
 scripture_personality_set(s,&p);ScriptureWordSettings w=scripture_word_default;w.phone_xfade=xf;w.word_xfade=xf;w.syll_in=xf;w.syll_out=xf;
 scripture_word_configure(&s->word,w);scripture_script_prepare(s,sc,0,profile,20,65);s->cxs_source_target=source;
}
static void tick(ScriptureVoice *s,const ScriptureScript *sc,unsigned held){
 scripture_script_tick(s,sc,held);int32_t out=scripture_tick_source(s,0x01600000u,(int32_t)(frames%64u)*512-16384);
 assert(out>=-30000&&out<=30000);assert(s->word.gain>=0&&s->word.gain<=32768);
 for(unsigned j=0;j<3;j++){assert(s->current[j].r>0&&s->current[j].r<16384);assert(s->render_a[j]>=0&&s->render_a[j]<16384+s->current[j].r);}
 frames++;
}
static unsigned long long checksum(const ScriptureVoice *s){unsigned long long h=0;for(unsigned j=0;j<3;j++)h=h*65599u+s->target[j].a+3u*s->target[j].r+7u*s->target[j].b;return h;}
static void gesture(unsigned profile,unsigned mode,unsigned depth,unsigned source,unsigned xf,unsigned phone,unsigned vowel,unsigned rate){
 ScriptureVoice s;ScriptureScript sc;setup(&s,&sc,profile,mode,depth,source,xf);sc.rate=rate;
 sc.phone[0]=phone;sc.duration[0]=20;sc.phone[1]=vowel;sc.duration[1]=24;sc.boundary[1]=3;
 unsigned n=0,seen=0,start_step=0,phase=0,span=0;unsigned long long hash=0;
 do{tick(&s,&sc,1);n++;if(s.anticipating&&!seen){seen=1;start_step=s.gesture_step;span=s.script_left+1;hash=checksum(&s);}assert(n<20000);}while(s.script_left);
 if(seen)phase=s.gesture_active?s.gesture_phase:65536u;
 unsigned expected=20u*44100u/rate;assert(n==expected);
 if(xf&&phone!=SCRIPTURE_SIL&&vowel<15u&&profile<6&&mode>=6&&scripture_sonorant(phone))assert(seen);
 printf("G,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%llu\n",profile,mode,depth,source,xf,phone,vowel,rate,n,span,start_step,phase,hash);
}
static void gain(unsigned profile,unsigned depth,unsigned source,unsigned mode,unsigned xf){
 ScriptureVoice s;ScriptureScript sc;setup(&s,&sc,profile,mode,depth,source,xf);
 sc.phone[0]=2;sc.duration[0]=24;sc.phone[1]=30;sc.duration[1]=20;sc.phone[2]=2;sc.duration[2]=20;sc.boundary[2]=3;
 unsigned i=0;while(s.script_pos!=1&&i++<24000)tick(&s,&sc,1);assert(s.script_pos==1);
 int initial=s.voice_gain_q8,goal=s.target_gain_q8,d=initial-goal;if(d<0)d=-d;
 unsigned n=1;while(n<1536u){int err=s.voice_gain_q8-goal;if(err<0)err=-err;if(err<=d/8+1)break;tick(&s,&sc,1);n++;}
 printf("L,%u,%u,%u,%u,%u,%d,%d,%u\n",profile,depth,source,mode,xf,initial,goal,n);
}
int main(void){
 static const unsigned phones[]={24,25,26,27,29,35,36,23,30};static const unsigned vowels[]={0,2,4};static const unsigned depths[]={0,20,100};
 for(unsigned p=0;p<6;p++)for(unsigned m=6;m<=7;m++)for(unsigned h=0;h<3;h++)for(unsigned f=0;f<9;f++)for(unsigned v=0;v<3;v++)for(unsigned r=100;r<=200;r+=100)gesture(p,m,depths[h],(f%2)*256,100,phones[f],vowels[v],r);
 for(unsigned p=0;p<8;p++)for(unsigned h=0;h<3;h++)for(unsigned m=6;m<=7;m++)for(unsigned source=0;source<=256;source+=256)gain(p,depths[h],source,m,100);
 fprintf(stderr,"PASS %llu samples\n",frames);return 0;
}
