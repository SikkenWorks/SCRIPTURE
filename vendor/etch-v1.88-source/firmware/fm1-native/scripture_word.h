/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_WORD_H
#define SCRIPTURE_WORD_H
#include <stdint.h>
/* All times in milliseconds, link and sustain in percent. No flash ABI change. */
typedef struct {uint8_t enabled,attack,decay,sustain,release,phone_xfade,word_xfade,link,legato_gap,syll_in,syll_out,sib_configured,sib_level,sib_soft,sib_in,sib_out;} ScriptureWordSettings;
static const ScriptureWordSettings scripture_word_default={1,8,35,95,24,24,40,100,25,24,24,1,65,35,8,16};
typedef struct {
 ScriptureWordSettings settings;
 uint16_t attack,decay,release,attack_step,decay_step,release_step,sustain,link,word_tail,word_tail_step,gap_samples,syll_in_samples,syll_out_samples,syll_in_step,syll_out_step;
 uint16_t sib_in_samples,sib_out_samples,sib_in_step,sib_out_step,sib_level_q8,sib_soft_q8;
 uint32_t age,left;
 int32_t gain,target,start,release_from;
 uint8_t active,joined,next_join,held,releasing,manual,initialized,syllable_unit;
} ScriptureWordEnvelope;
static inline uint16_t scripture_word_samples(uint8_t ms){return (uint16_t)((uint32_t)ms*441u/10u);}
static inline uint16_t scripture_word_step(uint16_t samples){return samples?(uint16_t)((32768u+samples-1u)/samples):32768u;}
static inline void scripture_word_configure(ScriptureWordEnvelope *w,ScriptureWordSettings q){
 if(!q.sib_configured){q.sib_configured=1;q.sib_level=65;q.sib_soft=35;q.sib_in=8;q.sib_out=16;}
 if(q.sib_level>100u)q.sib_level=100u;if(q.sib_soft>100u)q.sib_soft=100u;if(q.sib_in>100u)q.sib_in=100u;if(q.sib_out>100u)q.sib_out=100u;
 if(q.sustain>100u)q.sustain=100u;if(q.link>100u)q.link=100u;
 if(q.phone_xfade>100u)q.phone_xfade=100u;if(q.word_xfade>100u)q.word_xfade=100u;if(q.legato_gap>100u)q.legato_gap=100u;if(q.syll_in>100u)q.syll_in=100u;if(q.syll_out>100u)q.syll_out=100u;
 if(w->initialized&&w->settings.enabled==q.enabled&&w->settings.attack==q.attack&&w->settings.decay==q.decay&&w->settings.sustain==q.sustain&&w->settings.release==q.release&&w->settings.phone_xfade==q.phone_xfade&&w->settings.word_xfade==q.word_xfade&&w->settings.link==q.link&&w->settings.legato_gap==q.legato_gap&&w->settings.syll_in==q.syll_in&&w->settings.syll_out==q.syll_out&&w->settings.sib_configured==q.sib_configured&&w->settings.sib_level==q.sib_level&&w->settings.sib_soft==q.sib_soft&&w->settings.sib_in==q.sib_in&&w->settings.sib_out==q.sib_out)return;
 w->settings=q;w->sib_in_samples=scripture_word_samples(q.sib_in);w->sib_out_samples=scripture_word_samples(q.sib_out);w->sib_in_step=scripture_word_step(w->sib_in_samples);w->sib_out_step=scripture_word_step(w->sib_out_samples);w->sib_level_q8=(uint16_t)((q.sib_level*256u+50u)/100u);w->sib_soft_q8=(uint16_t)((q.sib_soft*256u+50u)/100u);w->attack=scripture_word_samples(q.attack);w->decay=scripture_word_samples(q.decay);w->release=scripture_word_samples(q.release);
 w->attack_step=scripture_word_step(w->attack);w->decay_step=scripture_word_step(w->decay);w->release_step=scripture_word_step(w->release);w->word_tail=scripture_word_samples(q.word_xfade);w->word_tail_step=scripture_word_step(w->word_tail);w->gap_samples=scripture_word_samples(q.legato_gap);
 w->syll_in_samples=scripture_word_samples(q.syll_in);w->syll_out_samples=scripture_word_samples(q.syll_out);w->syll_in_step=scripture_word_step(w->syll_in_samples);w->syll_out_step=scripture_word_step(w->syll_out_samples);
 w->sustain=(uint16_t)((uint32_t)q.sustain*32768u/100u);w->link=(uint16_t)((uint32_t)w->sustain*q.link/100u);
 if(!w->initialized){w->gain=w->target=0;w->initialized=1;}
}
static inline int32_t scripture_word_lerp(int32_t a,int32_t b,uint32_t amount){if(amount>32768u)amount=32768u;return a+((b-a)*(int32_t)amount>>15);}
static inline void scripture_word_begin(ScriptureWordEnvelope *w,uint32_t samples,uint8_t joined,uint8_t next_join,uint8_t manual){
 if(!w->settings.enabled)return;
 w->start=joined?w->gain:0;w->age=0;w->left=samples;w->active=1;w->joined=joined;w->next_join=next_join;w->releasing=0;w->manual=manual;w->syllable_unit=0;
 /* Do not reset the running gain; the sample-rate slew is continuous even on a retrigger. */
}
static inline uint16_t scripture_word_release(const ScriptureWordEnvelope *w){return w->syllable_unit&&w->syll_out_samples>w->release?w->syll_out_samples:w->release;}
static inline uint16_t scripture_word_release_step(const ScriptureWordEnvelope *w){return w->syllable_unit&&w->syll_out_samples>w->release?w->syll_out_step:w->release_step;}
static inline void scripture_word_stop(ScriptureWordEnvelope *w){
 if(w->active&&!w->releasing){w->release_from=w->gain;w->left=scripture_word_release(w);w->releasing=1;w->next_join=0;}
}
static inline int32_t scripture_word_level(const ScriptureWordEnvelope *w,uint8_t hold){
 if(!w->active)return 0;
 if(w->releasing)return scripture_word_release(w)?scripture_word_lerp(0,w->release_from,w->left*(uint32_t)scripture_word_release_step(w)):0;
 uint16_t attack=w->attack,step=w->attack_step;
 if(w->syllable_unit&&w->syll_in_samples>attack){attack=w->syll_in_samples;step=w->syll_in_step;}
 int32_t v=32768;
 if(w->age<attack)v=scripture_word_lerp(w->start,32768,w->age*(uint32_t)step);
 else if(w->age-attack<w->decay)v=scripture_word_lerp(32768,w->sustain,(w->age-attack)*(uint32_t)w->decay_step);
 else v=w->sustain;
 if(!w->manual&&!hold){
  uint16_t tail=w->next_join?w->word_tail:scripture_word_release(w);
  if(tail&&w->left<tail){uint32_t amount=w->left*(uint32_t)(w->next_join?w->word_tail_step:scripture_word_release_step(w));int32_t end=w->next_join?w->link:0;
   v=scripture_word_lerp(end,v,amount);}
 }
 return v;
}
static inline int32_t scripture_word_apply(ScriptureWordEnvelope *w,int32_t sample,uint8_t control,uint8_t hold){
 if(!w->settings.enabled)return sample;
 if(control)w->target=scripture_word_level(w,hold);
 int32_t d=w->target-w->gain;if(d){int32_t step=d/16;w->gain+=step?step:(d>0?1:-1);}
 if(w->active){if(w->age<65536u)w->age++;if(w->releasing){if(w->left)w->left--;else if(!w->gain&&!w->target)w->active=0;}}
 return (sample*w->gain)>>15;
}
#endif
