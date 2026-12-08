/* SPDX-License-Identifier: GPL-3.0-only
 * Same native renderer and controls for V0.21 vs V0.22, 44.1 kHz PCM. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
static struct etch_native_audio a;static struct etch_native_controls c;static int16_t pcm[256];
static void block(void){etch_native_render_stereo(&a,&c,0,pcm,128);assert(fwrite(pcm,sizeof pcm,1,stdout)==1);}
static void phrase(const char *text,unsigned profile,unsigned note,unsigned human,unsigned source){
 etch_native_reset(&a);memset(&c,0,sizeof c);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=32767;c.filter_type=0;c.env_enabled=1;c.sustain_level=30000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=human;c.sub_octave[0]=profile;c.sub_detune[0]=60;c.sub_drift[0]=55;c.scripture_personality=scripture_personality_default;c.scripture_personality.humanize=60;c.scripture_personality.vibrato=60;c.scripture_personality.roughness=45;c.scripture_personality.cxs_source=source;
 assert(scripture_compile(text,&c.scripture_script)<=1);c.scripture_script.mode=SCRIPTURE_PHRASE;c.scripture_script.rate=115;
 unsigned samples=0;for(unsigned i=0;i<SCRIPTURE_STEPS&&c.scripture_script.phone[i]<SCRIPTURE_END;i++)samples+=c.scripture_script.duration[i]*44100u/115u;
 etch_native_midi(&a,0x90,note,115);for(unsigned i=0;i<(samples+127u)/128u+24;i++)block();assert(a.scripture.script_done);etch_native_midi(&a,0x80,note,0);for(unsigned i=0;i<110;i++)block();
}
int main(void){phrase("HELLO, WORLD.",0,43,100,2);phrase("THREE SHIPS, CHOOSE THE RIGHT ROAD.",1,60,100,2);phrase("MANY NEW WORDS, SING WITH ME.",2,72,100,2);phrase("NOW I KNOW YOUR NAME.",5,81,100,2);phrase("DO NOT LOOK BACK.",6,57,100,2);phrase("SPEAK SING DISTORT.",7,48,50,52);return 0;}
