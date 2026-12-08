/* Render the real native boot frames to stdout; color frames as RGB888 decoded from RGB565. */
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
int main(void){RuState v={0};v.page=RU_PAGE_LOADING;static uint8_t idx[11520];
 for(unsigned frame=0;frame<RU_INTRO_FRAMES;frame++){v.boot_step=frame+1;ru_render(&v);
 if(frame<RU_INTRO_LOGO_COUNT){if(ru_intro_logo_pending!=frame+1)return 2;for(unsigned b=0;b<5;b++){ru_intro_unpack(ru_intro_logo_offsets[frame*5+b],idx,sizeof idx);for(unsigned i=0;i<sizeof idx;i++){uint16_t w=ru_intro_palettes[frame*256+idx[i]];w=(w>>8)|(w<<8);uint8_t rgb[3]={(uint8_t)(((w>>11)&31)<<3),(uint8_t)(((w>>5)&63)<<2),(uint8_t)((w&31)<<3)};fwrite(rgb,1,3,stdout);}}}
 else {if(ru_intro_logo_pending)return 3;for(unsigned i=0;i<57600;i++){uint8_t p=(ru_bits[i>>3]&(128u>>(i&7)))?255:0;uint8_t rgb[3]={p,p,p};fwrite(rgb,1,3,stdout);}}
 }return 0;}
