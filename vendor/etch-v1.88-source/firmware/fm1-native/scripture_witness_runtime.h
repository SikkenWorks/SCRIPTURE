/* Foreground-only read of the actual rendered monophonic vocal state.
 * No audio state writes, locking, sample processing or queue allocation. */
#ifndef SCRIPTURE_WITNESS_RUNTIME_H
#define SCRIPTURE_WITNESS_RUNTIME_H
#include "audio_core.h"
#include "scripture_witness_anim.h"
static inline ScrWitnessSample scr_witness_sample(const volatile struct etch_native_audio *a,
 const volatile struct etch_native_controls *c){
 ScrWitnessSample r={0};
 ScriptureRoute route=scripture_route(c->main_wave,c->sub_blend[0],c->scripture_personality.cxs_source);
 if(!(route.human||route.formant)||!a->scripture_mix_q15||!a->voice[0].active||!a->voice[0].env)return r;
 const volatile ScriptureVoice *s=&a->scripture;
 uint8_t phone=s->phone,mode=s->script_mode;
 if(!s->initialized||phone>=SCRIPTURE_SIL||(mode!=SCRIPTURE_MANUAL&&!s->script_active))return r;
 r.age=s->phone_age;r.phone=phone;r.diph=s->diph_done;
 r.closure=(s->kind==1u||s->kind==2u)?(r.age<s->stop_closure?1u:2u):0u;
 r.partial=(uint8_t)(r.diph==1u&&scripture_connected(mode)&&s->script_active&&s->profile<SCRIPTURE_WHISPER);
 /* The ISR can preempt this polling read. If a boundary was crossed, do
  * not combine a previous phoneme with the next phone's timing. */
 if(!a->voice[0].active||!a->scripture_mix_q15||s->phone>=SCRIPTURE_SIL||(s->script_mode!=SCRIPTURE_MANUAL&&!s->script_active))return (ScrWitnessSample){0};
 if(phone!=s->phone||mode!=s->script_mode||r.age>s->phone_age){r.audible=2u;return r;}
 r.audible=1u;return r;
}
#endif
