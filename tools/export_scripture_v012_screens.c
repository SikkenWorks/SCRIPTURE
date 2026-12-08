/* Native renderer audit: one representative state per page, plus TEXT. */
#include <stdio.h>
#include <string.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(int argc,char **argv){if(argc!=2)return 1;for(unsigned i=0;i<=RU_PAGE_COUNT;i++){
 RuState v={0};v.page=i==RU_PAGE_COUNT?RU_PAGE_VOICE_RESERVED:i;v.show_battery=1;v.battery=100;v.project_dirty=1;v.main_wave=1;v.sub_blend=100;v.k[0]=50;v.k[1]=50;v.k[2]=50;v.k[3]=50;v.seq_length=16;v.seq_bpm=120;v.script_roughness=100;v.script_cxs_source=1;v.script_rate=200;v.script_stress=1;v.script_loop=3;v.script_status=1;v.knob_focus_visible=1;v.knob_focus=0;v.animate=1;v.knob_visual[0]=100;
 if(v.page==RU_PAGE_VOICE_RESERVED){v.k[0]=96;v.k[1]=40;v.k[2]=1000;v.k[3]=6;v.script_window=88;for(unsigned j=0;j<8;j++)v.script_phone[j]=40;}
 if(v.page==RU_PAGE_VOICE){v.k[0]=39;v.k[1]=6;}
 if(i==RU_PAGE_COUNT){v.script_text_edit=1;v.script_cursor=63;v.script_key=28;memset(v.script_text,'W',63);v.script_text[63]=0;}
 ru_render(&v);char path[1024];snprintf(path,sizeof path,"%s/%02u.pgm",argv[1],i);FILE *f=fopen(path,"wb");if(!f)return 2;fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);
 }return 0;}
