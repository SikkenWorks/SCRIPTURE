/* Native SCRIPT stress screen export. */
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(void){RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.main_wave=1;v.sub_blend=75;v.k[0]=2;v.k[1]=0;v.k[2]=130;v.k[3]=SCRIPTURE_SYLLABLE;v.script_stress=2;v.script_rate=100;uint8_t p[8]={21,0,24,3,35,10,24,17};for(unsigned i=0;i<8;i++)v.script_phone[i]=p[i];ru_render(&v);printf("P5\n240 240\n255\n");for(unsigned i=0;i<57600;i++)putchar(ru_bits[i>>3]&(128u>>(i&7))?255:0);return 0;}
