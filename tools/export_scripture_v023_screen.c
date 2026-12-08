#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static void save(const char *path){FILE *f=fopen(path,"wb");assert(f);fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
int main(void){RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.show_battery=1;v.battery=100;v.main_wave=1;v.script_human=60;v.script_rate=100;v.k[3]=SCRIPTURE_SING;v.phrase_open=1;v.phrase_mask=7;v.phrase_slot=1;v.phrase_active=0;strcpy(v.phrase_text,"WE ARE NOT ALONE");unsigned cases=0;for(unsigned i=0;i<8;i++)for(unsigned n=0;n<6;n++){v.phrase_slot=i;v.phrase_notice=n;ru_render(&v);for(unsigned y=179;y<185;y++)for(unsigned x=0;x<240;x++){unsigned j=y*240+x;assert(!(ru_bits[j>>3]&(128u>>(j&7))));}cases++;}v.phrase_slot=1;v.phrase_notice=4;ru_render(&v);save("/tmp/scr023-confirm.pgm");v.phrase_notice=5;v.phrase_mask=5;ru_render(&v);save("/tmp/scr023-deleted.pgm");printf("PASS %u phrase bank UI states\n",cases);return 0;}
