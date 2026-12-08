#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static void save(const char *path,RuState *v){ru_render(v);FILE *f=fopen(path,"wb");if(!f)return;fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
int main(void){RuState v={0};v.show_battery=1;v.battery=100;v.main_wave=1;v.page=RU_PAGE_FX;v.k[0]=8;v.k[1]=35;v.k[2]=95;v.k[3]=24;v.word_level=95;save("/tmp/scr040-adsr.pgm",&v);v.word_tab=1;v.k[0]=24;v.k[1]=40;v.k[2]=100;v.k[3]=25;save("/tmp/scr040-word.pgm",&v);v.word_tab=2;v.k[0]=30;v.k[1]=45;v.k[2]=24;v.k[3]=40;save("/tmp/scr040-syll.pgm",&v);v.page=RU_PAGE_VOICE_RESERVED;v.script_text_edit=1;strcpy(v.script_text,"WE ARE NOT ALONE");v.script_cursor=16;v.script_key=0;v.script_rate=100;v.script_loop=3;save("/tmp/scr040-text.pgm",&v);return 0;}
