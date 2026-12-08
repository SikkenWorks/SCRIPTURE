/* SPDX-License-Identifier: GPL-3.0-only. Offline calibration; never built into firmware. */
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "scripture_voice.h"
int main(void){for(unsigned profile=0;profile<6;profile++)for(unsigned k=0;k<5;k++)for(unsigned p=0;p<39;p++)if(scripture_sonorant(p)){
 ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;v.singing=1;scripture_prepare(&v,p,profile,12,65);v.personality.humanize=0;v.personality.vibrato=0;v.humanize_q8=v.vibrato_q8=0;
 /* Measure the initial vowel, not its later offglide. */
 v.kind=0; if(p>=15){int32_t base=scripture_articulation[p].voiced;v.voiced_q8=v.target_voiced_q8=(base+(255-base)/2)*256;}
 uint32_t inc=(uint32_t)(pow(2.0,(36+12*(int)k-69)/12.0)*440*4294967296.0/44100.0);
 double e=0;for(unsigned i=0;i<16384;i++){int32_t x=scripture_tick(&v,inc);if(i>=8192)e+=(double)x*x;}printf("%u,%u,%u,%.3f\n",profile,k,p,sqrt(e/8192));
}}
