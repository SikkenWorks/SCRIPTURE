/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "audio_core.h"
#include "scripture_text.h"
static void step(ScriptureVoice *v,ScriptureScript *s,unsigned n,uint8_t held){while(n--){scripture_script_tick(v,s,held);int32_t x=scripture_tick(v,0x00b00000u);assert(x>=-30000&&x<=30000);}}
static void kernel(void){
 ScriptureScript s={0};ScriptureVoice v;
 assert(scripture_compile("SING NOW",&s)==0);s.mode=SCRIPTURE_WORD;
 for(unsigned rate=50;rate<=200;rate+=5){s.rate=rate;s.sustain=0;scripture_reset(&v);scripture_script_prepare(&v,&s,0,0,20,50);step(&v,&s,1,1);assert(v.script_total==s.duration[0]*44100u/rate);unsigned samples=v.script_total;step(&v,&s,samples-1,1);assert(!v.script_left&&v.script_pos==0);step(&v,&s,1,1);assert(v.script_pos==1);}
 s.rate=100;s.sustain=SCRIPTURE_SUSTAIN_HOLD;scripture_reset(&v);scripture_script_prepare(&v,&s,0,0,20,50);step(&v,&s,44100,1);assert(v.hold_latched&&v.phone<15&&v.script_pos==1);step(&v,&s,441000,1);assert(v.hold_latched&&v.script_active);step(&v,&s,1,0);assert(v.release_tail&&v.script_pos==2);step(&v,&s,44100,0);assert(v.script_done&&!v.release_tail);scripture_note_reset(&v);step(&v,&s,1,1);assert(v.script_pos==3);
 s.sustain=SCRIPTURE_SUSTAIN_FINISH;s.mode=SCRIPTURE_PHRASE;scripture_reset(&v);scripture_script_prepare(&v,&s,0,0,20,50);step(&v,&s,1,1);step(&v,&s,44100,0);assert(v.script_done&&v.script_pos==2&&!v.release_tail);
 assert(scripture_compile("HELLO WORLD",&s)==0&&s.sustain==SCRIPTURE_SUSTAIN_FINISH&&s.rate==100);unsigned stressed=0;for(unsigned i=0;i<SCRIPTURE_STEPS;i++)stressed+=s.stress[i]==2;assert(stressed>0);
 for(unsigned i=0;i<4;i++){scripture_set_sustain(&s,i);assert(scripture_sustain_ui(&s)==i);}
 puts("PASS 31 speech rates, ten-second vowel HOLD, coda release, FINISH word boundary, stress and settings");
}
#ifndef KERNEL_ONLY
static struct etch_native_audio a;static struct etch_native_controls c;static int16_t pcm[256];
static void block(FILE *f){etch_native_render_stereo(&a,&c,0,pcm,128);if(f)assert(fwrite(pcm,sizeof pcm,1,f)==1);}
static void run(unsigned blocks,FILE *f){while(blocks--)block(f);}
static void init(void){etch_native_reset(&a);c=(struct etch_native_controls){0};etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.env_enabled=1;c.sustain_level=28000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=100;c.sub_octave[0]=1;c.sub_detune[0]=12;c.sub_drift[0]=60;}
static void native(const char *path){
 init();assert(scripture_compile("SING NOW",&c.scripture_script)==0);c.scripture_script.sustain=SCRIPTURE_SUSTAIN_FINISH;
 etch_native_midi(&a,0x90,57,115);block(0);etch_native_midi(&a,0x80,57,0);run(20,0);assert(a.scripture.release_tail&&a.voice[0].active&&!a.voice[0].held&&a.voice[0].env>1000);run(500,0);assert(!a.voice[0].active&&a.scripture.script_done&&a.scripture.script_pos==2);
 etch_native_midi(&a,0x90,57,115);block(0);etch_native_midi_panic(&a);run(20,0);assert(!a.voice[0].active&&!a.scripture.release_tail);
 etch_native_midi(&a,0x90,57,115);block(0);etch_native_midi(&a,0xb0,120,0);run(20,0);assert(!a.voice[0].active&&!a.scripture.release_tail);
 c.scripture_script.sustain=SCRIPTURE_SUSTAIN_HOLD;c.scripture_script.mode=SCRIPTURE_WORD;etch_native_midi(&a,0x90,57,115);run(350,0);assert(a.scripture.hold_latched&&a.voice[0].held);etch_native_midi(&a,0x80,57,0);block(0);assert(a.scripture.release_tail&&a.voice[0].active);run(500,0);assert(!a.voice[0].active);
 puts("PASS native short Note OFF with fast ADSR release, vowel HOLD, release coda, MIDI panic and CC120");
 if(path){FILE *f=fopen(path,"wb");assert(f);init();const char *phrases[]={"HELLO WORLD","WE ARE NOT ALONE","SPEAK SING DISTORT"};for(unsigned k=0;k<3;k++){c.scripture_script.mode=SCRIPTURE_PHRASE;c.scripture_script.rate=100;c.scripture_script.sustain=0;c.sub_octave[0]=k%2?2:1;c.sub_blend[0]=k==2?50:100;assert(scripture_compile(phrases[k],&c.scripture_script)==0);etch_native_midi(&a,0x90,57+k*2,115);run(1100,f);etch_native_midi(&a,0x80,57+k*2,0);run(80,f);}
 c.sub_blend[0]=100;c.scripture_script.mode=SCRIPTURE_WORD;c.scripture_script.sustain=SCRIPTURE_SUSTAIN_HOLD;assert(scripture_compile("SING",&c.scripture_script)==0);etch_native_midi(&a,0x90,60,115);run(900,f);etch_native_midi(&a,0x80,60,0);run(250,f);c.scripture_script.sustain=SCRIPTURE_SUSTAIN_FINISH;c.scripture_script.mode=SCRIPTURE_PHRASE;assert(scripture_compile("HELLO WORLD",&c.scripture_script)==0);etch_native_midi(&a,0x90,57,115);run(20,f);etch_native_midi(&a,0x80,57,0);run(550,f);fclose(f);}
}
#endif
int main(int argc,char **argv){kernel();
#ifndef KERNEL_ONLY
 native(argc>1?argv[1]:0);
#endif
 return 0;}
