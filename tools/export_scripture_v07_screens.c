/* Native screen export, no external artwork. */
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(int argc,char **argv){
 if(argc!=3)return 1;RuState v={0};v.main_wave=1;v.sub_blend=75;
 if(argv[2][0]=='1'){v.page=RU_PAGE_CHARACTER;v.k[0]=62;v.k[1]=80;v.k[2]=35;v.k[3]=45;v.script_roughness=28;v.script_cxs_source=1;}
 else {v.page=RU_PAGE_VOICE;v.k[0]=0;v.k[1]=6;v.k[2]=20;v.k[3]=50;}
 ru_render(&v);FILE *f=fopen(argv[1],"wb");if(!f)return 2;fprintf(f,"P5\n240 240\n255\n");
 for(uint32_t i=0;i<240u*240u;i++){uint8_t px=(ru_bits[i>>3]&(0x80u>>(i&7u)))?255:0;fwrite(&px,1,1,f);}fclose(f);return 0;
}
