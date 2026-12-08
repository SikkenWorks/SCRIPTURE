/* SPDX-License-Identifier: GPL-3.0-only */
/* Hand-authored English phonetic targets; generated at build-development time. */
#ifndef SCRIPTURE_PHONEMES_H
#define SCRIPTURE_PHONEMES_H
#include <stdint.h>
enum { SCRIPTURE_PHONEME_COUNT=40, SCRIPTURE_END=40, SCRIPTURE_SIL=39, SCRIPTURE_STEPS=96, SCRIPTURE_TEXT_MAX=63 };
enum { SCRIPTURE_MANUAL=0, SCRIPTURE_ONCE=1, SCRIPTURE_LOOP=2, SCRIPTURE_STEP=3, SCRIPTURE_SYLLABLE=4, SCRIPTURE_WORD=5, SCRIPTURE_PHRASE=6, SCRIPTURE_SING=7 };
typedef struct {uint8_t mode,phone[SCRIPTURE_STEPS],duration[SCRIPTURE_STEPS];uint8_t boundary[SCRIPTURE_STEPS],loop,revision;uint8_t stress[SCRIPTURE_STEPS],rate,sustain;} ScriptureScript;
enum {SCRIPTURE_PROFILE_COUNT=8, SCRIPTURE_WHISPER=6, SCRIPTURE_DEMON=7};
typedef struct {uint8_t configured,throat,articulation,humanize,vibrato,roughness,cxs_source;} ScripturePersonality;
static const ScripturePersonality scripture_personality_default={1,50,50,20,35,0,0};
enum {SCRIPTURE_SYLL_END=1,SCRIPTURE_WORD_END=2};
enum {SCRIPTURE_SUSTAIN_NORMAL=0,SCRIPTURE_SUSTAIN_HOLD=1,SCRIPTURE_SUSTAIN_FINISH=2};
/* Stress follows the selected syllable nucleus; no crossing END or a word boundary. */
static inline uint8_t scripture_stress_index(const ScriptureScript *s,uint8_t pos){
 if(pos>=SCRIPTURE_STEPS||s->phone[pos]>=SCRIPTURE_END||s->phone[pos]==SCRIPTURE_SIL)return SCRIPTURE_STEPS;
 if(s->phone[pos]<15u)return pos;
 uint8_t first=pos;while(first&&s->phone[first-1u]<SCRIPTURE_SIL&&!(s->boundary[first-1u]&(SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END)))first--;
 for(uint8_t j=first;j<SCRIPTURE_STEPS&&s->phone[j]<SCRIPTURE_SIL;j++){if(s->phone[j]<15u)return j;if(s->boundary[j]&(SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END))break;}
 return SCRIPTURE_STEPS;
}
static inline uint8_t scripture_rate(uint8_t rate){return !rate?100:rate<50?50:rate>200?200:rate;}
static inline uint8_t scripture_sustain_ui(const ScriptureScript *s){return s->sustain==SCRIPTURE_SUSTAIN_HOLD?2:s->sustain==SCRIPTURE_SUSTAIN_FINISH?3:(s->mode==SCRIPTURE_LOOP||(s->mode!=SCRIPTURE_ONCE&&s->loop))?1:0;}
static inline void scripture_set_sustain(ScriptureScript *s,uint8_t mode){if(s->mode==SCRIPTURE_LOOP||s->mode==SCRIPTURE_ONCE)s->mode=SCRIPTURE_PHRASE;s->loop=mode==1;s->sustain=mode==2?SCRIPTURE_SUSTAIN_HOLD:mode==3?SCRIPTURE_SUSTAIN_FINISH:0;}
static const char scripture_keyboard[34]="QWERTYUIOPASDFGHJKL'ZXCVBNM <.,!?";
/* V0.26: direct shared mix budget. 0/1 are legacy exclusive sources,
 * 2..102 legacy nested percentages, 103..203 direct vocal CXS shares.
 * Old presets decode to their nearest effective whole-percent mix. */
#define SCRIPTURE_DIRECT_SOURCE 103u
typedef struct {uint8_t human,formant;} ScriptureRoute;
static inline ScriptureRoute scripture_route_limit(ScriptureRoute r,uint8_t formant_priority){
 if(r.human>100)r.human=100;if(r.formant>100)r.formant=100;
 if((unsigned)r.human+r.formant>100u){if(formant_priority)r.human=100u-r.formant;else r.formant=100u-r.human;}return r;
}
static inline ScriptureRoute scripture_route(uint8_t enabled,uint8_t blend,uint8_t source){
 ScriptureRoute r={0,0};if(!enabled)return r;if(blend>100)blend=100;
 if(source==1)r.formant=blend;else {r.human=blend;if(source>=SCRIPTURE_DIRECT_SOURCE)r.formant=source-SCRIPTURE_DIRECT_SOURCE;else if(source>=2)r.formant=(uint8_t)(((100u-blend)*(source-2u)+50u)/100u);}
 return scripture_route_limit(r,0);
}
static inline uint8_t scripture_route_encode(ScriptureRoute r){return (uint8_t)(SCRIPTURE_DIRECT_SOURCE+r.formant);}
/* Nominal gain shares, not measured acoustic loudness. */
static inline uint8_t scripture_effective_formant(ScriptureRoute r){return scripture_route_limit(r,0).formant;}
static inline const char *scripture_mode_hint(uint8_t mode){
 switch(mode){case SCRIPTURE_STEP:return "1 PHONE PER NOTE";case SCRIPTURE_SYLLABLE:return "1 SYLLABLE PER NOTE";case SCRIPTURE_WORD:return "1 WORD PER NOTE";case SCRIPTURE_SING:return "LEGATO SING / NO RETRIG";case SCRIPTURE_MANUAL:return "MANUAL PHONE";default:return "FULL PHRASE PER NOTE";}
}
static inline uint16_t scripture_route_weight(ScriptureRoute r){r=scripture_route_limit(r,0);return (uint16_t)(((uint32_t)r.human+r.formant)*32768u/100u);}
static inline uint16_t scripture_route_source(ScriptureRoute r){r=scripture_route_limit(r,0);uint32_t w=r.human+r.formant;return w?(uint16_t)((r.formant*256u+w/2u)/w):0;}

/* Original authored duration in 10 ms units. Shared with the text compiler
 * so connected playback can distinguish ordinary generated timing from edits. */
static inline uint8_t scripture_default_duration(uint8_t phone,uint8_t stress){
 static const uint8_t duration[]={12,12,13,16,13,12,14,14,17,17,14,16,10,17,10,7,10,7,8,10,8,8,10,8,8,9,9,10,8,8,11,11,8,10,9,7,7,10,10,7};
 return phone<SCRIPTURE_PHONEME_COUNT?duration[phone]+(stress==2u?5u:stress==1u?2u:0u):12u;
}
static const char *const scripture_phone_names[41]={"AH","EH","EE","OH","OO","AE","AA","AO","AW","AY","ER","EY","IH","OY","UH","B","CH","D","DH","F","G","HH","JH","K","L","M","N","NG","P","R","S","SH","T","TH","V","W","Y","Z","ZH","SIL","END"};
typedef struct {uint8_t voiced,noise,direct,kind,end;} ScriptureArticulation;
static const ScriptureArticulation scripture_articulation[40]={
 {255,0,0,0,0}, /* AH */
 {255,0,0,0,0}, /* EH */
 {255,0,0,0,0}, /* EE */
 {255,0,0,3,4}, /* OH */
 {255,0,0,0,0}, /* OO */
 {255,0,0,0,0}, /* AE */
 {255,0,0,0,0}, /* AA */
 {255,0,0,0,0}, /* AO */
 {255,0,0,3,14}, /* AW */
 {255,0,0,3,12}, /* AY */
 {255,0,0,0,0}, /* ER */
 {255,0,0,3,12}, /* EY */
 {255,0,0,0,0}, /* IH */
 {255,0,0,3,12}, /* OY */
 {255,0,0,0,0}, /* UH */
 {70,90,35,1,0}, /* B */
 {0,145,155,2,0}, /* CH */
 {65,110,70,1,0}, /* D */
 {145,90,42,0,0}, /* DH */
 {0,112,85,0,0}, /* F */
 {70,120,55,1,0}, /* G */
 {0,135,6,0,0}, /* HH */
 {100,95,105,2,0}, /* JH */
 {0,160,100,1,0}, /* K */
 {185,0,0,0,0}, /* L */
 {155,0,0,0,0}, /* M */
 {155,0,0,0,0}, /* N */
 {155,0,0,0,0}, /* NG */
 {0,150,55,1,0}, /* P */
 {245,0,0,0,0}, /* R */
 {0,115,190,0,0}, /* S */
 {0,185,75,0,0}, /* SH */
 {0,140,180,1,0}, /* T */
 {0,105,42,0,0}, /* TH */
 {145,90,65,0,0}, /* V */
 {230,0,0,0,0}, /* W */
 {230,0,0,0,0}, /* Y */
 {130,90,165,0,0}, /* Z */
 {135,120,85,0,0}, /* ZH */
 {0,0,0,0,0}, /* SIL */
};
#endif
