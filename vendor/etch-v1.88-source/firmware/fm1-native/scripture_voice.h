/* SPDX-License-Identifier: GPL-3.0-only
 * SCRIPTURE V0.51: fixed-point phonetic vocal-tract prototype. No samples,
 * heap, float, or transcendental functions in the audio path. 44.1 kHz.
 * 39 English phonetic targets, silence, eight voice profiles using four tract tables. Not a TTS engine.
 */
#ifndef SCRIPTURE_VOICE_H
#define SCRIPTURE_VOICE_H
#include <stdint.h>
#include "scripture_phonemes.h"
#include "scripture_word.h"
#include "scripture_sing_balance.h"
#include "scripture_glottal.h"
#include "scripture_glottal_bands.h"
typedef struct {int32_t a,r,b;} ScriptureBand;
typedef struct {
 uint32_t phase,noise,vibrato_phase;
 int32_t noise_previous,noise_slow,pitch_delta,pitch_wander,wander_target,nasal_lp,nasal_low,nasal_mix;
 uint16_t wander_clock, stop_closure, voiced_run;
 uint16_t stop_decay, stop_floor;
 int16_t pulse_gain, pulse_goal;
 uint8_t stop_shift, tract_shift, reduction;
 int16_t prosody,prosody_goal;
 uint8_t prosody_final;
 uint8_t closure_left;
 ScripturePersonality personality;
 ScriptureWordEnvelope word;
 uint8_t word_phone_shift,word_hold,syllable_entry;
 uint16_t sing_gap;
 int32_t articulation_q8,humanize_q8,vibrato_q8,roughness_q8;
 uint8_t target_phone,alternate,anticipating,tract_origin,tract_blend;
 int32_t x1,x2,breath_lp,glottal_lp,cxs_dc_q8,cxs_previous;
 uint16_t cxs_source_mix,cxs_source_target;
 int32_t breath_q8,tone_q8,target_breath_q8,target_tone_q8;
 int32_t y1[3],y2[3];
 ScriptureBand current[3],target[3];
 /* Cached audible pole coefficients; gesture targets remain unmodified. */
 int32_t render_a[3];
 uint16_t vowel_motion_q8;
 int16_t gesture_origin[3][3];
 uint16_t gesture_phase,gesture_step,gesture_samples;
 uint8_t gesture_active;
 int32_t voiced_q8,noise_q8,direct_q8,voice_gain_q8;
 int32_t scaled_noise,scaled_direct;
 int32_t target_voiced_q8,target_noise_q8,target_direct_q8,target_gain_q8;
 uint32_t phone_age,script_left,script_total,diph_at;
 uint16_t pause_breath_gain,anticipate_left;
 uint8_t pause_breath, effective_tone;
 uint8_t initialized,clock,phone,profile,kind,diph_end,diph_done;
 uint8_t script_mode,script_pos,script_next,script_pending,script_done;
 uint8_t script_was_held,script_active,script_revision,script_group_start;
 uint8_t hold_pos,hold_latched,release_tail,stress;
 uint8_t noise_shape,singing;
 uint8_t noise_shape_from,noise_shape_left;
 uint16_t sib_soft_live,sib_half,sib_half_step;
 uint8_t sib_previous;
 uint8_t glottal_band,glottal_mix,stop_attack_shift,stop_voiced;
 uint8_t glottal_row,tract_settled,affricate_tail_shift;
 int16_t connected_stress_q8;
 /* Clause-level respiratory/prosodic state, maintained across word boundaries. */
 uint8_t flow_nuclei,flow_seen,flow_punctuation,flow_valid;
 uint16_t flow_pressure_q7,flow_pressure_goal;
 uint32_t flow_level_sum;
 int32_t flow_level_fast,flow_level_ref;
 uint16_t flow_level_ticks;
 uint8_t flow_level_count,flow_level_gain;
 uint32_t glottal_inc,sing_cal_inc;
 uint16_t glottal_alpha,sing_cal_key;
 uint8_t sing_cal_q7;
} ScriptureVoice;
/* Immutable coefficients fit exactly in signed 16 bits; keep runtime math 32-bit. */
typedef struct {int16_t a,r,b;} ScriptureStoredBand;
/* Lossless base tract: coefficient A plus dictionary-coded R/B pair.
 * 480 * 3 bytes + 56 * 4 bytes = 1664, versus 2880 bytes.
 * Decode only at target changes; no lookup in the sample filter loop. */
static const int16_t scripture_base_a[480]={
 32406,32152,30746,32473,31570,30695,32528,31082,29941,32461,32280,30784,
 32524,32266,30990,32408,31608,30636,32367,32004,30511,32464,32261,30658,
 32384,32012,30532,32380,31975,30532,32491,31937,31564,32486,31443,30387,
 32514,31320,30461,32480,32230,30672,32502,32145,30884,32420,31616,30056,
 32034,30489,27954,32394,30977,29111,32386,31275,29366,31903,30656,27030,
 32417,31366,29937,32232,31472,29682,32077,30707,28222,32029,31027,29199,
 32523,31726,29818,32585,31635,30151,32560,31070,29319,32555,31366,30151,
 32040,31198,29263,32498,32002,31521,31802,29443,25630,31903,30696,28597,
 31911,30056,26446,32022,30788,27954,32304,31289,28153,32534,32280,30784,
 32532,31003,29732,32212,29616,26029,32177,30696,28597,32232,31430,30079,
 32372,32078,30384,32455,31361,30321,32524,30759,29395,32441,32236,30430,
 32518,32219,30684,32392,31496,30419,32345,31946,30277,32451,32234,30440,
 32364,31952,30298,32360,31911,30298,32482,31867,31461,32476,31306,30135,
 32508,31170,30217,32469,32199,30456,32495,32103,30695,32417,31586,29895,
 32028,30370,27594,32390,30863,28829,32382,31185,29102,31895,30574,26609,
 32413,31303,29761,32223,31393,29415,32071,30587,27883,32023,30949,28956,
 32518,31662,29539,32583,31601,29974,32558,30962,29035,32552,31303,29974,
 32035,31157,29057,32493,31947,31430,31796,29217,25034,31895,30589,28320,
 31904,29895,25924,32015,30694,27594,32298,31216,27791,32531,32255,30585,
 32529,30812,29398,32206,29399,25455,32169,30589,28320,32223,31345,29848,
 32320,31961,29814,32427,31032,29733,32517,30254,28539,32409,32167,29875,
 32509,32145,30202,32361,31293,30027,32305,31842,29856,32429,32185,30049,
 32328,31845,29878,32323,31794,29878,32466,31742,31275,32459,31059,29681,
 32498,30900,29780,32451,32144,30067,32481,32027,30356,32412,31531,29606,
 32018,30156,26948,32384,30657,28321,32374,31023,28628,31882,30425,25853,
 32407,31189,29444,32205,31250,28935,32061,30371,27274,32012,30808,28520,
 32510,31546,29038,32578,31540,29655,32553,30768,28524,32546,31189,29655,
 32027,31083,28687,32484,31848,31267,31785,28812,23968,31882,30397,27821,
 31892,29606,24990,32002,30523,26948,32287,31084,27141,32525,32211,30228,
 32523,30468,28799,32195,29007,24429,32155,30397,27821,32205,31193,29434,
 32269,31850,29271,32401,30717,29172,32510,29770,27723,32378,32100,29344,
 32501,32073,29742,32335,31118,29689,32270,31752,29493,32409,32143,29710,
 32297,31752,29514,32291,31694,29514,32453,31633,31114,32444,30846,29288,
 32489,30666,29402,32434,32095,29731,32470,31961,30062,32407,31484,29356,
 32010,29970,26392,32378,30479,27882,32367,30882,28217,31870,30296,25203,
 32402,31090,29170,32190,31127,28521,32052,30184,26748,32003,30686,28143,
 32502,31446,28606,32574,31487,29378,32548,30599,28082,32540,31090,29378,
 32020,31019,28366,32476,31762,31125,31775,28461,23054,31870,30231,27390,
 31881,29356,24187,31991,30376,26392,32277,30969,26580,32520,32173,29919,
 32517,30171,28282,32186,28669,23548,32143,30231,27390,32190,31061,29076,
};
static const uint8_t scripture_base_rb[480]={
 0,1,2,0,3,2,0,4,5,0,1,6,0,1,7,8,9,10,8,11,10,12,9,13,
 8,9,13,8,9,13,12,9,14,12,15,13,12,9,13,12,9,13,12,9,13,11,16,17,
 18,19,20,21,16,17,21,22,19,22,17,23,11,16,17,10,18,24,25,26,27,18,26,28,
 12,29,22,30,31,32,33,31,32,33,16,32,18,32,27,8,21,34,16,35,23,22,32,20,
 22,17,36,18,32,20,14,16,37,12,9,10,12,9,10,38,17,36,39,32,20,10,18,16,
 0,40,41,0,42,43,0,44,45,0,1,41,0,1,2,8,9,10,8,11,10,12,9,13,
 8,9,13,8,9,13,12,9,14,12,15,13,12,9,13,12,9,13,12,9,13,11,16,17,
 18,19,20,21,16,17,21,22,19,22,17,23,11,16,17,10,18,24,25,26,27,18,26,28,
 12,29,22,30,31,32,33,31,32,33,16,32,18,32,27,8,21,34,16,35,23,22,32,20,
 22,17,36,18,32,20,14,16,37,12,9,10,12,9,10,38,17,36,39,32,20,10,18,16,
 0,40,46,0,4,47,0,48,49,0,1,46,0,1,50,8,9,10,8,11,10,12,9,13,
 8,9,13,8,9,13,12,9,14,12,15,13,12,9,13,12,9,13,12,9,13,11,16,17,
 18,19,20,21,16,17,21,22,19,22,17,23,11,16,17,10,18,24,25,26,27,18,26,28,
 12,29,22,30,31,32,33,31,32,33,16,32,18,32,27,8,21,34,16,35,23,22,32,20,
 22,17,36,18,32,20,14,16,37,12,9,10,12,9,10,38,17,36,39,32,20,10,18,16,
 0,51,52,0,44,53,0,54,55,0,1,52,0,40,47,8,9,10,8,11,10,12,9,13,
 8,9,13,8,9,13,12,9,14,12,15,13,12,9,13,12,9,13,12,9,13,11,16,17,
 18,19,20,21,16,17,21,22,19,22,17,23,11,16,17,10,18,24,25,26,27,18,26,28,
 12,29,22,30,31,32,33,31,32,33,16,32,18,32,27,8,21,34,16,35,23,22,32,20,
 22,17,36,18,32,20,14,16,37,12,9,10,12,9,10,38,17,36,39,32,20,10,18,16,
};
static const int16_t scripture_base_pairs[56][2]={
 {16164,110},{16084,150},{15931,226},{16086,149},{16088,148},{15935,225},{15931,227},{15930,227},
 {16152,116},{16083,150},{15924,230},{16060,162},{16175,104},{15946,219},{15969,207},{16106,139},
 {15476,454},{14935,725},{15698,343},{15042,671},{14412,986},{16038,173},{15587,398},{14007,1188},
 {15367,509},{15743,320},{15257,563},{14515,934},{14724,830},{15833,275},{16221,81},{15521,432},
 {15149,617},{16198,93},{15833,365},{14829,778},{14208,1088},{14619,882},{15878,253},{15856,264},
 {16085,150},{15933,226},{16087,149},{15933,225},{16089,148},{15937,223},{15935,224},{15936,224},
 {16090,147},{15942,221},{15934,225},{16085,149},{15938,223},{15939,223},{16092,146},{15945,219},
};
static inline ScriptureStoredBand scripture_base_band(uint8_t row,uint8_t phone,uint8_t j){
 unsigned i=((unsigned)row*SCRIPTURE_PHONEME_COUNT+phone)*3u+j;
 const int16_t *rb=scripture_base_pairs[scripture_base_rb[i]];
 return (ScriptureStoredBand){scripture_base_a[i],rb[0],rb[1]};
}
/* Connected tract engineering targets, generated offline; legacy grouped targets retained. */
typedef struct {int16_t a; int8_t dr,db;} ScripturePackedBand;
static const ScripturePackedBand scripture_connected_targets[4][15][3]={
 {
  {{32409,-18,8},{32002,-18,-31},{30453,-9,-53}}, /* 0 */
  {{32437,-18,8},{31486,-18,-31},{30378,-9,-53}}, /* 1 */
  {{32501,-18,8},{30879,-20,-30},{29644,-11,-53}}, /* 2 */
  {{32450,-18,8},{32210,-18,-31},{30529,-9,-53}}, /* 3 */
  {{32495,-18,8},{32187,-18,-31},{30739,-9,-53}}, /* 4 */
  {{32398,-12,6},{31397,-17,-31},{30344,-6,-55}}, /* 5 */
  {{32348,-12,6},{31962,-6,-38},{30412,-6,-55}}, /* 6 */
  {{32423,-23,12},{32189,-17,-31},{30443,-17,-48}}, /* 7 */
  {{32370,-12,6},{31978,-17,-31},{30399,-17,-48}}, /* 8 */
  {{32363,-12,6},{31946,-17,-31},{30399,-17,-48}}, /* 9 */
  {{32467,-23,12},{31879,-17,-31},{31449,-29,-41}}, /* 10 */
  {{32464,-23,12},{31247,-28,-23},{30195,-17,-48}}, /* 11 */
  {{32483,-23,12},{31228,-17,-31},{30177,-17,-48}}, /* 12 */
  {{32455,-23,12},{32198,-17,-31},{30469,-17,-48}}, /* 13 */
  {{32472,-23,12},{32079,-17,-31},{30615,-17,-48}}, /* 14 */
 },
 {
  {{32385,-18,8},{31922,-18,-31},{30115,-11,-53}}, /* 0 */
  {{32420,-18,8},{31308,-19,-31},{30028,-11,-53}}, /* 1 */
  {{32496,-18,8},{30592,-20,-30},{29160,-13,-51}}, /* 2 */
  {{32435,-18,8},{32166,-18,-31},{30205,-11,-53}}, /* 3 */
  {{32489,-18,8},{32139,-18,-31},{30454,-9,-53}}, /* 4 */
  {{32378,-12,6},{31226,-17,-31},{30030,-6,-55}}, /* 5 */
  {{32319,-12,6},{31886,-6,-38},{30110,-6,-55}}, /* 6 */
  {{32405,-23,12},{32147,-17,-31},{30143,-17,-48}}, /* 7 */
  {{32346,-12,6},{31906,-17,-31},{30116,-17,-48}}, /* 8 */
  {{32339,-12,6},{31872,-17,-31},{30116,-17,-48}}, /* 9 */
  {{32456,-23,12},{31787,-17,-31},{31309,-29,-41}}, /* 10 */
  {{32452,-23,12},{31052,-28,-23},{29858,-17,-48}}, /* 11 */
  {{32475,-23,12},{31031,-17,-31},{29835,-17,-48}}, /* 12 */
  {{32442,-23,12},{32160,-17,-31},{30194,-17,-48}}, /* 13 */
  {{32461,-23,12},{32019,-17,-31},{30342,-17,-48}}, /* 14 */
 },
 {
  {{32346,-18,8},{31794,-18,-31},{29672,-11,-52}}, /* 0 */
  {{32384,-18,8},{31080,-20,-30},{29583,-12,-52}}, /* 1 */
  {{32484,-18,8},{30138,-20,-29},{28605,-15,-50}}, /* 2 */
  {{32418,-18,8},{32113,-18,-31},{29779,-11,-52}}, /* 3 */
  {{32477,-18,8},{32090,-18,-31},{30046,-11,-53}}, /* 4 */
  {{32352,-12,6},{30932,-17,-31},{29631,-6,-55}}, /* 5 */
  {{32267,-12,6},{31777,-6,-38},{29783,-6,-55}}, /* 6 */
  {{32374,-23,12},{32095,-17,-31},{29828,-17,-48}}, /* 7 */
  {{32307,-12,6},{31786,-17,-31},{29633,-17,-48}}, /* 8 */
  {{32298,-12,6},{31744,-17,-31},{29633,-17,-48}}, /* 9 */
  {{32446,-23,12},{31663,-17,-31},{31143,-29,-41}}, /* 10 */
  {{32439,-23,12},{30702,-28,-23},{29453,-17,-48}}, /* 11 */
  {{32465,-23,12},{30752,-17,-31},{29411,-17,-48}}, /* 12 */
  {{32422,-23,12},{32096,-17,-31},{29728,-17,-48}}, /* 13 */
  {{32451,-23,12},{31964,-17,-31},{29957,-17,-48}}, /* 14 */
 },
 {
  {{32318,-18,8},{31701,-18,-31},{29290,-13,-51}}, /* 0 */
  {{32363,-18,8},{30877,-20,-30},{29189,-13,-51}}, /* 1 */
  {{32477,-18,8},{29800,-22,-28},{28068,-17,-48}}, /* 2 */
  {{32401,-18,8},{32063,-18,-31},{29413,-13,-51}}, /* 3 */
  {{32469,-18,8},{32038,-18,-31},{29718,-12,-52}}, /* 4 */
  {{32330,-12,6},{30736,-17,-31},{29289,-6,-55}}, /* 5 */
  {{32234,-12,6},{31692,-6,-38},{29458,-6,-55}}, /* 6 */
  {{32352,-23,12},{32049,-17,-31},{29508,-17,-48}}, /* 7 */
  {{32278,-12,6},{31698,-17,-31},{29280,-17,-48}}, /* 8 */
  {{32268,-12,6},{31650,-17,-31},{29280,-17,-48}}, /* 9 */
  {{32434,-23,12},{31561,-17,-31},{30991,-29,-41}}, /* 10 */
  {{32426,-23,12},{30475,-28,-23},{29085,-17,-48}}, /* 11 */
  {{32456,-23,12},{30532,-17,-31},{29040,-17,-48}}, /* 12 */
  {{32406,-23,12},{32048,-17,-31},{29388,-17,-48}}, /* 13 */
  {{32440,-23,12},{31901,-17,-31},{29655,-17,-48}}, /* 14 */
 },
};
/* Exact reconstruction at phoneme/control changes, never in the sample filter loop. */
static inline ScriptureBand scripture_band_target(uint8_t row,uint8_t phone,uint8_t j,uint8_t natural){
 ScriptureStoredBand b=scripture_base_band(row,phone,j);
 ScriptureBand out={b.a,b.r,b.b};
 if(natural&&phone<15u){const ScripturePackedBand *p=&scripture_connected_targets[row][phone][j];out.a=p->a;out.r+=p->dr;out.b+=p->db;}
 return out;
}
static inline uint8_t scripture_connected(uint8_t mode){return mode==SCRIPTURE_PHRASE||mode==SCRIPTURE_ONCE||mode==SCRIPTURE_LOOP;}
static inline uint8_t scripture_tract(uint8_t profile){static const uint8_t map[8]={0,1,2,3,0,3,2,0};return map[profile<8?profile:0];}
static inline uint8_t scripture_pct(uint8_t x){return x>100?100:x;}
/* Formant coordinates are acoustic proxies for jaw (F1), tongue/lips
 * (F2), and rhotic/front-cavity shape (F3), not a physical 3D tract.
 * Retain vowel identity while preparing the next resonant consonant. */
static inline uint8_t scripture_gesture_blend(uint8_t phone,uint8_t from,uint8_t blend,uint8_t band){
 if(blend>=4u||phone==from)return blend;
 if(from<15u){
  if(phone==24u||(phone>=25u&&phone<=27u)||phone==29u||phone==35u||phone==36u){
   if(band==0u)return blend>1u?blend-1u:blend;
   if(band==1u&&(phone==35u||phone==36u||phone==24u))return blend<3u?blend+1u:blend;
   if(band==2u&&phone==29u)return 3u;
  }
 }else if(phone<15u&&(from==24u||(from>=25u&&from<=27u)||from==29u||from==35u||from==36u)){
  if(band==0u&&blend<4u)return blend+1u;
 }
 return blend;
}
static inline void scripture_gesture_begin(ScriptureVoice *s){
 s->gesture_active=0;
 if(!s->initialized||!s->script_active||!scripture_connected(s->script_mode)||s->profile>=SCRIPTURE_WHISPER)return;
 /* Nominal XF is the anticipation window; cubic movement spans up to
  * 2.5 times that window, bounded by 3/4 of the current phone. */
 uint32_t samples=s->gesture_samples?((uint32_t)s->gesture_samples*5u)/2u:128u;
 if(samples>(s->script_total*3u)/4u&&s->script_total>=256u)samples=(s->script_total*3u)/4u;
 uint32_t ticks=(samples+15u)>>4;if(ticks<8u)ticks=8u;
 s->gesture_step=(uint16_t)((65536u+ticks-1u)/ticks);s->gesture_phase=0;
 for(uint8_t j=0;j<3;j++){s->gesture_origin[j][0]=(int16_t)s->current[j].a;s->gesture_origin[j][1]=(int16_t)s->current[j].r;s->gesture_origin[j][2]=(int16_t)s->current[j].b;}
 s->gesture_active=1;
}
/* Cubic easing, zero slope at both ends. One bounded control tick and
 * three existing resonators; no extra audio buffers or sample-rate division. */
static inline void scripture_gesture_tick(ScriptureVoice *s){
 uint32_t phase=(uint32_t)s->gesture_phase+s->gesture_step;
 if(phase>=65536u){for(uint8_t j=0;j<3;j++)s->current[j]=s->target[j];s->gesture_active=0;s->tract_settled=1;return;}
 s->gesture_phase=(uint16_t)phase;uint32_t t=phase>>8;
 int32_t w=(int32_t)((t*t*(768u-2u*t)+32768u)>>16);
 for(uint8_t j=0;j<3;j++){
  const int16_t *o=s->gesture_origin[j];ScriptureBand *c=&s->current[j],*b=&s->target[j];
  c->a=o[0]+((b->a-o[0])*w>>8);c->r=o[1]+((b->r-o[1])*w>>8);c->b=o[2]+((b->b-o[2])*w>>8);
  if(c->a>=16384+c->r)c->a=16383+c->r;
 }
}
static inline void scripture_formants_blend(ScriptureVoice *s,uint8_t phone,uint8_t from,uint8_t blend){
 s->target_phone=phone;s->tract_settled=0;s->tract_origin=from;s->tract_blend=blend;
 int32_t throat=s->personality.configured?s->personality.throat:50;
 /* Higher THROAT lengthens the tract. Q8 distance from the zero-frequency pole approximates f^2. */
 int32_t factor=256+(50-throat)*2;
 if(s->profile==4)factor-=24;
 if(s->profile==5)factor+=16;
 if(s->profile==SCRIPTURE_DEMON)factor-=50;
 uint8_t row=scripture_tract(s->profile);
 uint8_t natural=scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER;
 for(uint8_t j=0;j<3;j++){
  ScriptureBand b=scripture_band_target(row,phone,j,natural);
  if(blend<4u){uint8_t mix=natural?scripture_gesture_blend(phone,from,blend,j):blend;ScriptureBand a=scripture_band_target(row,from,j,natural);b.a=a.a+((b.a-a.a)*mix)/4;b.r=a.r+((b.r-a.r)*mix)/4;b.b=a.b+((b.b-a.b)*mix)/4;}
  int32_t edge=16384+b.r;
  int32_t distance=((edge-b.a)*factor)>>8;
  b.a=edge-(distance>0?distance:1);s->target[j]=b;
 }
 scripture_gesture_begin(s);
}
static inline void scripture_formants(ScriptureVoice *s,uint8_t phone){scripture_formants_blend(s,phone,phone,4);}
static inline int32_t scripture_clamp(int32_t x,int32_t n){return x>n?n:x< -n?-n:x;}
static inline void scripture_reset(ScriptureVoice *s){*s=(ScriptureVoice){0};s->noise=0x9e3779b9u;s->personality=scripture_personality_default;s->articulation_q8=50*256;s->humanize_q8=20*256;s->vibrato_q8=35*256;s->pulse_gain=s->pulse_goal=256;s->tract_shift=5;s->glottal_alpha=1;s->flow_pressure_q7=s->flow_pressure_goal=32768u;s->flow_level_gain=128u;}
static inline int32_t scripture_tract_approach(int32_t x,int32_t target,uint8_t shift){
 int32_t d=target-x;if(!d)return x;int32_t m=d<0?-d:d;int32_t step=m>>shift;if(!step)step=1;return x+(d<0?-step:step);
}
static inline int32_t scripture_approach(int32_t x,int32_t target){
 int32_t d=target-x;if(!d)return x;int32_t step=d/32;return x+(step?step:(d>0?1:-1));
}
/* Slow, bounded sung-level compensation. Measure only resonant voiced
 * samples, not consonant closures or word ADSR. No noise gate, limiter,
 * compressor, second audio path or gain multiplication at sample rate. */
static inline void scripture_flow_level_reset(ScriptureVoice *s){
 s->flow_level_sum=0;s->flow_level_fast=s->flow_level_ref=0;s->flow_level_ticks=0;s->flow_level_count=0;s->flow_level_gain=128u;
}
static inline int32_t scripture_flow_level(ScriptureVoice *s,int32_t gain){
 if(s->flow_level_count){
  /* 16-sample control blocks; missing samples are deliberately excluded. */
  int32_t level=(int32_t)(s->flow_level_count==16u?s->flow_level_sum>>4:s->flow_level_sum/s->flow_level_count)*gain;
  if(!s->flow_level_ticks){s->flow_level_fast=s->flow_level_ref=level;}
  else {
   s->flow_level_fast=scripture_tract_approach(s->flow_level_fast,level,6u);
   s->flow_level_ref=scripture_tract_approach(s->flow_level_ref,s->flow_level_fast,10u);
  }
  if(s->flow_level_ticks<65535u)s->flow_level_ticks++;
  if(s->flow_level_ticks>=64u&&(s->clock&127u)==1u&&s->flow_level_fast>65536){
   int32_t ratio=(s->flow_level_ref-s->flow_level_fast)/(s->flow_level_fast>>7);
   int32_t target=128+ratio/2;if(target<112)target=112;if(target>144)target=144;
   if(s->flow_level_gain<target)s->flow_level_gain++;
   else if(s->flow_level_gain>target)s->flow_level_gain--;
  }
 }
 s->flow_level_sum=0;s->flow_level_count=0;
 return (gain*s->flow_level_gain+64)>>7;
}
/* New note clears the signal histories, not the block's prepared coefficients. */
static inline void scripture_note_reset(ScriptureVoice *s){
 s->word.active=0;s->word.left=0;s->word.held=0;s->word_hold=0;s->syllable_entry=0;s->sing_gap=0;
 s->gesture_active=0;s->gesture_samples=0;s->vowel_motion_q8=0;s->script_pending=1u;s->hold_latched=s->release_tail=0;s->connected_stress_q8=0;s->noise_shape_left=0;s->flow_valid=0;s->flow_pressure_q7=s->flow_pressure_goal=32768u;scripture_flow_level_reset(s);
 if(!s->initialized)return;
 s->phase=0;s->vibrato_phase=0;s->pitch_delta=0;s->pitch_wander=0;s->wander_target=0;s->wander_clock=0;s->voiced_run=0;s->pulse_gain=s->pulse_goal=256;s->reduction=0;s->prosody=s->prosody_goal=0;s->prosody_final=0;s->closure_left=0;s->glottal_inc=0;s->glottal_alpha=1;s->sing_cal_key=0;s->glottal_band=s->glottal_mix=0;s->nasal_lp=0;s->nasal_low=0;s->nasal_mix=0;s->pause_breath=0;s->pause_breath_gain=0;s->diph_at=4410u;s->alternate=0;s->anticipating=0;s->noise_previous=s->noise_slow=0;s->phone_age=0;s->diph_done=0;s->noise=0x9e3779b9u;s->x1=s->x2=s->breath_lp=s->glottal_lp=s->cxs_dc_q8=s->cxs_previous=0;
 for(uint8_t j=0;j<3;j++){s->y1[j]=s->y2[j]=0;}scripture_formants(s,s->phone);
}
/* Dental fricatives are diffuse, not sibilant jets or plosive bursts.
 * Their noise is primarily radiated at the teeth rather than resonating
 * through the entire vocal tract. Keep the two existing color IDs. */
static inline uint8_t scripture_sibilant(uint8_t phone){return phone==30u||phone==31u||phone==37u||phone==38u;}
/* Noise-only control envelope. Limit edges to half the scheduled phone. */
static inline uint16_t scripture_sib_gain(ScriptureVoice *s){
 const ScriptureWordEnvelope *w=&s->word;
 if(!w->settings.sib_configured||!scripture_sibilant(s->phone))return 256u;
 uint32_t a=w->sib_in_samples,r=w->sib_out_samples,as=w->sib_in_step,rs=w->sib_out_step;
 if(s->script_active&&s->script_total){uint32_t half=s->script_total/2u;if(a>half||r>half){if(s->sib_half!=half){s->sib_half=(uint16_t)half;s->sib_half_step=scripture_word_step(s->sib_half);}if(a>half){a=half;as=s->sib_half_step;}if(r>half){r=half;rs=s->sib_half_step;}}}
 uint32_t edge=32768u;if(s->phone_age<a)edge=s->phone_age*as;
 if(s->script_active&&s->script_left<r){uint32_t tail=s->script_left*rs;if(tail<edge)edge=tail;}
 if(edge>32768u)edge=32768u;return (uint16_t)((edge*w->sib_level_q8+16384u)>>15);
}
static inline uint8_t scripture_dental(uint8_t phone){return phone==18u||phone==33u;}
static inline uint8_t scripture_dental_color(uint8_t shape){return shape==4u||shape==11u;}
static inline uint8_t scripture_color_crossfade(uint8_t mode,uint8_t profile,uint8_t from,uint8_t to){
 return from!=to&&((scripture_connected(mode)&&profile<SCRIPTURE_WHISPER)||scripture_dental_color(from)||scripture_dental_color(to));
}
/* Resolve the noise articulator once at phoneme selection. */
static inline uint8_t scripture_noise_shape(uint8_t phone){
 switch(phone){
 case 30:case 37:return 1;
 case 32:return 6;
 case 28:case 15:return 8;
 case 31:case 38:case 23:case 20:return 2;
 case 16:case 22:return 5;
 case 19:case 34:return 3;
 case 33:case 18:return 4;
 case 21:return 9;
 default:return 0;
 }
}
/* Connected ordinary voices: separate consonant places with existing noise histories. */
static inline uint8_t scripture_noise_shape_mode(uint8_t phone,uint8_t mode,uint8_t profile){
 if(scripture_connected(mode)&&profile<SCRIPTURE_WHISPER){
  switch(phone){
   case 19:case 34:return 10; /* F/V */
   case 18:case 33:return 11; /* DH/TH */
   case 31:case 38:return 12; /* SH/ZH */
   case 16:case 22:return 13; /* CH/JH */
   case 20:case 23:return 14; /* G/K */
   default:break;
  }
 }
 return scripture_noise_shape(phone);
}
/* Only the 16-sample control tick or phone selection can change these gains. */
static inline void scripture_noise_gains(ScriptureVoice *s){
 int32_t ng=s->noise_q8>>8,dg=s->direct_q8>>8;
 if(s->phone>=15u&&s->phone<SCRIPTURE_SIL){int32_t scale=78+(s->articulation_q8>>8);ng=(ng*scale)>>7;dg=(dg*scale)>>7;}
 s->scaled_noise=ng;s->scaled_direct=dg;
}
/* Closure + burst timing in samples, 44.1 kHz. A voiced stop has a
 * shorter closure and shorter aspirated tail than its unvoiced partner.
 * These are compact acoustic approximations, not measured speech units. */
static inline void scripture_stop_profile(ScriptureVoice *s,uint8_t phone){
 s->stop_closure=1323u;s->stop_decay=1024u;s->stop_floor=40u;s->stop_shift=10u;
 s->stop_voiced=(uint8_t)(phone==15u||phone==17u||phone==20u||phone==22u);
 s->stop_attack_shift=(uint8_t)(phone==32u||phone==28u?4u:phone==23u||s->stop_voiced?5u:6u);
 switch(phone){
 case 15: s->stop_closure=1323u;s->stop_decay=512u;s->stop_floor=24u;s->stop_shift=9u;break; /* B */
 case 17: s->stop_closure=882u;s->stop_decay=512u;s->stop_floor=24u;s->stop_shift=9u;break; /* D */
 case 20: s->stop_closure=1102u;s->stop_decay=512u;s->stop_floor=40u;s->stop_shift=9u;break; /* G */
 case 28: s->stop_closure=1764u;s->stop_decay=1024u;s->stop_floor=28u;break; /* P */
 case 32: s->stop_closure=1323u;s->stop_decay=512u;s->stop_floor=32u;s->stop_shift=9u;break; /* T */
 case 23: s->stop_closure=1543u;s->stop_decay=1024u;s->stop_floor=48u;break; /* K */
 case 16: s->stop_closure=1543u;break; /* CH */
 case 22: s->stop_closure=1102u;break; /* JH */
 default:break;
 }
}
/* Connected speech crosses lexical boundaries, not explicit pauses. */
/* Conservative phone-level calibration from host measurements at three pitches.
 * Preserve intentional closures, H, whisper and demon; never use AGC/noise pumping.
 * Nominal gains Q8; changes slew at control rate. */
static inline int32_t scripture_phone_gain(uint8_t phone,uint8_t profile,uint8_t mode){
 static const uint16_t profile_gain[8]={229,216,256,218,234,256,256,206};
 static const uint8_t trim[39]={  288-64, 256-64, 208-64, 250-64, 248-64, 288-64, 288-64, 272-64, 250-64, 250-64, 256-64, 248-64, 248-64, 248-64, 240-64,
 256-64,240-64,256-64,256-64,256-64,256-64,256-64,240-64,256-64,272-64,256-64,256-64,272-64,256-64,240-64,184-64,256-64,256-64,256-64,240-64,248-64,256-64,184-64,240-64};
 if(phone>=SCRIPTURE_SIL)return 0;
 int32_t gain=profile_gain[profile];
 if(scripture_connected(mode)&&profile<SCRIPTURE_WHISPER)gain=(gain*(trim[phone]+64u)+128u)>>8;
 return gain;
}
static inline void scripture_select(ScriptureVoice *s,uint8_t phone,uint8_t profile){
 if(phone>=SCRIPTURE_PHONEME_COUNT)phone=SCRIPTURE_SIL;
 if(profile>=SCRIPTURE_PROFILE_COUNT)profile=0u;
 if(s->initialized && s->phone==phone && s->profile==profile){
  uint8_t shape=scripture_noise_shape_mode(phone,s->script_mode,profile);
  if(shape!=s->noise_shape){s->sib_previous=scripture_sibilant(phone);s->noise_shape_from=s->noise_shape;s->noise_shape=shape;
   s->noise_shape_left=(scripture_color_crossfade(s->script_mode,profile,s->noise_shape_from,shape)&&(s->scaled_noise||s->scaled_direct))?128u:0u;}
  return;
 }
 uint8_t next_shape=scripture_noise_shape_mode(phone,s->script_mode,profile);
 /* The old frication gain can still be audible after a phone boundary.
  * Crossfade its color rather than applying the new shape abruptly. */
 s->sib_previous=scripture_sibilant(s->phone);
 s->noise_shape_from=s->noise_shape;
 s->noise_shape_left=(s->initialized&&scripture_color_crossfade(s->script_mode,profile,s->noise_shape,next_shape)&&(s->scaled_noise||s->scaled_direct))?128u:0u;
 s->phone=phone;s->profile=profile;s->glottal_row=scripture_glottal_row(profile);s->noise_shape=next_shape;s->phone_age=0;s->diph_done=0;s->anticipating=0;
 const ScriptureArticulation *art=&scripture_articulation[phone];
 s->kind=art->kind;s->diph_end=art->end;s->diph_at=4410u;scripture_stop_profile(s,phone);s->tract_shift=phone>=15u?4u:5u;
 s->target_voiced_q8=art->voiced*256;s->target_noise_q8=(phone==21u?88:art->noise)*256;
 if(profile==SCRIPTURE_WHISPER){s->target_noise_q8+=(art->voiced*150);s->target_voiced_q8=0;}
 s->target_direct_q8=(phone==21u?0:art->direct)*256;
 /* /TH/ remains unvoiced; /DH/ keeps a periodic source throughout.
  * Route most dental noise directly rather than through the differentiated
  * high-Q resonators, which otherwise exaggerate it into a KSH-like jet.
  * Apply in every playback mode, including breath-only WHISPER. */
 if(scripture_dental(phone)){
  uint8_t voiced_dental=phone==18u&&profile!=SCRIPTURE_WHISPER;
  s->target_voiced_q8=(voiced_dental?175:0)*256;
  s->target_noise_q8=(voiced_dental?10:16)*256;
  s->target_direct_q8=(voiced_dental?32:65)*256;
 }
 /* Attenuation-only profile trim, measured across 15 vowels and three pitches.
  * Whisper intentionally remains quieter. Existing envelope applies the trim. */
 s->target_gain_q8=scripture_phone_gain(phone,profile,s->script_mode);
 scripture_formants(s,phone);
 for(uint8_t j=0;j<3;j++){
  if(!s->initialized){s->current[j]=s->target[j];s->render_a[j]=s->current[j].a;}
 }
 if(!s->initialized){s->voiced_q8=s->target_voiced_q8;s->noise_q8=s->target_noise_q8;s->direct_q8=s->target_direct_q8;s->voice_gain_q8=s->target_gain_q8;if(scripture_sibilant(phone)&&s->word.settings.sib_configured){uint16_t g=scripture_sib_gain(s);s->noise_q8=(s->noise_q8*g)>>8;s->direct_q8=(s->direct_q8*g)>>8;}}
 scripture_noise_gains(s);
}
static inline void scripture_prepare(ScriptureVoice *s,uint8_t phone,uint8_t voice,uint8_t breath,uint8_t tone){
 uint16_t air=(uint16_t)breath+(voice==5u?18u:0u);
 s->target_breath_q8=(int32_t)(air>100u?100u:air)*256;
 s->target_tone_q8=(int32_t)(tone>100u?100u:tone)*256;
 if(!s->initialized){s->breath_q8=s->target_breath_q8;s->tone_q8=s->target_tone_q8;s->effective_tone=(uint8_t)(voice==SCRIPTURE_DEMON?(s->tone_q8>>8)*3/4:s->tone_q8>>8);}
 scripture_select(s,phone,voice);s->target_gain_q8=scripture_phone_gain(s->phone,s->profile,s->script_mode);s->initialized=1u;
}
/* Called once per block, before prepare. No allocations or new filter states. */
static inline void scripture_personality_set(ScriptureVoice *s,const ScripturePersonality *p){
 ScripturePersonality q=p->configured?*p:scripture_personality_default;
 q.throat=scripture_pct(q.throat);q.articulation=scripture_pct(q.articulation);q.humanize=scripture_pct(q.humanize);q.vibrato=scripture_pct(q.vibrato);q.roughness=scripture_pct(q.roughness);
 if(q.cxs_source>102)q.cxs_source=102;
 s->cxs_source_target=q.cxs_source==1?256u:0u;
 uint8_t changed=s->personality.throat!=q.throat;
 s->personality=q;
 if(!s->initialized){s->articulation_q8=q.articulation*256;s->humanize_q8=q.humanize*256;s->vibrato_q8=q.vibrato*256;s->roughness_q8=q.roughness*256;}
 else if(changed){
  if(scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER)scripture_formants_blend(s,s->target_phone,s->tract_origin,s->tract_blend);
  else scripture_formants_blend(s,s->target_phone,s->phone,s->anticipating?(s->phone==21u?4u:2u):(s->phone==3u&&s->diph_done?2u:4u));
 }
}
static inline void scripture_script_prepare(ScriptureVoice *s,const ScriptureScript *script,uint8_t phone,uint8_t profile,uint8_t breath,uint8_t tone){
 if(s->singing!=(script->mode==SCRIPTURE_SING)||s->profile!=profile||(s->cxs_source_target&&s->flow_level_ticks))scripture_flow_level_reset(s);
 s->singing=(uint8_t)(script->mode==SCRIPTURE_SING);
 uint8_t mode=script->mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:script->mode<=SCRIPTURE_PHRASE?script->mode:SCRIPTURE_MANUAL;
 uint8_t tract_change=scripture_connected(mode)!=scripture_connected(s->script_mode);
 if(mode!=s->script_mode||s->script_revision!=script->revision){s->gesture_active=0;s->gesture_samples=0;s->script_revision=script->revision;s->script_mode=mode;s->script_pending=1;s->script_next=0;s->script_left=0;s->script_done=0;s->script_active=0;s->pause_breath=0;s->pause_breath_gain=0;s->hold_latched=s->release_tail=s->stress=0;s->word.active=0;s->word.left=0;s->word_hold=0;s->syllable_entry=0;s->sing_gap=0;s->flow_valid=0;s->prosody=s->prosody_goal=0;s->flow_pressure_q7=s->flow_pressure_goal=32768u;scripture_flow_level_reset(s);}
 scripture_prepare(s,mode==SCRIPTURE_MANUAL?phone:(s->script_active?s->phone:SCRIPTURE_SIL),profile,breath,tone);
 if(tract_change&&s->phone<15u)scripture_formants(s,s->phone);
}
static inline void scripture_script_stop(ScriptureVoice *s){
 scripture_word_stop(&s->word);s->word_hold=0;s->syllable_entry=0;s->sing_gap=0;
 s->script_active=0;s->script_done=1;s->script_left=0;s->pause_breath=0;s->pause_breath_gain=0;s->hold_latched=s->release_tail=0;s->stress=0;s->prosody_goal=0;s->prosody_final=0;s->flow_valid=0;s->flow_pressure_goal=32768u;scripture_flow_level_reset(s);
 scripture_select(s,SCRIPTURE_SIL,s->profile);
}
static inline uint8_t scripture_voiced_fricative(uint8_t p){return p==34u||p==37u||p==38u;}
static inline uint8_t scripture_sonorant(uint8_t p){return p<15u||p==24u||(p>=25u&&p<=27u)||p==29u||p==35u||p==36u;}
/* Connected-mode rhythm is applied only to unchanged generated durations.
 * Grouped modes, explicit SIL, and non-default authored timing are untouched.
 * Values remain in the persisted 10 ms unit; no storage migration needed. */
static inline uint8_t scripture_connected_duration(const ScriptureScript *sc,uint8_t pos,uint8_t mode,uint8_t singing){
 uint8_t p=sc->phone[pos],d=sc->duration[pos],stress=sc->stress[pos];
 if(d<3u)d=3u;if(d>100u)d=100u;
 if(!scripture_connected(mode)||p>=SCRIPTURE_SIL||d!=scripture_default_duration(p,stress)||
    (pos==0u&&sc->phone[1]>=SCRIPTURE_END))return d;
 static const uint8_t natural[39]={8,9,10,13,10,10,11,11,14,14,11,13,8,14,8,5,8,5,5,7,5,5,8,6,6,7,7,8,6,6,8,8,6,7,6,5,5,8,8};
 if(singing&&p<15u)return d; /* preserve sung vowel timing; HOLD remains unlimited */
 d=natural[p];if(p<15u){d+=stress==2u?5u:stress==1u?2u:0u;
  if(pos+1u>=SCRIPTURE_STEPS||sc->phone[pos+1u]>=SCRIPTURE_SIL)d+=2u;}
 return d;
}
/* Keep vowel identity before obstruents; sonorants prepare the next vowel. */
static inline uint8_t scripture_connected_blend(uint8_t from,uint8_t to){
 if(from==21u||(from==18u&&to<15u))return 3u;
 if(from<15u&&to>=15u&&!scripture_sonorant(to))return 1u;
 if(from>=15u&&to<15u&&scripture_sonorant(from))return 3u;
 return 2u;
}
static inline uint8_t scripture_word_boundary(uint8_t mode,uint8_t b){return mode==SCRIPTURE_STEP||(b&SCRIPTURE_WORD_END)||(mode==SCRIPTURE_SYLLABLE&&(b&SCRIPTURE_SYLL_END));}
static inline uint8_t scripture_xfade_shift(uint8_t ms){return ms<5u?3u:ms<12u?4u:ms<25u?5u:ms<50u?6u:7u;}
/* Word boundaries have priority over syllable boundaries (both bits set). */
static inline uint8_t scripture_internal_syllable(uint8_t b){return (b&(SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END))==SCRIPTURE_SYLL_END;}
static inline uint8_t scripture_boundary_xfade(const ScriptureWordSettings *w,uint8_t b,uint8_t incoming){return b&SCRIPTURE_WORD_END?w->word_xfade:scripture_internal_syllable(b)?(incoming?w->syll_in:w->syll_out):w->phone_xfade;}
static inline uint8_t scripture_transition_shift(const ScriptureVoice *s){return scripture_xfade_shift(s->syllable_entry?s->word.settings.syll_in:s->word.settings.phone_xfade);}
/* One breath/intonation contour per uninterrupted clause. Vowel nuclei are
 * counted once; the contour survives consonants and lexical boundaries.
 * Pressure is Q7 of a Q8 amplitude multiplier (unity 32768). */
static inline void scripture_flow_phone(ScriptureVoice *s,const ScriptureScript *sc,uint8_t pos){
 if(!scripture_connected(s->script_mode)||s->profile>=SCRIPTURE_WHISPER)return;
 if(sc->phone[pos]>=SCRIPTURE_SIL){s->flow_valid=0;s->flow_pressure_goal=32768u;s->prosody_goal=0;scripture_flow_level_reset(s);return;}
 if(!s->flow_valid||pos==0u){
  unsigned j=pos,n=0;for(;j<SCRIPTURE_STEPS&&sc->phone[j]<SCRIPTURE_SIL;j++)n+=sc->phone[j]<15u;
  s->flow_nuclei=(uint8_t)(n?n:1u);s->flow_seen=0;s->flow_valid=1;
  s->flow_punctuation=(j<SCRIPTURE_STEPS&&sc->phone[j]==SCRIPTURE_SIL)?sc->stress[j]:0;
 }
 if(sc->phone[pos]<15u){
  unsigned rank=s->flow_seen;if(rank<s->flow_nuclei)s->flow_seen++;
  unsigned last=rank+1u>=s->flow_nuclei;
  unsigned progress=rank*256u/s->flow_nuclei;
  int32_t pitch=750-(int32_t)progress*5+(int32_t)s->stress*260;
  if(last)pitch=s->flow_punctuation==2u?1800:s->flow_punctuation==1u?-1600:-1100;
  s->prosody_goal=(int16_t)(s->singing?0:pitch);
  int32_t pressure=s->singing?256:264-(int32_t)(progress>>3);
  if(!s->singing)pressure+=(int32_t)s->stress*3;
  s->flow_pressure_goal=(uint16_t)(pressure*128);
 }
}
static inline void scripture_script_start(ScriptureVoice *s,const ScriptureScript *script,uint8_t pos){
 if(pos>=SCRIPTURE_STEPS || script->phone[pos]>=SCRIPTURE_END){scripture_script_stop(s);return;}
 uint8_t duration=scripture_connected_duration(script,pos,s->script_mode,s->singing);
 s->syllable_entry=(uint8_t)(s->word.settings.enabled&&pos&&s->script_active&&s->script_pos+1u==pos&&scripture_internal_syllable(script->boundary[pos-1u])&&(scripture_connected(s->script_mode)||s->script_mode==SCRIPTURE_WORD)&&s->phone<SCRIPTURE_SIL&&script->phone[pos]<SCRIPTURE_SIL);
 if(s->word.settings.enabled){
  uint8_t start=(!s->word.active||!s->word.left||pos==0u||scripture_word_boundary(s->script_mode,script->boundary[pos-1u]));
  if(start){uint32_t total=0;uint8_t end=pos;
   for(;end<SCRIPTURE_STEPS&&script->phone[end]<SCRIPTURE_END;end++){
    total+=scripture_connected_duration(script,end,s->script_mode,s->singing);
    if(scripture_word_boundary(s->script_mode,script->boundary[end]))break;
   }
   uint8_t next_join=(uint8_t)(scripture_connected(s->script_mode)&&end+1u<SCRIPTURE_STEPS&&script->phone[end]<SCRIPTURE_SIL&&script->phone[end+1u]<SCRIPTURE_SIL);
   uint8_t joined=(uint8_t)(s->word.active&&s->word.next_join&&!s->word.releasing&&scripture_connected(s->script_mode));
   scripture_word_begin(&s->word,(total*44100u)/scripture_rate(script->rate),joined,next_join,0);s->word.syllable_unit=(uint8_t)(s->script_mode==SCRIPTURE_SYLLABLE);
   /* With full LINK, a connected lexical boundary is not a new breath.
    * Keep the running gain and sustain target instead of repeating attack
    * and decay on every word. Explicit pauses, reduced LINK, grouped and
    * character modes retain their authored envelope. HUMANIZE=0 is legacy. */
   if(joined&&pos&&s->phone<SCRIPTURE_SIL&&script->phone[pos]<SCRIPTURE_SIL&&
      s->profile<SCRIPTURE_WHISPER&&s->personality.humanize&&s->word.settings.link==100u)
    s->word.age=(uint32_t)s->word.attack+s->word.decay;
  }
  s->word_phone_shift=scripture_transition_shift(s);
 }

 s->script_pos=pos;s->script_left=s->script_total=((uint32_t)duration*44100u)/scripture_rate(script->rate);
 /* The sum-of-durations estimate may round differently by a few samples.
  * Correct the last phone precisely, avoiding a division per lookahead phone. */
 if(s->word.settings.enabled&&(scripture_word_boundary(s->script_mode,script->boundary[pos])||pos+1u>=SCRIPTURE_STEPS||script->phone[pos+1u]>=SCRIPTURE_END))s->word.left=s->script_total;
 s->stress=script->stress[pos]>2?2:script->stress[pos];
 s->script_active=1;s->script_done=0;
 uint8_t previous_phone=s->phone;
 if(scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER){
  uint8_t ms=s->word.settings.enabled?scripture_boundary_xfade(&s->word.settings,pos?script->boundary[pos-1u]:0,1):24u;
  if(previous_phone>=SCRIPTURE_SIL||script->phone[pos]>=SCRIPTURE_SIL||!scripture_sonorant(previous_phone)||!scripture_sonorant(script->phone[pos])){if(ms>12u)ms=12u;}
  s->gesture_samples=scripture_word_samples(ms);
 }
 /* select updates gain on a changed phone; prepare already updated it for
  * the current mode when consecutive phones are identical. */
 scripture_select(s,script->phone[pos],s->profile);s->phone_age=0;s->diph_done=0;s->anticipating=0;
 /* Only taper a CH/JH ending an audible unit. Internal CH retains natural
  * forward coarticulation. Short phones keep their initial burst. */
 s->affricate_tail_shift=0;
 if(s->kind==2u&&(s->script_mode==SCRIPTURE_STEP||
    (!scripture_connected(s->script_mode)&&(script->boundary[pos]&SCRIPTURE_WORD_END))||
    (s->script_mode==SCRIPTURE_SYLLABLE&&(script->boundary[pos]&SCRIPTURE_SYLL_END))||
    pos+1u>=SCRIPTURE_STEPS||script->phone[pos+1u]>=SCRIPTURE_SIL))
  s->affricate_tail_shift=s->script_total>=3072u?10u:s->script_total>=1536u?9u:8u;
 /* English OH must stay recognizable before its rounded offglide. */
 s->diph_at=s->phone==3u?(s->script_total*2u)/3u:(s->script_total*3u)>>3;
 uint32_t window=s->script_total/3u;s->anticipate_left=(uint16_t)(window>882u?882u:window);s->tract_shift=s->phone>=15u?4u:5u;
 if(s->word.settings.enabled&&s->script_mode==SCRIPTURE_WORD){
  if(s->syllable_entry&&scripture_sonorant(previous_phone)&&scripture_sonorant(s->phone))s->tract_shift=s->word_phone_shift;
  if(scripture_internal_syllable(script->boundary[pos])){uint16_t limit=scripture_word_samples(s->word.settings.syll_out);uint32_t span=s->script_total/2u;s->anticipate_left=(uint16_t)(span>limit?limit:span);}
 }
 if(scripture_connected(s->script_mode)){
  /* Adjustable coefficient/excitation transitions; no second synth voice. */
  window=s->script_total/2u;uint16_t cap=1764u;
  if(s->word.settings.enabled){uint8_t cross=scripture_boundary_xfade(&s->word.settings,script->boundary[pos],0);cap=scripture_word_samples(cross);}
  s->anticipate_left=(uint16_t)(window>cap?cap:window);
  if(s->profile<SCRIPTURE_WHISPER&&scripture_voiced_fricative(s->phone)){
   /* Keep the glottal source audible under the fricative; never alter
    * its noise route or the dedicated TH/DH articulator. */
   int32_t base=scripture_articulation[s->phone].voiced;
   s->target_voiced_q8=(base+(255-base)/4)*256;
  }
  if(scripture_sonorant(s->phone)&&s->profile!=SCRIPTURE_WHISPER){
   if(s->phone>=15u){int32_t base=scripture_articulation[s->phone].voiced;
    s->target_voiced_q8=(base+(255-base)/(s->profile<SCRIPTURE_WHISPER?2:3))*256;}
   s->tract_shift=s->profile<SCRIPTURE_WHISPER?6u:5u;
   if(s->profile<SCRIPTURE_WHISPER&&s->phone<15u&&previous_phone>=15u&&previous_phone<SCRIPTURE_SIL&&!scripture_sonorant(previous_phone))s->tract_shift=5u;
  }
 }

 /* Breath only at an internal pause in continuous speech, never after the
  * final word or in grouped modes. Existing SIL duration and storage unchanged. */
 s->pause_breath=(uint8_t)(s->phone==SCRIPTURE_SIL&&s->script_total>=1536u&&
   (s->script_mode==SCRIPTURE_PHRASE||s->script_mode==SCRIPTURE_ONCE||s->script_mode==SCRIPTURE_LOOP)&&
   pos>0u&&pos+1u<SCRIPTURE_STEPS&&script->phone[pos+1u]<SCRIPTURE_SIL);
 s->pause_breath_gain=0;
 /* select already computed coefficients when the phone changed. Recompute
  * only when a previous diphthong or anticipation left another target. */
 if(s->target_phone!=s->phone)scripture_formants(s,s->phone);
 /* /h/ is aspiration shaped by the following vowel. Preserve timing and
  * noise excitation; do not anticipate across explicit group boundaries. */
 if(s->phone==21u && s->script_mode!=SCRIPTURE_STEP &&
    (scripture_connected(s->script_mode)||!(script->boundary[pos]&SCRIPTURE_WORD_END)) &&
    !(s->script_mode==SCRIPTURE_SYLLABLE&&(script->boundary[pos]&SCRIPTURE_SYLL_END)) &&
    pos+1u<SCRIPTURE_STEPS && script->phone[pos+1u]<15u){
  if(scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER)s->gesture_samples=scripture_word_samples(10);
  scripture_formants(s,script->phone[pos+1u]);
  s->anticipating=1u;s->tract_shift=3u;
 }
 /* Start the voiced dental gesture toward the following vowel, retaining
  * most of the constricted tract initially; late anticipation finishes it.
  * No anticipation across a separately triggered group or explicit SIL. */
 if(s->phone==18u&&scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER&&
    pos+1u<SCRIPTURE_STEPS&&script->phone[pos+1u]<15u){
  scripture_formants_blend(s,script->phone[pos+1u],s->phone,1u);
 }
 /* Cache stop closure and local phrase contour at the phone boundary. */
 scripture_stop_profile(s,s->phone);uint32_t cap=s->stop_closure;
 uint32_t cl=s->script_total/3u;s->stop_closure=(uint16_t)(cl<cap?cl:cap);
 /* Connected natural speech: reduce medial stop closure without changing
  * phone duration. After /s/, English P/T/K normally have less aspiration.
  * Keep grouped/singing/character/zero-humanize paths exactly unchanged. */
 if(s->kind==1u&&!s->singing&&scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER&&s->personality.humanize&&pos>0u&&pos+1u<SCRIPTURE_STEPS&&script->phone[pos+1u]<15u&&!(script->boundary[pos-1u]&SCRIPTURE_WORD_END)){
  uint32_t depth=s->personality.humanize;
  if(script->phone[pos-1u]<15u){uint32_t reduce=s->stop_voiced?25u:12u;s->stop_closure=(uint16_t)(s->stop_closure-(s->stop_closure*depth*reduce)/10000u);}
  else if(script->phone[pos-1u]==30u&&!s->stop_voiced){
   s->stop_closure=(uint16_t)(s->stop_closure-(s->stop_closure*depth)/500u);
   s->stop_floor=(uint16_t)(s->stop_floor-(s->stop_floor*depth)/200u);
  }
 }
 s->prosody_final=0;
 if(scripture_connected(s->script_mode)&&s->profile<SCRIPTURE_WHISPER){scripture_flow_phone(s,script,pos);}
 else {s->prosody_goal=0;
 if(!s->singing&&s->phone<15u&&(s->script_mode==SCRIPTURE_PHRASE||s->script_mode==SCRIPTURE_ONCE||s->script_mode==SCRIPTURE_LOOP)){
  unsigned j=pos+1u;while(j<SCRIPTURE_STEPS&&script->phone[j]>=15u&&script->phone[j]<SCRIPTURE_SIL)j++;
  if(j==SCRIPTURE_STEPS||script->phone[j]>=SCRIPTURE_SIL){
   s->prosody_final=1;
   s->prosody_goal=(j<SCRIPTURE_STEPS&&script->phone[j]==SCRIPTURE_SIL&&script->stress[j]==2u)?1500:
     (j<SCRIPTURE_STEPS&&script->phone[j]==SCRIPTURE_SIL&&script->stress[j]==1u)?-1650:
     (j<SCRIPTURE_STEPS&&script->phone[j]==SCRIPTURE_SIL&&script->duration[j]<=9u)?-420:-1050;
  }else if(s->stress)s->prosody_goal=420;
 }
 }
}
/* Called only when an audible voice exists. The script is the immutable
 * control snapshot for this audio block; no flash, allocation or parsing. */
static inline uint8_t scripture_grouped(uint8_t mode){return mode==SCRIPTURE_STEP||mode==SCRIPTURE_SYLLABLE||mode==SCRIPTURE_WORD;}
static inline void scripture_script_tick(ScriptureVoice *s,const ScriptureScript *script,uint8_t held){
 if(s->word.settings.enabled){
  s->word_hold=0;
  if(!s->script_mode){if(held&&!s->word.held)scripture_word_begin(&s->word,0,0,0,1);if(!held&&s->word.held)scripture_word_stop(&s->word);s->word.held=held;return;}
  s->word.held=held;
 }
 if(!s->script_mode)return;
 if(held&&(s->script_pending||!s->script_was_held)){
  uint8_t pos=scripture_grouped(s->script_mode)?s->script_next:0;
  if(pos>=SCRIPTURE_STEPS||script->phone[pos]>=SCRIPTURE_END)pos=0;
  s->word.active=0;s->word.left=0;s->flow_valid=0;scripture_flow_level_reset(s);
  s->script_group_start=pos;scripture_script_start(s,script,pos);s->script_next=(uint8_t)(pos+1u);s->script_pending=0;s->hold_latched=s->release_tail=0;s->hold_pos=SCRIPTURE_END+SCRIPTURE_STEPS;
  if(s->script_mode==SCRIPTURE_WORD||s->script_mode==SCRIPTURE_SYLLABLE){
   uint8_t mask=s->script_mode==SCRIPTURE_WORD?SCRIPTURE_WORD_END:(SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END);
   uint8_t j=pos;while(j<SCRIPTURE_STEPS&&script->phone[j]<SCRIPTURE_END&&!(script->boundary[j]&mask))j++;
   s->script_next=(uint8_t)(j<SCRIPTURE_STEPS&&script->phone[j]<SCRIPTURE_END?j+1u:0u);
  }
  if(script->sustain==SCRIPTURE_SUSTAIN_HOLD){
   for(uint8_t j=pos;j<SCRIPTURE_STEPS&&script->phone[j]<SCRIPTURE_END;j++){
    if(script->phone[j]<15u)s->hold_pos=j;
    if(s->script_mode==SCRIPTURE_STEP||(s->script_mode==SCRIPTURE_WORD&&(script->boundary[j]&SCRIPTURE_WORD_END))||(s->script_mode==SCRIPTURE_SYLLABLE&&(script->boundary[j]&(SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END))))break;
   }
  }
 }
 if(!held&&s->script_active&&(script->sustain==SCRIPTURE_SUSTAIN_FINISH||s->hold_latched))s->release_tail=1;
 if(held)s->release_tail=0;
 s->script_was_held=held;
 if(!s->script_active)return;
 if(s->word.settings.enabled&&held&&script->sustain==SCRIPTURE_SUSTAIN_HOLD&&s->script_pos==s->hold_pos)s->word_hold=1;
 if(s->hold_latched&&(!held||script->sustain!=SCRIPTURE_SUSTAIN_HOLD))s->hold_latched=0;
 if(!s->script_left&&held&&script->sustain==SCRIPTURE_SUSTAIN_HOLD&&s->script_pos==s->hold_pos){s->hold_latched=1;return;}
 if(!s->script_left){
  uint8_t next=(uint8_t)(s->script_pos+1u), mode=s->script_mode;
  uint8_t end=(uint8_t)(next>=SCRIPTURE_STEPS||script->phone[next]>=SCRIPTURE_END);
  uint8_t boundary=script->boundary[s->script_pos];
  uint8_t group_end=(uint8_t)(mode==SCRIPTURE_STEP||(mode==SCRIPTURE_SYLLABLE&&(boundary&(SCRIPTURE_SYLL_END|SCRIPTURE_WORD_END)))||(mode==SCRIPTURE_WORD&&(boundary&SCRIPTURE_WORD_END))||end);
  if(!held&&(!s->release_tail||group_end||(script->sustain==SCRIPTURE_SUSTAIN_FINISH&&(boundary&SCRIPTURE_WORD_END)))){scripture_script_stop(s);return;}
  if(scripture_grouped(mode)&&group_end){
   s->script_next=end?0:next;
   if(!script->loop||script->sustain){scripture_script_stop(s);return;}next=s->script_group_start;
  }else if(end){
   if(script->sustain||(mode!=SCRIPTURE_LOOP&&!(mode==SCRIPTURE_PHRASE&&script->loop))){scripture_script_stop(s);return;}next=0;
  }
  scripture_script_start(s,script,next);
 }
 if(s->script_left){
  /* Partial anticipatory tract movement. Stops and fricatives retain their
   * noise/burst identity. Never anticipate across an explicit group end or HOLD. */
  if(s->script_left<=s->anticipate_left&&!s->anticipating&&s->anticipate_left>=128u&&s->phone<SCRIPTURE_SIL&&(s->kind!=3u||(scripture_connected(s->script_mode)&&s->diph_done>=(s->profile<SCRIPTURE_WHISPER?2u:1u)))&&s->script_mode!=SCRIPTURE_STEP&&s->script_pos!=s->hold_pos&&(scripture_connected(s->script_mode)||!(script->boundary[s->script_pos]&SCRIPTURE_WORD_END))&&!(s->script_mode==SCRIPTURE_SYLLABLE&&(script->boundary[s->script_pos]&SCRIPTURE_SYLL_END))&&s->script_pos+1u<SCRIPTURE_STEPS){
   uint8_t next=script->phone[s->script_pos+1u];
   if(next<SCRIPTURE_SIL&&next!=s->phone&&(s->phone<15u||next<15u||(scripture_connected(s->script_mode)&&scripture_sonorant(s->phone)&&scripture_sonorant(next)))){
    uint8_t connected=scripture_connected(s->script_mode);
    uint8_t from=connected&&s->kind==3u&&s->diph_done?s->target_phone:s->phone;
    uint8_t natural=connected&&s->profile<SCRIPTURE_WHISPER;
    uint8_t blend=natural?scripture_connected_blend(s->phone,next):(s->phone==21u)?3u:2u;
    if(natural)s->gesture_samples=(uint16_t)s->script_left;
    scripture_formants_blend(s,next,from,blend);
    /* Sonorant-to-vowel anticipation: complete more of the existing
     * partial acoustic gesture before the actual boundary. Do not change
     * the target, vowel identity, closure, frication or scheduled time.
     * HUMANIZE scales the acceleration; zero retains the legacy path.
     * The additional division occurs once at the phone transition. */
    if(natural&&s->gesture_active&&s->personality.humanize&&s->phone>=15u&&
       scripture_sonorant(s->phone)&&next<15u){
     uint32_t ticks=(s->script_left+15u)>>4;
     if(ticks<8u)ticks=8u;
     uint32_t fit=(65536u+ticks-1u)/ticks;
     if(fit>s->gesture_step){
      uint32_t depth=s->personality.humanize;
      s->gesture_step=(uint16_t)(s->gesture_step+((fit-s->gesture_step)*depth+50u)/100u);
     }
    }
    s->anticipating=1;s->tract_shift=connected?(s->profile<SCRIPTURE_WHISPER?6u:5u):(s->word.settings.enabled&&s->script_mode==SCRIPTURE_WORD&&scripture_internal_syllable(script->boundary[s->script_pos])?scripture_xfade_shift(s->word.settings.syll_out):4u);
   }
  }
  s->script_left--;if(s->word.left&&!s->word.releasing)s->word.left--;
 }
}
/* Phase-continuous band selection; transitions end well below Nyquist
 * for the outgoing harmonic bank. No division, allocation or extra oscillator. */
static inline uint16_t scripture_human_alpha(uint32_t inc){uint32_t a=(inc>>16)*3u/4u;return (uint16_t)(a<1u?1u:a>2048u?2048u:a);}
static inline void scripture_glottal_band(ScriptureVoice *s,uint32_t inc){
 if(s->glottal_inc==inc)return;
 s->glottal_inc=inc;s->glottal_alpha=scripture_human_alpha(inc);
 uint8_t b=0,shift=15;uint32_t start=0x01000000u;
 if(inc>=0x18000000u){s->glottal_band=4;s->glottal_mix=0;return;}
 if(inc>=0x10000000u){b=3;start=0x10000000u;shift=19;}
 else if(inc>=0x08000000u){b=2;start=0x08000000u;shift=18;}
 else if(inc>=0x04000000u){b=1;start=0x04000000u;shift=17;}
 else if(inc>=0x01800000u){s->glottal_band=1;s->glottal_mix=0;return;}
 uint32_t mix=inc>start?(inc-start)>>shift:0;
 if(mix>=256u){b++;mix=0;}
 s->glottal_band=b;s->glottal_mix=(uint8_t)mix;
}
static inline int32_t scripture_glottal_read(const int16_t *wave,unsigned idx,unsigned frac){
 return wave[idx]+(((int32_t)wave[idx+1]-wave[idx])*(int32_t)frac>>8);
}
/* Rounded triangular vibrato, bounded Q15; no transcendental. */
static inline int32_t scripture_vibrato_shape(uint32_t phase){
 int32_t t=(int32_t)(phase>>16);t=t<32768?t*2-32767:98303-t*2;
 int32_t m=t<0?-t:t;if(m>32767)m=32767;
 int32_t y=(m*(65534-m))>>15;
 return t<0?-y:y;
}
/* Slowly varying acoustic articulation during a sustained vowel. The three
 * pole distances approximate squared formant frequency. At full HUMANIZE
 * the maximum distance changes are 9.8%, 4.9%, 2.4% (frequency ~5%, 2.5%,
 * 1.2%). Different rates/phases avoid a single formant-vibrato sweep.
 * Existing wander clock runs across connected phones; no extra oscillator.
 * Fade out before anticipated targets and let the underlying gesture win.
 * At HUMANIZE=0 the cached coefficients are exactly the original ones. */
static inline void scripture_vowel_motion(ScriptureVoice *s,uint8_t natural){
 int32_t goal=0;
 if(natural&&s->script_active&&s->phone<15u&&!s->anticipating&&
    s->phone_age>=1985u&&(!s->gesture_active)&&
    (s->kind!=3u||s->diph_done>=2u)&&
    (s->word_hold||s->hold_latched||s->script_left>2205u))goal=s->humanize_q8;
 /* Smooth the modulation depth independently of WORD/PHONE XF. */
 s->vowel_motion_q8=natural?(uint16_t)scripture_tract_approach(s->vowel_motion_q8,goal,goal?7u:5u):0u;
 int32_t depth=s->vowel_motion_q8>>8;
 if(!depth){for(uint8_t j=0;j<3;j++)s->render_a[j]=s->current[j].a;return;}
 uint32_t phase=(uint32_t)s->wander_clock<<20;
 int32_t jaw=(scripture_vibrato_shape(phase+((uint32_t)s->profile<<28))*depth)>>15;
 int32_t tongue=(scripture_vibrato_shape(((uint32_t)s->wander_clock<<19)+((uint32_t)s->profile<<27)+0x20000000u)*depth)>>15;
 int32_t lip=(jaw+tongue)/2;
 const int32_t delta[3]={jaw,tongue,lip};
 for(uint8_t j=0;j<3;j++){
  const ScriptureBand *b=&s->current[j];int32_t edge=16384+b->r;
  int32_t distance=edge-b->a;
  int32_t offset=(distance*delta[j])>>(10u+j);
  int32_t a=b->a-offset;
  /* Positive, stable pole location; the radius and gain stay unchanged. */
  s->render_a[j]=a>=edge?edge-1:a<0?0:a;
 }
}
/* Smooth alternate-cycle creak at phase wrap (Q8, 0..256). */
static inline int32_t scripture_creak_window(uint32_t phase){
 uint32_t edge=phase>>21;if(edge>1024u)edge=2047u-edge;
 return (int32_t)(edge>256u?256u:edge);
}
/* Profile-specific aspiration color using existing noise histories. */
static inline int32_t scripture_air_color(uint8_t profile,int32_t air,int32_t slow,int32_t high){
 static const int8_t color[8]={-2,1,-1,2,-3,3,2,-3};
 int32_t k=color[profile];
 return k<0?air+(((air-slow)*k)>>3):air+(((high-air)*k)>>3);
}
/* Shared stateless frication color. Existing histories are never reset. */
static inline int32_t scripture_frication(uint8_t shape,int32_t air,int32_t slow,int32_t high){
 int32_t frication=air;
 switch(shape){
 case 1:frication=high+(high-air)/2;break;
 case 2:frication=(air+3*slow)>>2;break;
 case 3:frication=(air*3+high)>>2;break;
 case 4:case 11:frication=slow;break; /* diffuse dental, attenuated high jet */
 case 5:frication=(air+high+2*slow)>>2;break;
 case 9:frication=(air+3*slow)>>2;break; /* soft /h/ */
 case 6:frication=(high*3+air)>>2;break; /* alveolar release */
 case 8:frication=(air+slow)>>1;break; /* diffuse bilabial */
 case 10:frication=(3*air+slow)>>2;break;
 case 12:frication=air-(high>>1);break;
 case 13:frication=air-(high>>2);break;
 case 14:frication=air-(slow>>1);break;
 default:break;
 }
 return frication;
}
/* Connected human source: pitch-normalized leaky flow reconstruction.
 * The parallel resonators differentiate their input (x[n]-x[n-2]).
 * A bounded fraction of the original derivative retains consonant clarity;
 * the rest is smoothed at roughly 1.9 times the fundamental frequency at low pitches.
 * Reuse glottal_lp; no additional audio state or per-sample division. */
static inline int32_t scripture_human_source_alpha(int32_t pulse,int32_t *flow,uint16_t alpha,uint8_t profile){
 static const uint8_t direct[6]={4,5,4,4,5,3};
 *flow+=((pulse-*flow)*(int32_t)alpha+2048)>>12;
 return *flow+(((pulse-*flow)*direct[profile])>>3);
}
static inline int32_t scripture_human_source(int32_t pulse,int32_t *flow,uint32_t inc,uint8_t profile){return scripture_human_source_alpha(pulse,flow,scripture_human_alpha(inc),profile);}
/* Maximum flow occurs near the end of the opening phase, which differs
 * between profiles. Q8 slopes approximate a continuous triangular window. */
static inline int32_t scripture_human_air_window(uint32_t phase,uint8_t profile){
 static const uint8_t peak[6]={123,110,138,125,102,151};
 static const uint16_t rise[6]={264,296,236,260,319,215};
 static const uint16_t fall[6]={246,224,278,250,212,313};
 uint32_t t=phase>>24;
 uint32_t v=t<peak[profile]?(t*rise[profile])>>8:((255u-t)*fall[profile])>>8;
 return (int32_t)(v>127u?127u:v);
}
/* Spoken stress: sustain the accent early, then relax it in the final
 * quarter of a vowel. The existing smoothed stress state drives both HUMAN
 * and CXS FORMANT. No extra sample-rate state or gain above the legacy peak. */
static inline int32_t scripture_spoken_stress(const ScriptureVoice *s,int32_t stress){
 if(!stress||s->singing||s->profile>=SCRIPTURE_WHISPER||!s->personality.humanize||
    s->hold_latched||s->word_hold||s->script_pos==s->hold_pos)return stress;
 uint32_t span=s->script_total>>2;
 uint8_t shift=span>=1024u?10u:span>=512u?9u:span>=256u?8u:7u;
 uint32_t window=1u<<shift;
 if(s->script_left>=window)return stress;
 uint32_t fade=((window-s->script_left)<<8)>>shift;
 /* At full HUMANIZE the final accent is half its original strength. */
 return stress-(int32_t)(((uint32_t)stress*fade*(uint32_t)(s->humanize_q8>>8))/51200u);
}
/* An inhalation starts and ends inside an existing SIL; long pauses get a
 * slower onset, without changing the pause duration or maximum breath gain. */
static inline uint32_t scripture_pause_edge(const ScriptureVoice *s,uint32_t edge,uint32_t tail){
 if(s->singing||s->profile>=SCRIPTURE_WHISPER||!s->personality.humanize){
  if(tail<edge)edge=tail;return edge>512u?512u:edge;
 }
 uint32_t legacy=edge<tail?edge:tail;if(legacy>512u)legacy=512u;
 if(s->script_total>=2560u)edge>>=1;
 if(tail<edge)edge=tail;if(edge>512u)edge=512u;
 /* Smoothstep in Q9, preserving endpoints; no per-sample calculation. */
 uint32_t smooth=(edge*edge*(1536u-2u*edge)+(1u<<17))>>18;
 /* Blend the new contour with the legacy one using HUMANIZE. */
 return (uint32_t)((int32_t)legacy+((int32_t)smooth-(int32_t)legacy)*(s->humanize_q8>>8)/100);
}
static inline int32_t scripture_resonator(ScriptureVoice *s,unsigned j,int32_t excitation){
 const ScriptureBand *c=&s->current[j];
 int32_t y=scripture_clamp((s->render_a[j]*s->y1[j]-c->r*s->y2[j]+c->b*excitation)>>14,24000);
 s->y2[j]=s->y1[j];s->y1[j]=y;return y;
}
static inline int32_t scripture_tick_source(ScriptureVoice *s,uint32_t inc,int32_t cxs){
 const uint8_t connected=scripture_connected(s->script_mode);
 const uint8_t human_source=connected&&s->profile<SCRIPTURE_WHISPER;
 /* Asymmetric glottal opening with a rapid, continuous closure pulse.
  * The brief closure excites upper formants at bass pitches. The source
  * is phase-based and contains no sampled or sawtooth waveform. */
 /* Delayed, subtle vibrato and stress-dependent emphasis only on voiced sounds. */
 if((s->clock&15u)==0u){
  static const uint32_t vibrato_rate[8]={7400000u,8200000u,7100000u,8900000u,7800000u,8600000u,7600000u,6600000u};
  s->vibrato_phase+=vibrato_rate[s->profile];
  int32_t t=scripture_vibrato_shape(s->vibrato_phase);
  if(s->target_voiced_q8){
   if(s->voiced_run<832u)s->voiced_run++;
  }else if(human_source){s->voiced_run=s->voiced_run>2u?s->voiced_run-2u:0u;}else s->voiced_run=0;
  uint32_t voiced_age=(uint32_t)s->voiced_run<<4;
  int32_t depth=voiced_age>13230u?90:voiced_age>4410u?(int32_t)((voiced_age-4410u)>>7):0;
  if(s->phone>=15u&&!(connected&&(scripture_sonorant(s->phone)||s->phone==18u||(human_source&&scripture_voiced_fricative(s->phone)))))depth=human_source&&s->target_voiced_q8?depth/2:0;
  depth=(depth*(s->vibrato_q8>>8)*117)>>12;
  if(s->singing)depth*=2; /* Wider bounded sung vibrato. */
  int32_t prior_delta=s->pitch_delta;
  s->pitch_delta=(t*depth)>>15;
  /* Slow, bounded drift continues through indefinite HOLD. */
  if((s->wander_clock++&63u)==0u){int32_t rnd=(int32_t)(s->noise>>24)-128;s->wander_target=(rnd*(s->humanize_q8>>8))>>7;}
  if(!s->humanize_q8)s->wander_target=0;
  s->pitch_wander=scripture_approach(s->pitch_wander,s->wander_target);
  if(s->phone<15u||(human_source&&(scripture_sonorant(s->phone)||s->phone==18u||scripture_voiced_fricative(s->phone))))s->pitch_delta+=s->pitch_wander;
  if(!human_source&&!s->singing&&s->phone<15u&&s->stress&&s->phone_age<2205u)s->pitch_delta+=((int32_t)(2205u-s->phone_age)*s->stress)>>7;
  int32_t goal=(!s->singing&&s->script_active&&!s->hold_latched&&(!s->prosody_final||s->script_left<s->script_total/2u))?s->prosody_goal:0;
  if(human_source){
   /* The contour is independent of the current phoneme. SING never
    * receives spoken intonation. */
   s->prosody=(int16_t)scripture_tract_approach(s->prosody,goal,7u);
   if(!s->singing)s->pitch_delta+=(s->prosody*(s->humanize_q8>>8))/100;
  }else{
   s->prosody=(int16_t)scripture_approach(s->prosody,goal);
   if(!s->singing&&s->phone<15u)s->pitch_delta+=(s->prosody*(s->humanize_q8>>8))/100;
  }
  if(connected)s->pitch_delta=scripture_tract_approach(prior_delta,s->pitch_delta,5u);
 }
 int32_t modulation=(int32_t)(inc>>15)*s->pitch_delta;
 uint32_t prior=s->phase;s->phase+=inc+(uint32_t)modulation;
 if(s->phase<prior){s->alternate^=1u;
  /* Cycle-correlated shimmer instead of independent noise on every sample.
   * Smooth the bounded target at control rate, not at glottal closure. */
  s->pulse_goal=(int16_t)(256+((((int32_t)(s->noise>>24)-128)*(s->humanize_q8>>8))>>10));
 }
 /* Smooth glottal-flow derivative: profile-specific open/return phases. */
 unsigned idx=s->phase>>25,frac=(s->phase>>17)&255u;
 scripture_glottal_band(s,inc);
 uint8_t band=s->glottal_band;
 const int16_t *wave=band?scripture_glottal_banks[band-1u][s->glottal_row]:scripture_glottal_unique[s->glottal_row];
 int32_t pulse=scripture_glottal_read(wave,idx,frac);
 if(s->glottal_mix){int32_t next=scripture_glottal_read(scripture_glottal_banks[band][s->glottal_row],idx,frac);
  pulse+=((next-pulse)*s->glottal_mix)>>8;}

 /* Fixed-time bipolar glottal closure reinforces harmonics at bass pitches.
  * Taper away above ~164 Hz; no additional oscillator or table. */
 static const uint32_t closure_phase[8]={0x93333333u,0x8147ae14u,0xa147ae14u,0x91eb851fu,0x75c28f5cu,0xb3333333u,0x93333333u,0x7999999au};
 uint32_t cp=closure_phase[s->profile];
 if(inc<0x01000000u&&prior<cp&&s->phase>=cp&&s->phase>=prior)s->closure_left=24u;
 if(s->closure_left){
  unsigned t=24u-s->closure_left--, k=t<12u?t:t-12u;
  int32_t shape=(int32_t)(k<6u?k:11u-k)*2200;
  if(t<12u)shape=-shape;
  int32_t weight=inc<0x01000000u?(int32_t)((0x01000000u-inc)>>16):0;
  /* Reduce the synthetic fixed-time closure accent on human voices. */
  pulse+=(shape*weight)>>(human_source?9u:8u);
 }
 int32_t voiced;
 if(human_source)voiced=scripture_human_source_alpha(pulse,&s->glottal_lp,s->glottal_alpha,s->profile);
 else {
  /* Preserve the original source for manual/grouped and character modes. */
  static const uint8_t tilt[8]={2,0,3,1,1,4,2,3};
  pulse+=((s->glottal_lp-pulse)*tilt[s->profile])>>3;
  s->glottal_lp+=(pulse-s->glottal_lp)>>3;
  voiced=pulse-(s->glottal_lp>>2);
 }
 int32_t rough=s->roughness_q8>>8;
 
 /* Alternating glottal pulse strength gives bounded creak/subharmonic texture without another oscillator. */
 if(rough&&s->alternate){
  int32_t attenuation=(rough*scripture_creak_window(s->phase))>>8;
  voiced=(voiced*(256-attenuation))>>8;
 }
 s->noise^=s->noise<<13;s->noise^=s->noise>>17;s->noise^=s->noise<<5;
 int32_t n=(int32_t)(s->noise>>17)-16384;
 s->breath_lp+=(n-s->breath_lp)>>4;
 int32_t air=n-s->breath_lp;
 int32_t high=(n-s->noise_previous)>>1;s->noise_previous=n;
 s->noise_slow+=(air-s->noise_slow)>>2;
 int32_t frication=air;

 if(s->phone_age<441000u)s->phone_age++;
 /* Stop closure then burst, affricate closure then frication; sustained
  * vowels transition toward their second target without resetting poles. */
 if(s->kind==3u&&connected&&s->script_active&&s->profile<SCRIPTURE_WHISPER){
  if(!s->diph_done&&s->phone_age>=s->diph_at/2u){
   s->gesture_samples=(uint16_t)(s->diph_at/2u>2205u?2205u:s->diph_at/2u);scripture_formants_blend(s,s->diph_end,s->phone,1u);s->tract_shift=6u;s->diph_done=1;
  }
  if(s->diph_done==1u&&s->phone_age>=s->diph_at){
   s->gesture_samples=(uint16_t)(s->script_left>2205u?2205u:s->script_left);scripture_formants_blend(s,s->diph_end,s->phone,s->phone==3u?2u:4u);s->tract_shift=6u;s->diph_done=2;
  }
 }else if(s->kind==3u&&!s->diph_done && s->phone_age>=s->diph_at){
  if(s->phone==3u){
   /* Partial rounding: retain OH identity, avoid a sudden deep OO vowel.
    * Slow coefficient motion instead of a second oscillator or filter. */
   scripture_formants_blend(s,s->diph_end,s->phone,2u);s->tract_shift=6u;
  }else scripture_formants(s,s->diph_end);
  s->diph_done=1;
 }
 if((s->clock++&15u)==0u){
  int32_t previous_articulation=s->articulation_q8>>8;
  s->articulation_q8=scripture_approach(s->articulation_q8,s->personality.articulation*256);
  s->humanize_q8=scripture_approach(s->humanize_q8,s->personality.humanize*256);
  s->pulse_gain=(int16_t)scripture_approach(s->pulse_gain,s->humanize_q8?s->pulse_goal:256);
  /* Cache unstressed vowel gain at the control rate, including HOLD exclusion. */
  int32_t reduction_target=(s->script_active&&s->phone<15u&&!s->stress&&!s->hold_latched&&s->script_pos!=s->hold_pos&&
    (s->script_mode==SCRIPTURE_PHRASE||s->script_mode==SCRIPTURE_ONCE||s->script_mode==SCRIPTURE_LOOP))?(s->humanize_q8>>8):0;
  s->reduction=(uint8_t)scripture_approach(s->reduction,reduction_target);
  s->vibrato_q8=scripture_approach(s->vibrato_q8,s->personality.vibrato*256);
  int32_t rough_target=s->personality.roughness+(s->profile==4?32:s->profile==SCRIPTURE_DEMON?68:0);
  s->roughness_q8=scripture_approach(s->roughness_q8,(rough_target>100?100:rough_target)*256);
  s->breath_q8=scripture_approach(s->breath_q8,s->target_breath_q8);
  s->tone_q8=scripture_approach(s->tone_q8,s->target_tone_q8);
  int32_t tone=s->tone_q8>>8;s->effective_tone=(uint8_t)(s->profile==SCRIPTURE_DEMON?(tone*3)>>2:tone);
  /* Breath fades in/out inside the pause, leaving silence at both edges.
   * Gain is control-rate; the independent noise source is reused. */
  s->pause_breath_gain=0;
  if(s->pause_breath&&s->script_active&&s->phone_age>256u&&s->script_left>256u){
   uint32_t edge=s->phone_age-256u,tail=s->script_left-256u;
   edge=scripture_pause_edge(s,edge,tail);
   s->pause_breath_gain=(uint16_t)((edge*(uint32_t)(s->humanize_q8>>8)*(uint32_t)(12+(s->breath_q8>>9)))>>16);
  }
  if(connected&&s->word.settings.enabled&&s->phone<SCRIPTURE_SIL&&s->kind!=1u&&s->kind!=2u){
   uint8_t shift=s->word_phone_shift;
   /* Keep excitation recovery independent of a long tract crossfade.
    * Reach 7/8 of periodic target promptly after an unvoiced phone, then
    * retain the user-selected slower settling. SING and VOCAL CXS share
    * the same policy; phase and consonant closures are never reset. */
   if(human_source&&shift>4u&&((scripture_sonorant(s->phone)&&
      s->voiced_q8<s->target_voiced_q8-(s->target_voiced_q8>>3))||
      (!s->target_voiced_q8&&s->voiced_q8>0)))shift=4u;
   /* A voiced fricative needs simultaneous periodic and turbulent energy.
    * Do not let a long tract crossfade delay its voiced component or carry
    * a preceding vowel's full periodic energy deep into the constriction.
    * Preserve closure/burst, SIB settings and all tract timings. */
   if(human_source&&s->script_active&&s->personality.humanize&&shift>4u&&
      (scripture_voiced_fricative(s->phone)||s->phone==18u))shift=4u;
   s->voiced_q8=scripture_tract_approach(s->voiced_q8,s->target_voiced_q8,shift);
  }else {int32_t d=s->target_voiced_q8-s->voiced_q8;int32_t step=d/(s->phone>=15u?8:16);s->voiced_q8+=step?step:(d>0?1:d<0?-1:0);}
  /* Faster consonant attack/release: 16-sample control update. */
  int32_t old_noise=s->noise_q8>>8,old_direct=s->direct_q8>>8;
  int32_t noise_goal=s->target_noise_q8,direct_goal=s->target_direct_q8;
  uint8_t sib=(uint8_t)(s->word.settings.sib_configured&&scripture_sibilant(s->phone));
  if(sib){uint16_t g=scripture_sib_gain(s);noise_goal=(noise_goal*g)>>8;direct_goal=(direct_goal*g)>>8;}
  if(s->word.settings.sib_configured){int32_t target=s->word.sib_soft_q8;int32_t delta=target-s->sib_soft_live;s->sib_soft_live=(uint16_t)((int32_t)s->sib_soft_live+(delta/4?delta/4:delta));}
  int32_t nd=noise_goal-s->noise_q8,dd=direct_goal-s->direct_q8;
  if(sib&&(s->word.settings.sib_in||s->word.settings.sib_out||s->word.settings.sib_level!=100u)){s->noise_q8=scripture_tract_approach(s->noise_q8,noise_goal,3u);s->direct_q8=scripture_tract_approach(s->direct_q8,direct_goal,3u);}
  else if(connected&&s->word.settings.enabled&&s->phone<SCRIPTURE_SIL&&s->kind!=1u&&s->kind!=2u){
   uint8_t shift=s->word_phone_shift>5u?5u:s->word_phone_shift;
   if((scripture_dental(s->phone)||(human_source&&scripture_sonorant(s->phone)&&
       !s->target_noise_q8&&!s->target_direct_q8))&&shift>3u)shift=3u;
   /* The outgoing noise tail must not mask a newly voiced sonorant.
    * SIB IN/OUT still shapes the actual sibilant; only residual noise
    * after its boundary is released faster. */
   s->noise_q8=scripture_tract_approach(s->noise_q8,s->target_noise_q8,shift);s->direct_q8=scripture_tract_approach(s->direct_q8,s->target_direct_q8,shift);
  }else {s->noise_q8+=nd/8?nd/8:nd;s->direct_q8+=dd/8?dd/8:dd;}
  if(old_noise!=(s->noise_q8>>8)||old_direct!=(s->direct_q8>>8)||previous_articulation!=(s->articulation_q8>>8))scripture_noise_gains(s);
  /* Faster gain ramp at script end and deliberate pauses. */
  if(connected){
   int32_t stress=(s->script_active&&s->phone<15u)?(int32_t)s->stress*256:0;
   if(human_source)stress=scripture_spoken_stress(s,stress);
   s->connected_stress_q8=(int16_t)scripture_tract_approach(s->connected_stress_q8,stress,5u);
  }
  int32_t gain_goal=s->target_gain_q8;
  if(human_source&&s->singing&&s->script_active&&s->cxs_source_mix<256u){
   uint16_t key=(uint16_t)(0x8000u|((uint16_t)s->profile<<8)|((uint16_t)s->phone<<2)|s->diph_done);
   if(key!=s->sing_cal_key||inc!=s->sing_cal_inc){
    int32_t correction=scripture_sing_balance(s->profile,s->phone,inc);
    if(s->kind==3u&&s->diph_done){int32_t tail=scripture_sing_balance(s->profile,s->diph_end,inc);uint8_t mix=s->diph_done==1u?1u:(s->phone==3u?2u:4u);correction+=((tail-correction)*mix)/4;}
    s->sing_cal_q7=(uint8_t)correction;s->sing_cal_key=key;s->sing_cal_inc=inc;
   }
   int32_t correction=128+((((int32_t)s->sing_cal_q7-128)*(256-s->cxs_source_mix))>>8);
   gain_goal=(gain_goal*correction+64)>>7;
   if(scripture_sonorant(s->phone)&&s->cxs_source_mix==0u)gain_goal=scripture_flow_level(s,gain_goal);
   else{s->flow_level_sum=0;s->flow_level_count=0;}
  }
  if(human_source){
   uint16_t pressure=s->script_active&&!s->hold_latched?s->flow_pressure_goal:32768u;
   s->flow_pressure_q7=(uint16_t)scripture_tract_approach(s->flow_pressure_q7,pressure,8u);
   if(s->script_active&&scripture_sonorant(s->phone)&&s->cxs_source_mix<256u){
    int32_t delta=((int32_t)s->flow_pressure_q7-32768)*(s->humanize_q8>>8)/100;
    delta=(delta*(256-s->cxs_source_mix))>>8;
    gain_goal+=(gain_goal*delta)>>15;
   }
  }
  if(connected&&s->phone<SCRIPTURE_SIL){
   uint8_t shift=s->word.settings.enabled?s->word_phone_shift:4u;
   /* Keep the calibrated nominal phone gain from lagging across short
    * spoken phones. Preserve SING calibration, character voices and
    * the separate WORD/SIB envelopes. No gain target or headroom change. */
   if(human_source&&s->script_active&&!s->singing&&s->personality.humanize&&shift>3u)shift=3u;
   s->voice_gain_q8=scripture_tract_approach(s->voice_gain_q8,gain_goal,shift);
  }else s->voice_gain_q8+=(gain_goal-s->voice_gain_q8)/4;
  if(s->voice_gain_q8-gain_goal<4&&s->voice_gain_q8-gain_goal> -4)s->voice_gain_q8=gain_goal;
  /* Once the tract has reached its stable target, skip the entire control-rate sweep. */
  if(s->gesture_active)scripture_gesture_tick(s);
  else if(!s->tract_settled){
  uint8_t settled=1;
  for(uint8_t j=0;j<3;j++){
   s->current[j].a=scripture_tract_approach(s->current[j].a,s->target[j].a,s->tract_shift);
   s->current[j].r=scripture_tract_approach(s->current[j].r,s->target[j].r,s->tract_shift);
   s->current[j].b=scripture_tract_approach(s->current[j].b,s->target[j].b,s->tract_shift);
   /* Keep poles inside the unit circle even after integer rounding. */
   if(s->current[j].a>=16384+s->current[j].r)s->current[j].a=16383+s->current[j].r;
   if(s->current[j].a!=s->target[j].a||s->current[j].r!=s->target[j].r||s->current[j].b!=s->target[j].b)settled=0;
  }
  s->tract_settled=settled;
  }
  scripture_vowel_motion(s,human_source);
 }
 int32_t breath=s->breath_q8>>8,brightness=s->effective_tone;
 int32_t vg=s->voiced_q8>>8,ng=s->scaled_noise,dg=s->scaled_direct;
 
 

 if(s->kind==1u||s->kind==2u){
  /* Relative closure time with a place-specific maximum. */
  uint32_t closure=s->stop_closure;
  if(s->phone_age<closure){
   if(connected&&s->phone_age<128u){int32_t floor=s->stop_voiced?vg>>3:0;vg=floor+(((vg-floor)*(int32_t)(128u-s->phone_age))>>7);}
   else vg=s->stop_voiced?vg>>3:0;
   ng=dg=0;
  }
  else {
   uint32_t age=s->phone_age-closure;
   if(age<(1u<<s->stop_attack_shift)){ng=(ng*(int32_t)age)>>s->stop_attack_shift;dg=(dg*(int32_t)age)>>s->stop_attack_shift;}
   if(s->kind==1u&&age>128u){
    /* Bilabial/velar and alveolar stops have different burst tails. */
    uint32_t decay=age-128u;
    int32_t scale=decay>=s->stop_decay?s->stop_floor:256-(int32_t)((decay*(256u-s->stop_floor))>>s->stop_shift);
    ng=(ng*scale)>>8;dg=(dg*scale)>>8;
   }
  }
 }
 /* /h/ is a soft, vowel-shaped breath, not a sharp fricative. A short
  * onset and release remove the ksh-like impulse at each new syllable. */
 if(s->phone==21u){
  uint32_t edge=s->phone_age<128u?s->phone_age:128u;
  if(s->script_active&&s->script_left<512u){uint32_t tail=s->script_left>>2;if(tail<edge)edge=tail;}
  ng=(ng*(int32_t)edge)>>7;dg=0;vg=0;
 }
 /* Taper affricate noise at scheduled boundary, retaining closure. */
 if(s->affricate_tail_shift&&s->script_active&&s->kind==2u&&s->script_left<(1u<<s->affricate_tail_shift)){
  int32_t tail=(int32_t)s->script_left;
  ng=(ng*tail)>>s->affricate_tail_shift;dg=(dg*tail)>>s->affricate_tail_shift;
 }
 /* Smooth cycle-correlated pulse-amplitude variation. */
 voiced=(voiced*s->pulse_gain)>>8;
 /* Source selection ramps over 128 samples. The CXS waveform is DC-blocked,
  * bounded and substituted only for voiced excitation; consonant noise,
  * silence and whisper retain their original articulators. No dry leakage
  * into the tract and no second instance of CXS. */
 if(s->cxs_source_target||s->cxs_source_mix){
  int32_t dc_in=scripture_clamp(cxs,32767)*256;
  s->cxs_dc_q8+=(dc_in-s->cxs_dc_q8)/256;
  int32_t external=scripture_clamp((dc_in-s->cxs_dc_q8)>>8,24000);
  /* Pre-emphasize external excitation for upper tract resonances. */
  int32_t prev=s->cxs_previous;s->cxs_previous=external;
  external=scripture_clamp(external+2*(external-prev),24000);
  /* Roughness blends a bounded odd-symmetric drive into the external source. */
  if(s->roughness_q8){int32_t driven=scripture_clamp(external+(external>>1),24000);external+=((driven-external)*(s->roughness_q8>>8))/100;}
  if(s->cxs_source_mix<s->cxs_source_target){uint16_t n=s->cxs_source_mix+2u;s->cxs_source_mix=n>s->cxs_source_target?s->cxs_source_target:n;}
  else if(s->cxs_source_mix>s->cxs_source_target)s->cxs_source_mix=s->cxs_source_mix-s->cxs_source_target>2u?s->cxs_source_mix-2u:s->cxs_source_target;
  voiced+=((external-voiced)*(int32_t)s->cxs_source_mix)>>8;
  if(!s->cxs_source_mix)s->cxs_dc_q8=s->cxs_previous=0;
 }
 /* Glottal airflow noise is strongest during opening; keep a floor for
  * continuous aspiration, and fade the modulation with external CXS. */
 int32_t aspiration=(breath*vg)>>8;
 if(aspiration&&s->cxs_source_mix<256u){
  int32_t open=(int32_t)(s->phase>>24);
  open=human_source?scripture_human_air_window(s->phase,s->profile):(open<128?open:255-open);
  int32_t amount=(256-s->cxs_source_mix)>>1;
  aspiration+=((aspiration*(open-64))*amount)>>14;
 }
 /* Color human aspiration independently of consonant noise; fade to
  * the original noise source for fully external VOCAL CXS. */
 int32_t rough_air=(rough*vg)>>9;
 int32_t asp_noise=air,creak_noise=air;
 if((aspiration||rough_air)&&s->cxs_source_mix<256u){
  int32_t human=256-s->cxs_source_mix;
  if(aspiration){int32_t colored=scripture_air_color(s->profile,air,s->noise_slow,high);
   asp_noise+=((colored-air)*human)>>8;}
  if(rough_air){int32_t colored=(air+3*s->noise_slow)>>2;
   creak_noise+=((colored-air)*human)>>8;}
 }
 /* Frication color is stateless; the noise histories above always advance.
  * Skip shaping only when both final consonant gains are exactly zero. */
 if(ng||dg){
 frication=scripture_frication(s->noise_shape,air,s->noise_slow,high);
 if(s->sib_soft_live&&scripture_sibilant(s->phone))frication+=((s->noise_slow-frication)*s->sib_soft_live)>>8;
 if(s->noise_shape_left){
  int32_t old=scripture_frication(s->noise_shape_from,air,s->noise_slow,high);
  if(s->sib_previous&&s->sib_soft_live)old+=((s->noise_slow-old)*s->sib_soft_live)>>8;
  frication+=((old-frication)*s->noise_shape_left)>>7;
 }
 }
 if(s->noise_shape_left)s->noise_shape_left--;
 int32_t x=scripture_clamp(((voiced*vg)>>8)+((frication*ng)>>8)+((asp_noise*aspiration)>>8)+((creak_noise*rough_air)>>8),20000);
 int32_t excitation=x-s->x2;
 /* Three fixed parallel resonators: eliminate the sample-rate loop index,
  * branch and dynamic weighting selection. Same poles, order and rounding. */
 int32_t y0=scripture_resonator(s,0u,excitation);
 int32_t y1=scripture_resonator(s,1u,excitation);
 int32_t y2=scripture_resonator(s,2u,excitation);
 int32_t sum=y0+((y1*(64+brightness))>>7)+((y2*(16+brightness))>>8);
 s->x2=s->x1;s->x1=x;
 /* Nasal tract approximation: low oral energy, nasal murmur and a broad
  * cancellation of upper oral formants. Place remains defined by M/N/NG
  * tract coefficients. Anticipatory nasalization only within a word. */
 s->nasal_lp+=(sum-s->nasal_lp)>>4;
 s->nasal_low+=(s->nasal_lp-s->nasal_low)>>5;
 if((s->clock&15u)==0u){int32_t nasal=(s->phone>=25u&&s->phone<=27u)?(human_source?224:256):
   (s->phone<15u&&s->anticipating&&s->target_phone>=25u&&s->target_phone<=27u)?64:0;
  int32_t d=nasal-s->nasal_mix;s->nasal_mix+=d/8?d/8:d;}
 if(s->nasal_mix){int32_t murmur=s->nasal_lp+((s->nasal_lp-s->nasal_low)>>1);
  sum+=((murmur-sum)*s->nasal_mix)>>8;}
  /* Parallel unity-peak resonators need makeup gain, especially for
  * low fundamentals. Soft knee avoids hard clipping at resonant notes. */
 int32_t v=sum*6+((frication*dg)>>7);
 if(connected){if(s->connected_stress_q8)v+=(v*s->connected_stress_q8)>>12;}
 else if(s->stress&&s->phone<15u)v+=(v*s->stress)>>4;
 /* Gentle dynamic reduction, no replacement of phonemes or manual timing.
  * Keep grouped/sustained singing and HUMANIZE=0 unaffected. */
 if(s->reduction)v-=(v*s->reduction)>>10;
 int32_t mag=v<0?-v:v;
 if(mag>22000)mag=22000+((mag-22000)>>3);
 if(mag>30000)mag=30000;
 if(human_source&&s->singing&&s->script_active&&scripture_sonorant(s->phone)&&s->cxs_source_mix==0u){
  s->flow_level_sum+=(uint32_t)mag;s->flow_level_count++;
 }
 int32_t output=((v<0?-mag:mag)*s->voice_gain_q8)>>8;
 if(s->pause_breath_gain&&s->pause_breath&&s->script_active)
  output+=((air+s->noise_slow)*s->pause_breath_gain)>>9;
 /* Fade residual resonator energy at the end of CH/JH. */
 if(s->affricate_tail_shift&&s->script_active&&s->kind==2u&&s->script_left<(1u<<(s->affricate_tail_shift-1u))){
  output=(output*(int32_t)s->script_left)>>(s->affricate_tail_shift-1u);
  if(!s->script_left){
   /* Output is already zero: clear only the decayed tract/noise gains,
    * not the noise generator, so the next phone cannot rebound. */
   for(uint8_t j=0;j<3;j++)s->y1[j]=s->y2[j]=0;
   s->x1=s->x2=s->nasal_lp=s->nasal_low=0;
   s->noise_q8=s->direct_q8=s->scaled_noise=s->scaled_direct=0;
  }
 }
 return scripture_word_apply(&s->word,scripture_clamp(output,30000),(uint8_t)((s->clock&15u)==1u),s->word_hold);
}
static inline int32_t scripture_tick(ScriptureVoice *s,uint32_t inc){return scripture_tick_source(s,inc,0);}
static inline uint8_t scripture_breath_target(uint8_t base,uint8_t expression){
 int32_t x=(int32_t)base+(int32_t)expression-50;return (uint8_t)(x<0?0:x>100?100:x);
}
static inline uint16_t scripture_mix_target(uint8_t enabled,uint8_t percent){
 if(!enabled)return 0;return (uint16_t)(((uint32_t)(percent>100?100:percent)*32768u)/100u);
}
static inline uint16_t scripture_mix_slew(uint16_t mix,uint16_t target){
 if(mix<target){uint32_t v=(uint32_t)mix+256u;return (uint16_t)(v>target?target:v);}
 if(mix>target)return mix-target>256u?(uint16_t)(mix-256u):target;
 return mix;
}
static inline int32_t scripture_mix(int32_t cxs,int32_t voice,uint16_t mix){
 if(!mix)return cxs;if(mix>=32768u)return voice;
 return (cxs*(int32_t)(32768u-mix)+voice*(int32_t)mix)>>15;
}
#endif
