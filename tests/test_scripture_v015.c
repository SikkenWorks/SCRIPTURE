/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "scripture_voice.h"
#include "scripture_text.h"
static void fallback(const char *text, const uint8_t *phones,unsigned len){
 ScriptureScript s={0};unsigned pos=0;assert(scripture_fallback(&s,&pos,text));assert(pos==len);assert(!memcmp(s.phone,phones,len));
 unsigned stress=0;for(unsigned i=0;i<pos;i++)stress+=s.stress[i]==2;assert(stress==1);
}
static void breath(unsigned profile,unsigned rate,unsigned mode,unsigned humanize){
 ScriptureScript s={0};ScriptureVoice v;ScripturePersonality p=scripture_personality_default;p.humanize=humanize;p.vibrato=0;
 assert(scripture_compile("HELLO, WORLD.",&s)==0);s.mode=mode;s.rate=rate;
 scripture_reset(&v);scripture_personality_set(&v,&p);scripture_script_prepare(&v,&s,0,profile,50,50);
 unsigned internal=0,terminal=0;
 for(unsigned i=0;i<441000;i++){
  scripture_script_tick(&v,&s,1);int32_t y=scripture_tick(&v,0x01600000u);assert(y>=-30000&&y<=30000);
  if(v.pause_breath_gain){assert(v.phone==SCRIPTURE_SIL&&v.script_active&&v.script_left>240u);if(s.phone[v.script_pos+1]==SCRIPTURE_END)terminal++;else internal++;}
  if(v.script_done)break;
 }
 assert(v.script_done&&!v.pause_breath_gain);assert(!terminal);assert((internal>0)==(humanize!=0&&mode==SCRIPTURE_PHRASE));
 for(unsigned i=0;i<4096;i++)scripture_tick(&v,0x01600000u);assert(!scripture_tick(&v,0x01600000u));
}
int main(void){
 const uint8_t a[]={26,9,32},b[]={29,3,28},c[]={32,14,25},d[]={15,6,32,0,24},e[]={29,12,25,37},f[]={19,12,23,30};
 fallback("KNITE",a,3);fallback("WROPE",b,3);fallback("TUMB",c,3);fallback("BOTLE",d,5);fallback("RIMS",e,4);fallback("FIX",f,4);
 for(unsigned p=0;p<8;p++)for(unsigned rate=50;rate<=200;rate+=50){breath(p,rate,SCRIPTURE_PHRASE,100);breath(p,rate,SCRIPTURE_PHRASE,0);breath(p,rate,SCRIPTURE_WORD,100);}
 /* Directly verify vowel destination targets and anticipatory nasality. */
 const uint8_t diphs[]={3,8,9,11,13},ends[]={4,14,12,12,12};
 for(unsigned p=0;p<8;p++)for(unsigned j=0;j<5;j++){
  ScriptureVoice v;scripture_reset(&v);scripture_prepare(&v,diphs[j],p,20,50);for(unsigned i=0;i<4500;i++)scripture_tick(&v,0x00b00000u);
  assert(v.diph_done&&v.target_phone==ends[j]);}
 for(unsigned p=0;p<8;p++)for(unsigned ph=25;ph<=27;ph++){
  ScriptureVoice v;scripture_reset(&v);scripture_prepare(&v,ph,p,20,50);uint64_t energy=0;for(unsigned i=0;i<8192;i++){int32_t y=scripture_tick(&v,0x00b00000u);energy+=(int64_t)y*y;assert(v.nasal_mix>=0&&v.nasal_mix<=256);}assert(v.nasal_mix==256&&energy>10000);}
 /* Check distinct articulators and R reinforcement. */
 assert(scripture_noise_shape(30)!=scripture_noise_shape(31));assert(scripture_noise_shape(31)!=scripture_noise_shape(16));assert(scripture_noise_shape(33)!=scripture_noise_shape(30));
 for(unsigned p=0;p<4;p++)assert(scripture_base_band(p,29,2).b==365);
 puts("PASS 6 fallback rule fixtures, 96 breath/profile/rate/mode cases, 40 diphthong destinations, 24 nasal cases and consonant articulators");return 0;
}
