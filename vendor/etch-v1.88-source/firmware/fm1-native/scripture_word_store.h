/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_WORD_STORE_H
#define SCRIPTURE_WORD_STORE_H
#include "scripture_word.h"
#include "native_fx.h"
static inline ScriptureWordSettings scripture_word_load(const struct etch_fx_settings *f){
 if(f->reverse_time!=0x5357u||f->reverse_feed!=0x4144u||f->reverse_tone>250u||f->reverse_mix>250u||f->vibrato_rate>100u||f->vibrato_depth>250u||f->vibrato_shape>100u||f->vibrato_mix>100u||f->rotary_rate>100u||f->rotary_depth>100u)return scripture_word_default;
 uint8_t tagged=(uint8_t)(f->rotary_drive>=0x5300u&&f->rotary_drive<=0x5364u&&f->rotary_mix>=0x5900u&&f->rotary_mix<=0x5964u);
 return (ScriptureWordSettings){1,(uint8_t)f->reverse_tone,(uint8_t)f->reverse_mix,(uint8_t)f->vibrato_rate,(uint8_t)f->vibrato_depth,(uint8_t)f->vibrato_shape,(uint8_t)f->vibrato_mix,(uint8_t)f->rotary_rate,(uint8_t)f->rotary_depth,
  (uint8_t)(tagged?f->rotary_drive-0x5300u:f->vibrato_shape),
  (uint8_t)(tagged?f->rotary_mix-0x5900u:f->vibrato_shape),1,
  (uint8_t)(f->wah_sens>=0x6100u&&f->wah_sens<=0x6164u?f->wah_sens-0x6100u:65u),
  (uint8_t)(f->wah_attack>=0x6200u&&f->wah_attack<=0x6264u?f->wah_attack-0x6200u:35u),
  (uint8_t)(f->wah_reso>=0x6300u&&f->wah_reso<=0x6364u?f->wah_reso-0x6300u:8u),
  (uint8_t)(f->wah_mix>=0x6400u&&f->wah_mix<=0x6464u?f->wah_mix-0x6400u:16u)};
}
static inline void scripture_word_store(struct etch_fx_settings *f,ScriptureWordSettings w){
 f->reverse_time=0x5357u;f->reverse_feed=0x4144u;f->reverse_tone=w.attack;f->reverse_mix=w.decay;f->vibrato_rate=w.sustain;f->vibrato_depth=w.release;f->vibrato_shape=w.phone_xfade;f->vibrato_mix=w.word_xfade;f->rotary_rate=w.link;f->rotary_depth=w.legato_gap;
 /* Tagged, previously unused FX fields; no project format/size change. */
 f->rotary_drive=0x5300u+(w.syll_in>100u?100u:w.syll_in);f->rotary_mix=0x5900u+(w.syll_out>100u?100u:w.syll_out);
 if(!w.sib_configured){w.sib_level=65;w.sib_soft=35;w.sib_in=8;w.sib_out=16;}
 f->wah_sens=0x6100u+(w.sib_level>100u?100u:w.sib_level);f->wah_attack=0x6200u+(w.sib_soft>100u?100u:w.sib_soft);f->wah_reso=0x6300u+(w.sib_in>100u?100u:w.sib_in);f->wah_mix=0x6400u+(w.sib_out>100u?100u:w.sib_out);
}
#endif
