/* SPDX-License-Identifier: GPL-3.0-only. Native PCM; no post effects. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "audio_core.h"
#include "scripture_text.h"
static struct etch_native_audio a; static struct etch_native_controls c; static int16_t pcm[256];
static void block(void){etch_native_render_stereo(&a,&c,0,pcm,128);assert(fwrite(pcm,sizeof pcm,1,stdout)==1);}
int main(int argc,char **argv){
 unsigned grouped=argc>1&&argv[1][0]=='g',dry=argc>1&&argv[1][0]=='d',multi=argc>1&&argv[1][0]=='m';
 const char *phrases[]={"SEE","SEE THE SEA","SHE SEES THE SUN","SING WITH ME"};
 for(unsigned case_id=0;case_id<(multi?18u:4u);case_id++){
 unsigned k=multi?3u:case_id;unsigned profile=multi?case_id/3u:k==2?3u:0u;unsigned note=multi?48u+12u*(case_id%3u):50u;
  etch_native_reset(&a);memset(&c,0,sizeof c);etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=32767;c.env_enabled=1;c.sustain_level=30000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);c.main_wave=1;c.sub_blend[0]=100;c.sub_octave[0]=profile;c.sub_detune[0]=0;c.sub_drift[0]=65;c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=SCRIPTURE_DIRECT_SOURCE;
c.scripture_word=scripture_word_default;
#ifdef SIB_OVERRIDE
 if(argc>1&&argv[1][0]=='b'){c.scripture_word.sib_level=100;c.scripture_word.sib_soft=0;c.scripture_word.sib_in=0;c.scripture_word.sib_out=0;}
 if(argc>1&&argv[1][0]=='s'){c.scripture_word.sib_level=40;c.scripture_word.sib_soft=65;c.scripture_word.sib_in=15;c.scripture_word.sib_out=25;}
#endif
  if(dry){c.main_wave=0;c.sub_blend[0]=0;}
  assert(scripture_compile(grouped?"THINK WITH ME":phrases[k],&c.scripture_script)<=1);
  c.scripture_script.mode=grouped?(k%2?SCRIPTURE_WORD:SCRIPTURE_SYLLABLE):k==3?SCRIPTURE_SING:SCRIPTURE_PHRASE;c.scripture_script.rate=100;c.scripture_script.sustain=grouped?SCRIPTURE_SUSTAIN_FINISH:k==3?SCRIPTURE_SUSTAIN_HOLD:SCRIPTURE_SUSTAIN_NORMAL;
  block();etch_native_midi(&a,0x90,note,115);
  for(unsigned n=0;n<860;n++){
   if(k==3&&!grouped){if(n==380)etch_native_midi(&a,0x90,note+5,115);if(n==500)etch_native_midi(&a,0x90,note+10,115);if(n==650)etch_native_midi(&a,0x80,note+10,0);if(n==730)etch_native_midi(&a,0x80,note+5,0);}
   if(grouped&&n==300){etch_native_midi(&a,0x80,note,0);etch_native_midi(&a,0x90,53,115);}block();
  }
  etch_native_midi(&a,0x80,grouped?53:note,0);for(unsigned n=0;n<172;n++)block();
 }return 0;
}
