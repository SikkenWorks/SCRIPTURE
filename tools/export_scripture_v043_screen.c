#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(void){RuState v={0};v.show_battery=1;v.battery=100;v.main_wave=1;v.page=RU_PAGE_FX;v.word_tab=3;v.k[0]=65;v.k[1]=35;v.k[2]=8;v.k[3]=16;ru_render(&v);printf("P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,stdout);return 0;}
