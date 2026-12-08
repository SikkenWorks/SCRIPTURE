/* Native screen export, no external artwork. */
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/scripture_text.h"
int main(int argc,char **argv){
 if(argc!=3)return 1;RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.main_wave=1;v.sub_blend=75;
 ScriptureScript script={0};if(scripture_compile("WE ARE NOT ALONE",&script)>1)return 3;
 v.k[0]=2;v.k[1]=script.phone[1];v.k[2]=script.duration[1]*10;v.k[3]=SCRIPTURE_WORD;
 for(int i=0;i<8;i++)v.script_phone[i]=script.phone[i];v.script_loop=2;v.script_rate=125;v.script_text_edit=argv[2][0]=='1';v.script_key=7;v.script_cursor=16;
 const char *t="WE ARE NOT ALONE";for(int i=0;t[i];i++)v.script_text[i]=t[i];
 ru_render(&v);FILE *f=fopen(argv[1],"wb");if(!f)return 2;fprintf(f,"P5\n240 240\n255\n");
 for(uint32_t i=0;i<240u*240u;i++){uint8_t px=(ru_bits[i>>3]&(0x80u>>(i&7u)))?255:0;fwrite(&px,1,1,f);}fclose(f);return 0;
}
