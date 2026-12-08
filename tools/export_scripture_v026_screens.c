#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static void save(const char *path,RuState *v){ru_render(v);FILE *f=fopen(path,"wb");if(!f)return;fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
int main(void){RuState v={0};v.show_battery=1;v.battery=100;v.main_wave=1;v.script_human=100;v.script_formant=0;v.page=RU_PAGE_VOICE;v.k[0]=0;v.k[1]=0;v.k[2]=30;v.k[3]=50;save("/tmp/scr026-mute.pgm",&v);v.script_human=0;v.script_formant=100;save("/tmp/scr026-cxs.pgm",&v);v.page=RU_PAGE_VOICE_RESERVED;v.script_rate=100;v.script_loop=3;v.script_profile=0;v.phrase_active=255;strcpy(v.script_text,"WE ARE NOT ALONE");v.k[3]=SCRIPTURE_SYLLABLE;v.script_human=100;v.script_formant=0;save("/tmp/scr026-syll.pgm",&v);v.k[3]=SCRIPTURE_WORD;v.script_human=50;v.script_formant=50;save("/tmp/scr026-word.pgm",&v);return 0;}
