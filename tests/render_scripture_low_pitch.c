#include <stdio.h>
#include <stdint.h>
#include "scripture_voice.h"
int main(void){for(unsigned n=0;n<3;n++)for(unsigned p=0;p<5;p++){ScriptureVoice v;ScripturePersonality q={1,50,50,0,0,0};scripture_reset(&v);scripture_personality_set(&v,&q);scripture_prepare(&v,p,0,0,50);for(unsigned i=0;i<44100;i++){int32_t y=scripture_tick(&v,0x00400000u<<n);if(i>=22050){int16_t z=y;fwrite(&z,2,1,stdout);}}}return 0;}
