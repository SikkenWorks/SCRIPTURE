#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "rupture_ui.c"
#include "rupture_eq2.c"
int main(int argc,char **argv){
 ScrMouthAnim a={0}; unsigned changes=0;
 assert(!scr_mouth_update(&a,100u,0)); assert(!scr_mouth_update(&a,100u,1));
 for(unsigned ms=0;ms<83000;ms+=1){
  uint16_t old=a.frame;uint8_t changed=scr_mouth_update(&a,100u+ms,1);
  assert(a.frame==((ms*30u/1000u)%SCR_MOUTH_COUNT));
  assert(changed==(scr_mouth_timeline[old]!=scr_mouth_timeline[a.frame])); changes+=changed;
 }
 scr_mouth_update(&a,90000,0); assert(a.frame==0&&!a.playing);
 scr_mouth_update(&a,0xfffffff0u,1);scr_mouth_update(&a,0x00000054u,1);assert(a.frame==3u);
 const uint8_t pages[]={RU_PAGE_PLAY,RU_PAGE_SHAPE,RU_PAGE_ENV,RU_PAGE_LFO,RU_PAGE_GLIDE};
 unsigned rendered=0;
 for(unsigned k=0;k<sizeof(pages)/sizeof(pages[0]);k++)for(unsigned i=0;i<SCR_MOUTH_COUNT;i++){
  RuState v={0};v.page=pages[k];v.mouth_frame=(uint16_t)i;v.battery=90;v.show_battery=1;
  ru_render_raw(&v);
  assert(scr_mouth_timeline[i]<SCR_MOUTH_UNIQUE);
  for(unsigned y=0;y<30;y++)for(unsigned x=0;x<30;x++){
   unsigned char expected=x>=11&&x<19?scr_mouth_frames[scr_mouth_timeline[i]][y][x-11]:0;
   assert(ru_bits[(50+y)*30+x]==expected);
  }
  if(i==23u&&argc>1){char fn[1024];snprintf(fn,sizeof fn,"%s/page-%u.pgm",argv[1],k);FILE *f=fopen(fn,"wb");assert(f);fprintf(f,"P5\n240 240\n255\n");for(unsigned j=0;j<57600;j++)fputc(ru_bits[j>>3]&(128u>>(j&7))?255:0,f);fclose(f);}
  rendered++;
 }
 printf("PASS %u native rendered frames, %u changed frames in 83 seconds, clock wrap, idle and looping\n",rendered,changes);
 return 0;
}
