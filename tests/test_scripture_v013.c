#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_text.h"
#include "scripture_voice.h"
#include "scripture_memory.h"
int main(void){
 for(unsigned h=0;h<=100;h++)for(unsigned f=0;f<=100;f++){
  ScriptureRoute r=scripture_route(1,h,f+2);assert(r.human==h&&r.formant==f);
  unsigned w=h*100+(100-h)*f;assert(scripture_route_weight(r)==w*32768u/10000u);assert(scripture_route_source(r)<=256);
  if(!h&&f)assert(scripture_route_source(r)==256);if(h==100||!f)assert(scripture_route_source(r)==0);
  assert(scripture_route_weight(scripture_route(0,h,f+2))==0);
 }
 for(unsigned v=0;v<=100;v++){assert(scripture_route(1,v,0).human==v);assert(scripture_route(1,v,1).formant==v);}
 ScriptureMemory m={0},out; m.personality=scripture_personality_default;m.enabled=1;m.blend=35;m.personality.cxs_source=79;strcpy(m.text,"HELLO WORLD");assert(scripture_compile(m.text,&m.script)==0);m.script.phone[1]=5;
 ScriptureScript before=m.script;assert(scripture_commit_text(m.text,m.text,&m.script,0,100,0)==0);assert(!memcmp(before.phone,m.script.phone,sizeof before.phone));
 before=m.script;assert(scripture_commit_text(m.text,"123",&m.script,0,100,0)==2);assert(!memcmp(&before,&m.script,sizeof before));
 assert(scripture_commit_text(m.text,"HELLO, WORLD!",&m.script,0,100,0)==0);unsigned n=0,pauses=0,words=0;for(;m.script.phone[n]<SCRIPTURE_END;n++){pauses+=m.script.phone[n]==SCRIPTURE_SIL;words+=!!(m.script.boundary[n]&SCRIPTURE_WORD_END);}assert(pauses==2&&words==2);
 strcpy(m.text,"HELLO, WORLD!");ScripturePackedMemory pack;assert(scripture_memory_pack(&pack,&m));scripture_memory_unpack(&out,&pack);assert(out.personality.cxs_source==79&&out.blend==35);
 char t[64]="HI";uint8_t cursor=2;scripture_text_key(t,&cursor,32);assert(!strcmp(t,"HI?"));
 ScriptureVoice voice;scripture_reset(&voice);scripture_prepare(&voice,0,0,20,50);voice.cxs_source_target=173;for(int i=0;i<200;i++)scripture_tick_source(&voice,0x01600000,i%2?10000:-10000);assert(voice.cxs_source_mix==173);voice.cxs_source_target=0;for(int i=0;i<200;i++)scripture_tick_source(&voice,0x01600000,0);assert(!voice.cxs_source_mix);
 puts("PASS 10,201 independent routes, legacy route decoding, text roundtrip, transactional rejection, punctuation, packed storage and odd source slew");return 0;
}
