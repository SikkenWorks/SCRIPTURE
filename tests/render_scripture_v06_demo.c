/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "audio_core.h"
#include "scripture_text.h"
static void stable(const ScriptureVoice *v){for(unsigned j=0;j<3;j++){const ScriptureBand *b=&v->current[j];assert(b->r>=0&&b->r<16384&&b->a<16384+b->r&&b->a> -16384-b->r);}}
static uint64_t signature(unsigned profile,ScripturePersonality p,uint32_t inc,unsigned phone){
 ScriptureVoice v;scripture_reset(&v);scripture_personality_set(&v,&p);scripture_prepare(&v,phone,profile,20,50);scripture_note_reset(&v);
 uint64_t hash=1469598103934665603ull;for(unsigned i=0;i<22050;i++){int32_t y=scripture_tick(&v,inc);assert(y>=-30000&&y<=30000);hash=(hash^(uint32_t)y)*1099511628211ull;}return hash;
}
static void kernel(void){
 ScriptureVoice v;unsigned cases=0;uint64_t sig[8];ScripturePersonality q=scripture_personality_default;
 for(unsigned p=0;p<8;p++){sig[p]=signature(p,q,0x01600000u,0);for(unsigned j=0;j<p;j++)assert(sig[p]!=sig[j]);}
 /* A pure whisper is filtered noise, independent of keyboard phase. */
 assert(signature(6,q,0x00300000,0)==signature(6,q,0x04000000,0));
 /* Each control changes the appropriate output, not merely its UI label. */
 for(unsigned k=0;k<5;k++){
  ScripturePersonality a=q,b=q;uint8_t *pa=k==0?&a.throat:k==1?&a.articulation:k==2?&a.humanize:k==3?&a.vibrato:&a.roughness;uint8_t *pb=k==0?&b.throat:k==1?&b.articulation:k==2?&b.humanize:k==3?&b.vibrato:&b.roughness;*pa=0;*pb=100;
  assert(signature(1,a,0x01600000u,k==1?30:0)!=signature(1,b,0x01600000u,k==1?30:0));
 }
 for(unsigned p=0;p<8;p++)for(unsigned phone=0;phone<40;phone++)for(unsigned edge=0;edge<2;edge++)for(unsigned pitch=0;pitch<4;pitch++){
  q=(ScripturePersonality){1,edge*100,edge*100,edge*100,edge*100,edge*100};scripture_reset(&v);scripture_personality_set(&v,&q);scripture_prepare(&v,phone,p,edge*100,edge*100);
  for(unsigned i=0;i<4096;i++){if(i==2048){q.throat=100-q.throat;q.articulation=100-q.articulation;q.vibrato=100-q.vibrato;q.roughness=100-q.roughness;q.humanize=100-q.humanize;scripture_personality_set(&v,&q);}int32_t y=scripture_tick(&v,0x00200000u<<(pitch*2));assert(y>=-30000&&y<=30000);if(!(i&63))stable(&v);}cases++;
 }
 /* Contextual anticipation must not alter timing or cross HOLD boundaries. */
 ScriptureScript s={0};assert(scripture_compile("SING",&s)==0);s.mode=SCRIPTURE_WORD;
 scripture_reset(&v);scripture_script_prepare(&v,&s,0,0,20,50);unsigned saw=0;
 for(unsigned i=0;i<44100;i++){scripture_script_tick(&v,&s,1);if(v.anticipating){assert(v.phone<15&&v.target_phone==27);saw=1;}scripture_tick(&v,0x01600000u);}assert(saw&&v.script_done);
 s.sustain=SCRIPTURE_SUSTAIN_HOLD;scripture_reset(&v);scripture_script_prepare(&v,&s,0,0,20,50);for(unsigned i=0;i<44100;i++){scripture_script_tick(&v,&s,1);assert(!v.anticipating);scripture_tick(&v,0x01600000u);}assert(v.hold_latched);
 /* Full off really disables vibrato and humanization after smoothing. */
 q=(ScripturePersonality){1,50,50,0,0,0};scripture_reset(&v);scripture_personality_set(&v,&q);scripture_prepare(&v,0,0,20,50);for(unsigned i=0;i<20000;i++)scripture_tick(&v,0x01600000u);assert(v.pitch_delta==0&&v.pitch_wander==0);
 printf("PASS %u profile/phoneme/extreme/pitch cases (%u samples); distinct profiles, all five controls audible by PCM signature, pitch-independent whisper, stable poles, coarticulation/HOLD and modulation OFF\n",cases,cases*4096u);
}
#ifndef KERNEL_ONLY
static struct etch_native_audio a;static struct etch_native_controls c;static int16_t pcm[256];
static void block(FILE *f){etch_native_render_stereo(&a,&c,0,pcm,128);if(f)assert(fwrite(pcm,sizeof pcm,1,f)==1);}
static void run(unsigned blocks,FILE *f){while(blocks--)block(f);}
static void init(void){etch_native_reset(&a);c=(struct etch_native_controls){0};etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.env_enabled=1;c.sustain_level=28000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=100;c.sub_detune[0]=12;c.sub_drift[0]=60;c.scripture_personality=scripture_personality_default;}
static void native(const char *path){
 init();assert(scripture_compile("HELLO WORLD",&c.scripture_script)==0);c.scripture_script.mode=SCRIPTURE_PHRASE;
 for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,(uint8_t)j));
 for(unsigned j=0;j<1024;j++){
  if(j%64==0){etch_native_midi_panic(&a);etch_native_midi(&a,0x90,48+j/64,100);}
  c.sub_octave[0]=j%8;c.sub_blend[0]=j%101;c.scripture_personality.throat=j%101;c.scripture_personality.articulation=(j*3)%101;c.scripture_personality.humanize=(j*5)%101;c.scripture_personality.vibrato=(j*7)%101;c.scripture_personality.roughness=(j*11)%101;block(0);assert(a.mono_count<=6);
 }
 etch_native_midi_panic(&a);run(20,0);assert(!a.voice[0].active);
 puts("PASS 1024 native blocks, eight FX slots, live profiles/controls/blend, MIDI panic");
 if(path){FILE *f=fopen(path,"wb");assert(f);const char *phrase[]={"MANY NEW WORDS","SPEAK SING DISTORT","HELLO WORLD","WE ARE NOT ALONE"};const unsigned note[]={29,36,48,57};for(unsigned k=0;k<4;k++){init();c.sub_octave[0]=k==3?3:1;c.scripture_script.mode=SCRIPTURE_PHRASE;assert(scripture_compile(phrase[k],&c.scripture_script)==0);etch_native_midi(&a,0x90,note[k],115);run(1050,f);etch_native_midi_panic(&a);run(100,f);}init();c.sub_octave[0]=7;c.sub_blend[0]=50;c.scripture_script.mode=SCRIPTURE_PHRASE;assert(scripture_compile("SPEAK SING DISTORT",&c.scripture_script)==0);etch_native_midi(&a,0x90,40,115);run(1050,f);etch_native_midi_panic(&a);run(100,f);fclose(f);}
}
#endif
int main(int argc,char **argv){kernel();
#ifndef KERNEL_ONLY
 native(argc>1?argv[1]:0);
#endif
 return 0;}
