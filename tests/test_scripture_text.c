/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
static unsigned count(const ScriptureScript *s){unsigned i=0;while(i<SCRIPTURE_STEPS&&s->phone[i]<SCRIPTURE_END)i++;return i;}
static void validate(const ScriptureScript *s){unsigned n=count(s);assert(n>0&&n<SCRIPTURE_STEPS);assert(s->boundary[n-1]&SCRIPTURE_WORD_END);for(unsigned j=0;j<n;j++){assert(s->duration[j]>=3&&s->duration[j]<=100);assert(!(s->boundary[j]&~3u));}for(unsigned j=n;j<SCRIPTURE_STEPS;j++)assert(s->phone[j]==SCRIPTURE_END);}
static void tick(ScriptureVoice *v,ScriptureScript *s,unsigned n,uint8_t held){for(unsigned j=0;j<n;j++){scripture_script_tick(v,s,held);int32_t x=scripture_tick(v,0x00b00000u);assert(x>=-30000&&x<=30000);}}
static void group(ScriptureScript *s,uint8_t mode){
 ScriptureVoice v;scripture_reset(&v);s->mode=mode;s->loop=0;scripture_script_prepare(&v,s,0,0,20,50);
 unsigned n=count(s),begin=0,groups=0;uint8_t mask=mode==SCRIPTURE_WORD?SCRIPTURE_WORD_END:SCRIPTURE_SYLL_END;
 while(begin<n){unsigned end=begin;while(!(s->boundary[end]&mask))end++;unsigned samples=0;for(unsigned i=begin;i<=end;i++)samples+=s->duration[i]*441u;
  scripture_note_reset(&v);tick(&v,s,1,1);assert(v.script_pos==begin);tick(&v,s,samples,1);assert(v.script_done&&!v.script_active&&v.script_pos==end);
  tick(&v,s,1,0);begin=end+1;groups++;}
 scripture_note_reset(&v);tick(&v,s,1,1);assert(v.script_pos==0);assert(groups>1);
 /* Short gates advance to next whole group, not just next phoneme. */
 scripture_reset(&v);scripture_script_prepare(&v,s,0,0,20,50);tick(&v,s,1,1);unsigned next=v.script_next;assert(next>0);tick(&v,s,1,0);scripture_note_reset(&v);tick(&v,s,1,1);assert(v.script_pos==next);
 /* Held group repeats, release terminates the current phone, retrigger advances group. */
 scripture_reset(&v);s->loop=1;scripture_script_prepare(&v,s,0,0,20,50);tick(&v,s,1,1);next=v.script_next;unsigned samples=0;for(unsigned i=0;i<next;i++)samples+=s->duration[i]*441u;tick(&v,s,samples,1);assert(v.script_pos==0&&v.script_active);tick(&v,s,44100,0);assert(v.script_done);scripture_note_reset(&v);tick(&v,s,1,1);assert(v.script_pos==next);
}
static void tests(void){
 ScriptureScript s={0};unsigned entries=sizeof(scripture_lex)/sizeof(scripture_lex[0]);
 for(unsigned i=0;i<entries;i++){assert(scripture_compile(scripture_lex[i].word,&s)==0);validate(&s);assert(count(&s)==scripture_lex[i].count);}
 assert(scripture_compile("We are not alone",&s)==0);validate(&s);unsigned words=0;for(unsigned j=0;j<count(&s);j++)words+=!!(s.boundary[j]&SCRIPTURE_WORD_END);assert(words==4);group(&s,SCRIPTURE_WORD);group(&s,SCRIPTURE_SYLLABLE);
 assert(scripture_compile("Hello world",&s)==0);assert(s.phone[0]==21&&s.phone[2]==24&&s.phone[3]==3);validate(&s);
 assert(scripture_compile("ZORBLAX",&s)==1);validate(&s);ScriptureScript before=s;assert(scripture_compile("",&s)==3&&!memcmp(&s,&before,sizeof s));assert(scripture_compile("123",&s)==2&&!memcmp(&s,&before,sizeof s));
 char longtext[65];memset(longtext,'X',64);longtext[64]=0;assert(scripture_compile(longtext,&s)==2&&!memcmp(&s,&before,sizeof s));
 char txt[64]="ABC";uint8_t cursor=1;scripture_text_key(txt,&cursor,27);assert(!strcmp(txt,"A BC")&&cursor==2);scripture_text_key(txt,&cursor,28);assert(!strcmp(txt,"ABC")&&cursor==1);memset(txt,'A',63);txt[63]=0;cursor=63;scripture_text_key(txt,&cursor,0);assert(cursor==63&&strlen(txt)==63);
 uint32_t rand=1;for(unsigned i=0;i<2000;i++){unsigned n=i%64;for(unsigned j=0;j<n;j++){rand=rand*1664525u+1013904223u;txt[j]="ABCDEFGHIJKLMNOPQRSTUVWXYZ .-'"[(rand>>16)%30u];}txt[n]=0;before=s;uint8_t status=scripture_compile(txt,&s);if(status<=1)validate(&s);else assert(!memcmp(&s,&before,sizeof s));}
 assert(scripture_compile("We are not alone",&s)==0);s.mode=SCRIPTURE_PHRASE;s.loop=1;ScriptureVoice v;scripture_reset(&v);scripture_script_prepare(&v,&s,0,0,20,50);unsigned samples=0;for(unsigned j=0;j<count(&s);j++)samples+=scripture_connected_duration(&s,j,SCRIPTURE_PHRASE,0)*441u;tick(&v,&s,samples+1,1);assert(v.script_active&&v.script_pos==0);assert(scripture_compile("Hello",&s)==0);scripture_script_prepare(&v,&s,0,0,20,50);tick(&v,&s,1,1);assert(v.script_pos==0&&v.phone==21);
 printf("PASS %u lexicon entries, 2000 fuzz inputs, overflow/empty transactional rejection, keyboard, word/syllable groups, short gates, loops and live revision\n",entries);
}
#ifndef KERNEL_ONLY
static struct etch_native_audio audio;static struct etch_native_controls c;static int16_t pcm[256];
static void block(FILE *f){etch_native_render_stereo(&audio,&c,0,pcm,128);if(f)assert(fwrite(pcm,sizeof pcm,1,f)==1);}
static void demo(const char *file){
 FILE *f=file?fopen(file,"wb"):0;if(file)assert(f);etch_native_reset(&audio);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.sustain_level=28000;c.attack_step=0x20000000u;c.decay_step=0x8000;c.release_step=0x1000000;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=100;c.sub_octave[0]=1;c.sub_detune[0]=12;c.sub_drift[0]=60;
 const char *phrases[]={"HELLO WORLD","WE ARE NOT ALONE","SPEAK SING DISTORT"};for(unsigned mix=50;mix<=100;mix+=50){c.sub_blend[0]=mix;for(unsigned i=0;i<3;i++){c.scripture_script.mode=SCRIPTURE_PHRASE;c.scripture_script.loop=0;assert(scripture_compile(phrases[i],&c.scripture_script)==0);c.sub_octave[0]=i%2?2:1;unsigned samples=0;for(unsigned j=0;j<count(&c.scripture_script);j++)samples+=c.scripture_script.duration[j]*441u;etch_native_midi(&audio,0x90,57+i*2,115);for(unsigned j=0;j<(samples+127)/128+35;j++)block(f);assert(audio.scripture.script_done);etch_native_midi(&audio,0x80,57+i*2,0);for(unsigned j=0;j<90;j++)block(f);}}
 c.scripture_script.mode=SCRIPTURE_WORD;c.scripture_script.loop=0;assert(scripture_compile("WE ARE NOT ALONE",&c.scripture_script)==0);for(unsigned j=0;j<8;j++){unsigned expect=0,words=0;while(words<j%4){if(c.scripture_script.boundary[expect++]&SCRIPTURE_WORD_END)words++;}etch_native_midi(&audio,0x90,57,115);block(0);assert(audio.scripture.script_pos==expect);etch_native_midi(&audio,0x80,57,0);for(unsigned k=0;k<80;k++)block(0);}
 if(f)fclose(f);puts("PASS native rendered text phrases and repeated word-mode MIDI triggers");
}
#endif
int main(int argc,char **argv){tests();
#ifndef KERNEL_ONLY
 demo(argc>1?argv[1]:0);
#endif
 return 0;}
