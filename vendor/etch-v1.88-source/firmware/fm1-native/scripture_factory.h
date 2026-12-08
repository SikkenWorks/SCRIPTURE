/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_FACTORY_H
#define SCRIPTURE_FACTORY_H
#include "scripture_memory.h"
#include "scripture_text.h"
enum {SCRIPTURE_FACTORY_COUNT=8};
/* ROM-only templates. No persistent slot is occupied until normal SAVE. */
static inline int scripture_factory_make(uint8_t index,uint8_t revision,ScriptureMemory *m){
 static const struct {const char *text;uint8_t profile,mix,source,sustain,rate,breath,rough;} presets[]={
 {"HELLO WORLD",0,100,0,3,100,18,0},
 {"WE ARE NOT ALONE",1,100,0,0,85,18,0},
 {"SING WITH ME",2,100,0,2,90,25,0},
 {"I AM ALIVE",3,100,0,2,95,20,0},
 {"SPEAK TO ME",4,75,0,0,105,22,55},
 {"IN THE DARK",5,100,0,2,80,65,0},
 {"DO NOT LOOK BACK",6,100,0,3,90,85,0},
 {"SPEAK SING DISTORT",7,65,1,1,110,25,70}};
 if(index>=SCRIPTURE_FACTORY_COUNT)return 0;
 *m=(ScriptureMemory){0};m->script.revision=revision;
 for(unsigned i=0;presets[index].text[i];i++)m->text[i]=presets[index].text[i];
 if(scripture_compile(m->text,&m->script)>1)return 0;
 m->script.mode=SCRIPTURE_PHRASE;scripture_set_sustain(&m->script,presets[index].sustain);m->script.rate=presets[index].rate;
 m->personality=scripture_personality_default;m->personality.cxs_source=presets[index].source;m->personality.roughness=presets[index].rough;
 m->profile=presets[index].profile;m->blend=presets[index].mix;m->breath=presets[index].breath;m->tone=50;m->enabled=1;
 return scripture_memory_valid(m);
}
#endif
