#include "scripture_voice.h"
#include <assert.h>
#include <stdio.h>
int main(void){ScriptureVoice s;scripture_reset(&s);for(unsigned n=0;n<100;n++){scripture_prepare(&s,n%5,n%4,n%101,(n*11)%101);for(unsigned i=0;i<16384;i++){int32_t v=scripture_tick(&s,0x100000u+(n*2000000u));assert(v>=-30000&&v<=30000);}}puts("PASS new formant kernel UBSan: 1,638,400 samples");}
