/* SPDX-License-Identifier: GPL-3.0-only */
/* Mean square of 15 vowels at three phase increments per profile; discard first 1024 samples. */
#include <stdio.h>
#include <stdint.h>
#include "scripture_voice.h"
int main(){for(unsigned p=0;p<8;p++){uint64_t e=0;unsigned n=0;for(unsigned f=0;f<15;f++)for(unsigned k=0;k<3;k++){ScriptureVoice v;scripture_reset(&v);scripture_prepare(&v,f,p,20,50);for(unsigned i=0;i<8192;i++){int32_t y=scripture_tick(&v,0x00800000u<<k);if(i>=1024){e+=(int64_t)y*y;n++;}}}printf("%u %.4f\n",p,(double)e/n);}}
