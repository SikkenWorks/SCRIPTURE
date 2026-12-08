/* Native pixel-layout test: SCRIPT content stays in non-overlapping bands. */
#include <assert.h>
#include <stdio.h>
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_ui.c"
#include "../vendor/etch-v1.88-source/firmware/fm1-native/rupture_eq2.c"
static unsigned lit(int x,int y){unsigned i=(unsigned)y*240u+(unsigned)x;return !!(ru_bits[i>>3]&(128u>>(i&7)));}
static void empty(int y0,int y1){for(int y=y0;y<=y1;y++)for(int x=0;x<240;x++)assert(!lit(x,y));}
int main(void){
 RuState v={0};v.page=RU_PAGE_VOICE_RESERVED;v.script_advanced=1;v.main_wave=1;v.sub_blend=100;v.k[0]=96;v.k[1]=SCRIPTURE_END;v.k[2]=1000;v.script_window=88;v.project_dirty=1;v.script_status=1;v.knob_focus_visible=1;v.animate=1;
 for(int j=0;j<8;j++)v.script_phone[j]=SCRIPTURE_END;
 unsigned cases=0;
 for(int stress=0;stress<3;stress++)for(int sus=0;sus<4;sus++)for(int mode=0;mode<7;mode++)for(int focus=0;focus<4;focus++){
  v.script_stress=stress;v.script_loop=sus;v.k[3]=mode;v.script_rate=200;v.knob_focus=focus;v.knob_visual[focus]=100;ru_render(&v);
  empty(83,89);empty(91,95);empty(153,159);empty(216,225);empty(227,230);cases++;
 }
 printf("PASS %u native SCRIPT layouts: empty separator rows, long values, focus markers and footer\n",cases);
 return 0;
}
