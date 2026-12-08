/* Native SCRIPT screen with SING and HOLD selected. */
#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(void){RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.show_battery=1;v.battery=100;v.main_wave=1;v.script_human=100;v.script_profile=1;v.script_rate=100;v.script_loop=2;v.k[0]=1;v.k[1]=30;v.k[2]=80;v.k[3]=SCRIPTURE_SING;strcpy(v.script_text,"SING WITH ME");uint8_t ph[]={30,12,27,35,12,33,25,2};memcpy(v.script_phone,ph,8);ru_render(&v);printf("P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)putchar(ru_bits[j>>3]&(128u>>(j&7))?255:0);return 0;}
