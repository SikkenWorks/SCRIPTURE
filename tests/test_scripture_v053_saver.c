/* Native UI rendering + bounded clock regression. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "rupture_ui.c"
#include "rupture_eq2.c"
#include "rupture_saver_loop.h"
int main(int argc,char **argv){
 assert(argc==2);FILE *out=fopen(argv[1],"wb");assert(out);
 RuState v={0};v.saver_active=1;v.page=RU_PAGE_PLAY;
 for(unsigned i=0;i<9;i++){
  v.saver_frame=i;memset(ru_bits,0xaa,sizeof ru_bits);ru_render(&v);
  assert(fwrite(ru_bits,1,sizeof ru_bits,out)==sizeof ru_bits);
 }
 /* Same image on every normal page and no stale overlay. */
 for(unsigned page=0;page<RU_PAGE_COUNT;page++)if(page!=RU_PAGE_WELCOME){
  v.page=page;v.preset_popup_visible=1;v.preset_save_stage=1;
  for(unsigned i=0;i<9;i++){
   v.saver_frame=i;ru_render(&v);uint8_t expected[7200];scr_church_render(i,expected);
   assert(!memcmp(expected,ru_bits,sizeof expected));
  }
 }
 fclose(out);v.saver_frame=255;ru_render(&v);assert(!memcmp(ru_bits,scr_church_base,7200));
 uint8_t frame=0;uint32_t last=0;
 for(uint32_t now=0;now<16200;now+=25){ru_saver_step(&frame,&last,now);assert(frame==(now/180)%9);assert(last==now/180*180);}
 last=0xfffffff0u;frame=0;assert(ru_saver_step(&frame,&last,164u)&&frame==1&&last==164u);
 assert(ru_saver_step(&frame,&last,164u+180u*17)&&frame==0);
 puts("PASS 9 exact native frames, all normal pages, wrap/skip/25ms-clock tests");return 0;
}
