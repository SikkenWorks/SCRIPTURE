/* UI-only regression, compatible with historical host screen test runners. */
#include <assert.h>
#include <stdio.h>
#include "rupture_ui.c"
#include "rupture_eq2.c"
int main(void){
 ScrMouthAnim a={0};unsigned count=0;
 for(unsigned p=0;p<39;p++){
  scr_mouth_reset(&a);scr_mouth_update(&a,(ScrMouthSample){0,1,p,0,0});assert(a.frame==scr_mouth_phone[p][0]);
  scr_mouth_update(&a,(ScrMouthSample){441000,1,p,1,0});assert(a.frame==scr_mouth_phone[p][1]);
  assert(scr_mouth_update(&a,(ScrMouthSample){0})==1u);assert(!a.frame);
 }
 const uint8_t pages[]={RU_PAGE_PLAY,RU_PAGE_SHAPE,RU_PAGE_ENV,RU_PAGE_LFO,RU_PAGE_GLIDE};
 for(unsigned k=0;k<sizeof pages;k++)for(unsigned i=0;i<SCR_MOUTH_COUNT;i++){
  RuState v={0};v.page=pages[k];v.mouth_frame=i;ru_render_raw(&v);
  for(unsigned y=0;y<30;y++)for(unsigned x=0;x<30;x++){
   unsigned char expected=x>=SCR_MOUTH_XBYTE&&x<SCR_MOUTH_XBYTE+SCR_MOUTH_BYTES?scr_mouth_frames[i][y][x-SCR_MOUTH_XBYTE]:0;
   assert(ru_bits[(50+y)*30+x]==expected);
  }count++;
 }
 printf("PASS %u native mouth frame renders and 39 phoneme pose pairs\n",count);return 0;
}
