/* SPDX-License-Identifier: GPL-3.0-only. Compare identical settings with V0.26. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
static struct etch_native_audio a;static struct etch_native_controls c;static int16_t pcm[256];
static void block(void){etch_native_render_stereo(&a,&c,0,pcm,128);assert(fwrite(pcm,sizeof pcm,1,stdout)==1);}
int main(void){
 for(unsigned k=0;k<4;k++){
 etch_native_reset(&a);memset(&c,0,sizeof c);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=32767;c.filter_type=0;c.env_enabled=1;c.sustain_level=30000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=100;c.sub_octave[0]=k==3?2:4;c.sub_detune[0]=0;c.sub_drift[0]=65;c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=SCRIPTURE_DIRECT_SOURCE;
 assert(!scripture_compile("HELLO",&c.scripture_script));c.scripture_script.mode=SCRIPTURE_PHRASE;c.scripture_script.rate=100;c.scripture_script.sustain=SCRIPTURE_SUSTAIN_HOLD;
 unsigned note=k==0?50:k==1?48:k==2?47:60;
 etch_native_midi(&a,0x90,note,115);for(unsigned n=0;n<345;n++)block();etch_native_midi(&a,0x80,note,0);for(unsigned n=0;n<172;n++)block();
 }return 0;
}
