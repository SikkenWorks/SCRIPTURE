/* Native screen export, no external artwork. */
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(int argc,char **argv){
 if(argc!=2)return 1;
 RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.main_wave=1;v.sub_blend=75;v.k[0]=2;v.k[1]=1;v.k[2]=180;v.k[3]=SCRIPTURE_LOOP;
 const uint8_t sample[8]={21,1,24,3,40,40,40,40};for(int i=0;i<8;i++)v.script_phone[i]=sample[i];
 ru_render(&v);FILE *f=fopen(argv[1],"wb");if(!f)return 2;fprintf(f,"P5\n240 240\n255\n");
 for(uint32_t i=0;i<240u*240u;i++){uint8_t px=(ru_bits[i>>3]&(0x80u>>(i&7u)))?255:0;fwrite(&px,1,1,f);}fclose(f);return 0;
}
