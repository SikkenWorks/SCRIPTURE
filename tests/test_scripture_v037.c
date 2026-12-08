/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
static void stable(ScriptureVoice *v){for(unsigned j=0;j<3;j++){assert(v->current[j].r>0&&v->current[j].r<16384);assert(v->current[j].a>0&&v->current[j].a<16384+v->current[j].r);}}
int main(void){
 unsigned isolated=0,pairs=0,edges=0;
 for(unsigned mode=0;mode<8;mode++)for(unsigned p=0;p<8;p++)for(unsigned dh=0;dh<2;dh++)for(unsigned art=0;art<=100;art+=50)for(unsigned source=0;source<3;source++)for(unsigned pitch=0;pitch<3;pitch++){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:mode;
  ScripturePersonality q=scripture_personality_default;q.articulation=art;scripture_personality_set(&v,&q);
  scripture_prepare(&v,dh?18:33,p,25,65);v.cxs_source_target=source*128u;
  int voiced=dh&&p!=SCRIPTURE_WHISPER;
  assert(v.target_voiced_q8==(voiced?175:0)*256);assert(v.target_noise_q8==(voiced?10:16)*256);assert(v.target_direct_q8==(voiced?32:65)*256);
  assert(v.kind==0&&scripture_dental_color(v.noise_shape));
  int64_t energy=0;for(unsigned i=0;i<2048;i++){
   int32_t x=scripture_tick_source(&v,12740058u<<pitch,(i&31u)*512-8192);assert(x>=-30000&&x<=30000);stable(&v);if(i>=1024)energy+=(int64_t)x*x;
  }
  assert(energy>1024*100);isolated++;
 }
 /* All vowel contexts and connected/grouped modes; scripted timing intact.
  * Check the real two-phone scheduler, not just the static target table. */
 for(unsigned mode=SCRIPTURE_ONCE;mode<=SCRIPTURE_SING;mode++)for(unsigned p=0;p<8;p++)for(unsigned dh=0;dh<2;dh++)for(unsigned vowel=0;vowel<15;vowel++)for(unsigned reverse=0;reverse<2;reverse++){
  if(mode==SCRIPTURE_STEP)continue;
  ScriptureScript sc={0};memset(sc.phone,SCRIPTURE_END,sizeof sc.phone);sc.mode=mode;sc.rate=200;sc.phone[reverse]=dh?18:33;sc.phone[!reverse]=vowel;sc.duration[0]=sc.duration[1]=5;sc.boundary[1]=3;
  ScriptureVoice v;scripture_reset(&v);scripture_word_configure(&v.word,scripture_word_default);scripture_script_prepare(&v,&sc,0,p,25,65);
  unsigned seen=0;for(unsigned i=0;i<2500;i++){scripture_script_tick(&v,&sc,1);if(v.script_done)break;
   if(v.script_pos==1)seen=1;
   int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);stable(&v);
  }assert(seen&&(mode==SCRIPTURE_LOOP||v.script_done));pairs++;
 }
 /* Both directions of noise color transition, in every mode/profile. */
 for(unsigned mode=0;mode<8;mode++)for(unsigned p=0;p<8;p++)for(unsigned dh=0;dh<2;dh++)for(unsigned other=0;other<39;other++)for(unsigned rev=0;rev<2;rev++){
  unsigned f=rev?other:(dh?18:33),t=rev?(dh?18:33):other;if(f==t)continue;
  ScriptureVoice v;scripture_reset(&v);v.script_mode=mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:mode;scripture_prepare(&v,f,p,25,65);
  for(unsigned i=0;i<64;i++)scripture_tick(&v,0x01600000u);
  unsigned expect=scripture_color_crossfade(v.script_mode,p,v.noise_shape,scripture_noise_shape_mode(t,v.script_mode,p))&&(v.scaled_noise||v.scaled_direct);
  scripture_select(&v,t,p);assert(v.noise_shape_left==(expect?128:0));for(unsigned i=0;i<128;i++){int32_t x=scripture_tick(&v,0x01600000u);assert(x>=-30000&&x<=30000);stable(&v);}
  assert(!v.noise_shape_left);edges++;
 }
 printf("PASS %u dental source/mode/profile/pitch/ART cases; %u scheduled dental-vowel pairs; %u boundary cases\n",isolated,pairs,edges);
 return 0;
}
