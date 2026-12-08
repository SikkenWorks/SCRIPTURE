#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static void save(const char *path,RuState *v){ru_render(v);FILE *f=fopen(path,"wb");if(!f)return;fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
int main(void){RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.show_battery=1;v.battery=100;v.main_wave=1;v.script_human=60;v.script_formant=25;v.script_profile=1;v.script_rate=100;v.script_loop=2;v.k[0]=1;v.k[1]=21;v.k[2]=80;v.k[3]=SCRIPTURE_PHRASE;strcpy(v.script_text,"HELLO WORLD");uint8_t ph[]={21,0,24,3,35,10,24,17};memcpy(v.script_phone,ph,8);save("/tmp/scr013-overview.pgm",&v);v.script_text_edit=1;v.script_cursor=11;v.script_key=32;save("/tmp/scr013-text.pgm",&v);v.script_text_edit=0;v.script_advanced=1;save("/tmp/scr013-phones.pgm",&v);v.page=RU_PAGE_VOICE;v.k[0]=0;v.k[1]=1;v.k[2]=20;v.k[3]=50;save("/tmp/scr013-voice.pgm",&v);return 0;}
