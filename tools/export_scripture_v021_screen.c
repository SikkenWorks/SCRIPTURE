#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static void save(const char *path,RuState *v){ru_render(v);FILE *f=fopen(path,"wb");if(!f)return;fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
int main(void){RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.show_battery=1;v.battery=100;v.main_wave=1;v.script_human=60;v.script_rate=100;v.k[3]=SCRIPTURE_SING;v.phrase_open=1;v.phrase_mask=7;v.phrase_slot=1;v.phrase_active=0;strcpy(v.phrase_text,"WE ARE NOT ALONE");save("/tmp/scr021-bank.pgm",&v);v.phrase_open=0;v.phrase_active=1;strcpy(v.script_text,"WE ARE NOT ALONE");v.script_phone[0]=35;v.script_phone[1]=2;v.script_phone[2]=SCRIPTURE_END;save("/tmp/scr021-script.pgm",&v);return 0;}
