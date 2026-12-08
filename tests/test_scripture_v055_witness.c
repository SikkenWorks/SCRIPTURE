/* Native pixel and real engine state regression, no hardware access. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "rupture_ui.c"
#include "scripture_witness_runtime.h"
#include "scripture_text.h"
#include "rupture_eq2.c"
static struct etch_native_audio a;
static struct etch_native_controls c;
static int16_t pcm[256];
static ScrWitnessAnim anim;
static void block(void){etch_native_render_stereo(&a,&c,0,pcm,128);}
static void setup(unsigned mode,unsigned route,unsigned profile,unsigned sustain){
 etch_native_reset(&a);memset(&c,0,sizeof c);scr_witness_reset(&anim);
 etch_fx_defaults(&c.fx_settings);c.mono_mode=1;c.gain=21000;c.cutoff=32767;c.env_enabled=1;c.sustain_level=30000;c.attack_step=0x20000000u;c.decay_step=0x800000;c.release_step=0x7fff0000u;c.cxs_pressure=58;c.cxs_balance=50;c.cxs_memory=52;c.cxs_density=68;c.cxs_edge=50;c.live_bend_q16=65536;c.note_bend_range=2;c.fx_chain_active=1;ru_chain_clear(&c.fx_chain);
 c.main_wave=route!=0;c.sub_blend[0]=route==1?100:route==3?40:0;c.sub_octave[0]=profile;c.sub_drift[0]=65;
 c.scripture_personality=scripture_personality_default;c.scripture_personality.cxs_source=SCRIPTURE_DIRECT_SOURCE+(route==2?100:route==3?60:0);c.scripture_word=scripture_word_default;
 assert(scripture_compile(mode==SCRIPTURE_SING?"SEE":"WE ARE NOT ALONE. FIVE BRIGHT STARS!",&c.scripture_script)<=1);
 c.scripture_script.mode=mode;c.scripture_script.rate=100;c.scripture_script.sustain=sustain;c.scripture_script.loop=mode==SCRIPTURE_LOOP;
 c.sub_type[0]=2;
}
static void check_sample(ScrWitnessSample s){
 uint8_t before=anim.frame;uint8_t changed=scr_witness_update(&anim,s);
 assert(changed==(before!=anim.frame));assert(anim.frame<SCR_WITNESS_COUNT);
 if(!s.audible||s.phone>=SCRIPTURE_SIL)assert(anim.frame==0);
 else if(s.audible==1u)assert(anim.frame>0);
}
int main(int argc,char **argv){
 unsigned frames=0;uint64_t state_checks=0;
 FILE *out=argc>1?fopen(argv[1],"wb"):0;if(argc>1)assert(out);
 const uint8_t pages[]={RU_PAGE_PLAY,RU_PAGE_SHAPE,RU_PAGE_ENV,RU_PAGE_LFO,RU_PAGE_GLIDE};
 for(unsigned k=0;k<sizeof pages;k++)for(unsigned i=0;i<SCR_WITNESS_COUNT;i++){
  RuState v={0};v.page=pages[k];v.witness_frame=i;v.show_battery=1;v.battery=90;ru_render_raw(&v);
  for(unsigned y=0;y<30;y++)for(unsigned x=0;x<30;x++){
   unsigned char expected=x>=SCR_WITNESS_XBYTE&&x<SCR_WITNESS_XBYTE+SCR_WITNESS_BYTES?scr_witness_frames[i][y][x-SCR_WITNESS_XBYTE]:0;
   assert(ru_bits[(50+y)*30+x]==expected);
  }
  if(out)assert(fwrite(ru_bits,7200,1,out)==1);frames++;
 }
 if(out)fclose(out);
 for(unsigned p=0;p<39;p++)for(unsigned age=0;age<5000;age+=441){
  check_sample((ScrWitnessSample){age,1,p,0,0,0});
  check_sample((ScrWitnessSample){age,1,p,1,1,0});
  check_sample((ScrWitnessSample){age,1,p,0,0,1});
  check_sample((ScrWitnessSample){age,1,p,0,0,2});
  check_sample((ScrWitnessSample){0});assert(!anim.frame);
 }
 unsigned audible=0,silent=0,dry=0,hold=0,diph=0,finished=0;
 for(unsigned mode=0;mode<8;mode++)for(unsigned route=0;route<4;route++)for(unsigned profile=0;profile<8;profile++){
  setup(mode,route,profile,mode==SCRIPTURE_SING?SCRIPTURE_SUSTAIN_HOLD:SCRIPTURE_SUSTAIN_NORMAL);
  block();check_sample(scr_witness_sample(&a,&c));assert(anim.frame==0);etch_native_midi(&a,0x90,50,115);
  for(unsigned n=0;n<1150;n++){
   if(n==800)c.main_wave=0; /* dry while still held */
   if(n==850)c.main_wave=route!=0;
   if(n==960)etch_native_midi(&a,0x80,50,0);
   block();if(n%3)continue;
   struct etch_native_audio saved=a;ScrWitnessSample s=scr_witness_sample(&a,&c);check_sample(s);assert(!memcmp(&saved,&a,sizeof a));state_checks++;
   if(!c.main_wave){assert(!s.audible&&!anim.frame);dry++;}
   else if(s.audible){assert(a.scripture.phone==s.phone);assert(s.closure==((a.scripture.kind==1||a.scripture.kind==2)?(a.scripture.phone_age<a.scripture.stop_closure?1:2):0));assert(a.scripture_mix_q15);assert(a.voice[0].active);audible++;diph+=s.diph!=0;hold+=a.scripture.hold_latched!=0;}
   else {assert(!anim.frame);if(a.scripture.phone==SCRIPTURE_SIL)silent++;if(a.scripture.script_done)finished++;}
  }
 }
 fprintf(stderr,"audible %u SIL %u dry %u HOLD %u diphthong %u finished %u\n",audible,silent,dry,hold,diph,finished);
 assert(audible&&silent&&dry&&hold&&diph&&finished);
 /* Invalid snapshot must not cause a neutral flash. */
 scr_witness_reset(&anim);check_sample((ScrWitnessSample){0,1,0,0,0});uint8_t saved=anim.frame;assert(!scr_witness_update(&anim,(ScrWitnessSample){0,2,0,0,0})&&anim.frame==saved);
 printf("PASS %u native rendered frames; %llu real-engine UI snapshots; audible %u SIL %u dry %u HOLD %u diphthong %u finished %u\n",frames,(unsigned long long)state_checks,audible,silent,dry,hold,diph,finished);
 return 0;
}
