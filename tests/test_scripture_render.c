/* Native host test: compile this same harness against the original V2.1.5
 * and the SCRIPTURE fork. Output stereo PCM; compare bytes externally. */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "audio_core.h"
static struct etch_native_audio audio;
static struct etch_native_controls c;
static int16_t pcm[256];
static void setup(unsigned patch){
 memset(&c,0,sizeof c);etch_native_reset(&audio);etch_fx_defaults(&c.fx_settings);
 c.mono_mode=1;c.gain=19000;c.cutoff=8192;c.sustain_level=26000;
 c.attack_step=0x20000000u;c.decay_step=0x8000;c.release_step=0x800000;
 c.cxs_pressure=(uint8_t)(58u+patch%40u);c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;
 c.cxs_weight=(uint8_t)(patch*7u%101u);c.cxs_edge=50;c.cxs_bite=(uint8_t)(patch*11u%101u);c.cxs_punch=(uint8_t)(patch*17u%101u);
 c.live_bend_q16=65536;c.note_bend_range=2;
 c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);
 if(patch>=1&&patch<=10)assert(ru_chain_insert(&c.fx_chain,0,(uint8_t)(patch-1u)));
 if(patch==11)for(unsigned j=0;j<8;j++)assert(ru_chain_insert(&c.fx_chain,j,(uint8_t)j));
}
static void write_block(void){etch_native_render_stereo(&audio,&c,0,pcm,128);assert(fwrite(pcm,sizeof pcm,1,stdout)==1);}
int main(void){
 for(unsigned patch=0;patch<12;patch++){
  setup(patch);
  for(unsigned note=0;note<3;note++){
   unsigned pitch=36u+note*12u;
   etch_native_midi(&audio,0x90,pitch,112);
   for(unsigned block=0;block<96;block++){
    if(block==20)c.live_bend_q16=69433;
    if(block==45)c.live_bend_q16=65536;
    if(block==60)c.cxs_pressure=(c.cxs_pressure+17u)%101u;
    write_block();
   }
   etch_native_midi(&audio,0x80,pitch,0);
   for(unsigned block=0;block<16;block++)write_block();
  }
 }
 return 0;
}
