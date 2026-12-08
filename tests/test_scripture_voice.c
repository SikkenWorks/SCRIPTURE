#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "audio_core.h"
static struct etch_native_audio audio;
static struct etch_native_controls c;
static int16_t pcm[256];
static int64_t energy(void){int64_t e=0;for(unsigned i=0;i<256;i++)e+=(int64_t)pcm[i]*pcm[i];return e;}
static void block(void){etch_native_render_stereo(&audio,&c,0,pcm,128);}
static void init(void){
 memset(&c,0,sizeof c);etch_native_reset(&audio);etch_fx_defaults(&c.fx_settings);
 c.mono_mode=1;c.gain=21000;c.cutoff=8192;c.sustain_level=28000;
 c.attack_step=0x20000000u;c.decay_step=0x8000;c.release_step=0x1000000;
 c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;
 c.live_bend_q16=65536;c.note_bend_range=2;
 c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);
}
static void kernel(void){
 ScriptureVoice s;scripture_reset(&s);unsigned cases=0;
 assert(scripture_breath_target(0,50)==0&&scripture_breath_target(100,50)==100);
 assert(scripture_mix(1234,-2000,0)==1234&&scripture_mix(1234,-2000,32768)==-2000);
 for(unsigned i=0;i<20;i++)for(unsigned j=0;j<3;j++){
  ScriptureStoredBand stored=scripture_base_band(i/5,i%5,j);const ScriptureStoredBand *b=&stored;assert(b->r>=0&&b->r<16384&&b->a<16384+b->r&&b->a> -16384-b->r);
 }
 for(unsigned profile=0;profile<4;profile++)for(unsigned vowel=0;vowel<5;vowel++)for(unsigned note=0;note<8;note++){
  scripture_prepare(&s,vowel,profile,(uint8_t)(note*14u),(uint8_t)(100u-note*14u));scripture_note_reset(&s);
  uint32_t step=0x00100000u<<note;int64_t e=0;
  for(unsigned k=0;k<8192;k++){
   if(k==4096)scripture_prepare(&s,(vowel+1)%5,(profile+1)%4,100,100);
   int32_t y=scripture_tick(&s,step);assert(y>=-30000&&y<=30000);e+=(int64_t)y*y;
  }
  assert(e>10000);cases++;
 }
 printf("PASS fixed-point kernel: %u combinations, 1310720 samples, stable poles and bounded output\n",cases);
}
int main(int argc,char **argv){
 kernel();init();c.main_wave=0;c.sub_blend[0]=100;
 etch_native_midi(&audio,0x90,48,115);
 for(unsigned j=0;j<32;j++)block();
 assert(audio.scripture_mix_q15==0&&!audio.scripture.initialized);
 c.main_wave=1;c.sub_type[0]=0;c.sub_octave[0]=1;c.sub_detune[0]=20;c.sub_drift[0]=50;
 int64_t e=0;for(unsigned j=0;j<32;j++){block();e+=energy();}
 assert(e>100000&&audio.scripture_mix_q15==32768&&audio.scripture.initialized);
 uint64_t sig[20];unsigned n=0;
 for(unsigned profile=0;profile<4;profile++)for(unsigned vowel=0;vowel<5;vowel++){
  c.sub_type[0]=(uint8_t)vowel;c.sub_octave[0]=(uint8_t)profile;
  for(unsigned j=0;j<64;j++)block();
  assert(energy()>1000);uint64_t h=1469598103934665603ull;
  for(unsigned j=0;j<16;j++){block();for(unsigned i=0;i<256;i++)h=(h^(uint16_t)pcm[i])*1099511628211ull;}
  for(unsigned i=0;i<n;i++)assert(h!=sig[i]);sig[n++]=h;
 }
 c.sub_blend[0]=50;block();block();assert(audio.scripture_mix_q15==16384);
 c.sub_blend[0]=0;block();block();assert(audio.scripture_mix_q15==0&&!audio.scripture.initialized);
 c.sub_blend[0]=100;block();block();assert(audio.scripture_mix_q15==32768);
 /* Full mixed FX chain: note retriggers, bends, voice controls and live blend. */
 for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,(uint8_t)j));
 for(unsigned j=0;j<512;j++){
  if(j%16==0){etch_native_midi(&audio,0x80,48+(j/16-1u)%12u,0);etch_native_midi(&audio,0x90,48+j/16%12u,100);}
  c.sub_type[0]=j%5;c.sub_octave[0]=j%4;c.sub_detune[0]=j%101;c.sub_drift[0]=(j*7)%101;c.sub_blend[0]=(j*11)%101;
  block();assert(audio.mono_count<=6);
 }
 etch_native_midi_panic(&audio);
 puts("PASS native render: 20 distinct vowel/profile signatures; blend 0/50/100; bypass; 512 blocks of 8-slot FX stress");
 if(argc>1){
  FILE *f=fopen(argv[1],"wb");assert(f);init();
  c.sub_octave[0]=1;c.sub_detune[0]=5;c.sub_drift[0]=50;
  /* First CXS, then mixed and 100% voice; five vowels per stage.
   * Render directly from the actual native audio core, no normalization. */
  for(unsigned mix=0;mix<=100;mix+=50){
   c.main_wave=mix!=0;c.sub_blend[0]=(uint8_t)mix;
   for(unsigned vowel=0;vowel<5;vowel++){
    c.sub_type[0]=(uint8_t)vowel;
    etch_native_midi(&audio,0x90,48,115);
    for(unsigned j=0;j<128;j++){block();assert(fwrite(pcm,sizeof pcm,1,f)==1);}
    etch_native_midi(&audio,0x80,48,0);
    for(unsigned j=0;j<32;j++){block();assert(fwrite(pcm,sizeof pcm,1,f)==1);}
   }
  }
  fclose(f);
 }
 return 0;
}
