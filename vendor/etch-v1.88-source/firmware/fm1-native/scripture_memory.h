/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_MEMORY_H
#define SCRIPTURE_MEMORY_H
#include "scripture_phonemes.h"
/* All fields are bytes: explicit stable on-flash record. Runtime revision is
 * refreshed on recall and never used as a validity marker. */
typedef struct {
 ScriptureScript script;
 ScripturePersonality personality;
 char text[SCRIPTURE_TEXT_MAX+1];
 uint8_t enabled,phone,profile,breath,tone,blend;
} ScriptureMemory;
_Static_assert(sizeof(ScriptureMemory)==466u,"SCRIPTURE record ABI");
static inline int scripture_memory_valid(const ScriptureMemory *m){
 const ScriptureScript *s=&m->script;const ScripturePersonality *p=&m->personality;
 if(m->enabled>1||m->phone>=SCRIPTURE_PHONEME_COUNT||m->profile>=SCRIPTURE_PROFILE_COUNT||m->breath>100||m->tone>100||m->blend>100||p->configured!=1||p->throat>100||p->articulation>100||p->humanize>100||p->vibrato>100||p->roughness>100||p->cxs_source>203||(p->cxs_source>=SCRIPTURE_DIRECT_SOURCE&&(unsigned)m->blend+p->cxs_source-SCRIPTURE_DIRECT_SOURCE>100u))return 0;
 if(s->mode>SCRIPTURE_SING||s->loop>1||s->sustain>SCRIPTURE_SUSTAIN_FINISH||(s->rate&&(s->rate<50||s->rate>200)))return 0;
 for(unsigned i=0;i<SCRIPTURE_STEPS;i++)if(s->phone[i]>SCRIPTURE_END||s->duration[i]<3||s->duration[i]>100||s->boundary[i]>3||s->stress[i]>2)return 0;
 for(unsigned i=0;i<=SCRIPTURE_TEXT_MAX;i++){char c=m->text[i];if(!c)return 1;if(c!=' '&&c!='\''&&c!='.'&&c!=','&&c!='!'&&c!='?'&&!(c>='A'&&c<='Z')&&!(c>='a'&&c<='z'))return 0;}
 return 0;
}
/* RAM-only lossless representation. SCR1 on-flash records remain 466 bytes. */
typedef struct {
 /* 41 phones x 4 boundaries x 98 durations x 3 stresses = 48216 states. */
 uint8_t step[SCRIPTURE_STEPS][2];
 uint8_t mode,loop,revision,rate,sustain;
 ScripturePersonality personality;
 char text[SCRIPTURE_TEXT_MAX+1];
 uint8_t enabled,phone,profile,breath,tone,blend;
} ScripturePackedMemory;
_Static_assert(sizeof(ScripturePackedMemory)==274u,"compact RAM record ABI");
static inline int scripture_memory_pack(ScripturePackedMemory *d,const ScriptureMemory *m){
 if(!scripture_memory_valid(m))return 0;
 const ScriptureScript *s=&m->script;
 for(unsigned i=0;i<SCRIPTURE_STEPS;i++){
  uint16_t code=(uint16_t)(s->phone[i]+41u*s->boundary[i]+164u*((s->duration[i]-3u)+98u*s->stress[i]));
  d->step[i][0]=(uint8_t)code;d->step[i][1]=(uint8_t)(code>>8);
 }
 d->mode=s->mode;d->loop=s->loop;d->revision=s->revision;d->rate=s->rate;d->sustain=s->sustain;
 d->personality=m->personality;
 for(unsigned i=0;i<=SCRIPTURE_TEXT_MAX;i++)d->text[i]=m->text[i];
 d->enabled=m->enabled;d->phone=m->phone;d->profile=m->profile;d->breath=m->breath;d->tone=m->tone;d->blend=m->blend;
 return 1;
}
static inline void scripture_memory_unpack(ScriptureMemory *m,const ScripturePackedMemory *d){
 ScriptureScript *s=&m->script;
 for(unsigned i=0;i<SCRIPTURE_STEPS;i++){
  uint16_t code=(uint16_t)(d->step[i][0]|((uint16_t)d->step[i][1]<<8));
  unsigned phon=code%164u, timing=code/164u;
  s->phone[i]=(uint8_t)(phon%41u);s->boundary[i]=(uint8_t)(phon/41u);
  s->duration[i]=(uint8_t)(3u+timing%98u);s->stress[i]=(uint8_t)(timing/98u);
 }
 s->mode=d->mode;s->loop=d->loop;s->revision=d->revision;s->rate=d->rate;s->sustain=d->sustain;
 m->personality=d->personality;
 for(unsigned i=0;i<=SCRIPTURE_TEXT_MAX;i++)m->text[i]=d->text[i];
 m->enabled=d->enabled;m->phone=d->phone;m->profile=d->profile;m->breath=d->breath;m->tone=d->tone;m->blend=d->blend;
}
/* Independent phrase bank, preserving the edited phonetic sequence. */
#define SCRIPTURE_PHRASE_SLOTS 8u
typedef struct {uint8_t mask;ScripturePackedMemory phrase[8];} ScripturePhraseBank;
static inline int scripture_phrase_valid(const ScripturePackedMemory *p){
 for(unsigned i=0;i<SCRIPTURE_STEPS;i++)if((unsigned)(p->step[i][0]|((unsigned)p->step[i][1]<<8))>=48216u)return 0;
 ScriptureMemory m;scripture_memory_unpack(&m,p);
 return m.text[0]&&m.script.phone[0]<SCRIPTURE_END&&scripture_memory_valid(&m);
}
static inline int scripture_phrase_store(ScripturePhraseBank *b,uint8_t slot,const char *text,const ScriptureScript *script){
 if(slot>=8||!text[0]||script->phone[0]>=SCRIPTURE_END)return 0;
 ScriptureMemory m={0};m.script=*script;m.script.revision=0;m.personality=scripture_personality_default;
 for(unsigned i=0;i<=SCRIPTURE_TEXT_MAX;i++){m.text[i]=text[i];if(!text[i])break;}
 if(!scripture_memory_pack(&b->phrase[slot],&m))return 0;
 b->mask|=(uint8_t)(1u<<slot);return 1;
}
/* Delete only a stored slot; never touch the live script or other slots. */
static inline int scripture_phrase_delete(ScripturePhraseBank *b,uint8_t slot){
 if(slot>=SCRIPTURE_PHRASE_SLOTS||!(b->mask&(1u<<slot)))return 0;
 b->mask&=(uint8_t)~(1u<<slot);
 b->phrase[slot]=(ScripturePackedMemory){0};return 1;
}
static inline uint8_t scripture_phrase_delete_press(ScripturePhraseBank *b,uint8_t slot,uint8_t notice){
 if(slot>=SCRIPTURE_PHRASE_SLOTS||!(b->mask&(1u<<slot)))return 2;
 if(notice!=4)return 4;
 return scripture_phrase_delete(b,slot)?5:2;
}
static inline int scripture_phrase_recall(const ScripturePhraseBank *b,uint8_t slot,char *text,ScriptureScript *script){
 if(slot>=8||!(b->mask&(1u<<slot)))return 0;
 ScriptureMemory m;scripture_memory_unpack(&m,&b->phrase[slot]);
 if(!scripture_memory_valid(&m))return 0;
 m.script.mode=script->mode;m.script.loop=script->loop;m.script.rate=script->rate;m.script.sustain=script->sustain;m.script.revision=(uint8_t)(script->revision+1u);
 *script=m.script;for(unsigned i=0;i<=SCRIPTURE_TEXT_MAX;i++)text[i]=m.text[i];return 1;
}
static inline uint8_t scripture_phrase_next(uint8_t mask,uint8_t current,int32_t delta){
 if(!mask||!delta)return current;
 uint8_t count=0;for(unsigned i=0;i<8;i++)if(mask&(1u<<i))count++;
 uint32_t steps=delta>0?(uint32_t)delta:(0u-(uint32_t)delta);
 steps=(steps-1)%count+1;int dir=delta>0?1:7;
 for(unsigned n=0;n<steps;n++){if(current>=8)current=delta>0?7:0;do{current=(uint8_t)((current+dir)&7);}while(!(mask&(1u<<current)));}
 return current;
}
#endif
