/* SPDX-License-Identifier: GPL-3.0-only
 * SCRIPTURE V0.32: fixed-point phonetic vocal-tract prototype. No samples,
 * heap, float, or transcendental functions in the audio path. 44.1 kHz.
 * 39 English phonetic targets, silence, eight voice profiles using four tract tables. Not a TTS engine.
 */
#ifndef SCRIPTURE_VOICE_H
#define SCRIPTURE_VOICE_H
#include <stdint.h>
#include "scripture_phonemes.h"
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
 int32_t articulation_q8,humanize_q8,vibrato_q8,roughness_q8;
 uint8_t target_phone,alternate,anticipating,tract_origin,tract_blend;
 int32_t x1,x2,breath_lp,glottal_lp,cxs_dc_q8,cxs_previous;
 uint16_t cxs_source_mix,cxs_source_target;
 int32_t breath_q8,tone_q8,target_breath_q8,target_tone_q8;
 int32_t y1[3],y2[3];
 ScriptureBand current[3],target[3];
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
 uint8_t glottal_band,glottal_mix,stop_attack_shift,stop_voiced;
 uint8_t glottal_row,tract_settled,affricate_tail_shift;
 int16_t connected_stress_q8;
 uint32_t glottal_inc;
} ScriptureVoice;
/* Immutable coefficients fit exactly in signed 16 bits; keep runtime math 32-bit. */
typedef struct {int16_t a,r,b;} ScriptureStoredBand;
static const ScriptureStoredBand scripture_targets[4][SCRIPTURE_PHONEME_COUNT][3]={
 {
 {{32406,16164,110},{32152,16084,150},{30746,15931,226}},
 {{32473,16164,110},{31570,16086,149},{30695,15931,226}},
 {{32528,16164,110},{31082,16088,148},{29941,15935,225}},
 {{32461,16164,110},{32280,16084,150},{30784,15931,227}},
 {{32524,16164,110},{32266,16084,150},{30990,15930,227}},
  {{32408,16152,116},{31608,16083,150},{30636,15924,230}}, /* AE */
  {{32367,16152,116},{32004,16060,162},{30511,15924,230}}, /* AA */
  {{32464,16175,104},{32261,16083,150},{30658,15946,219}}, /* AO */
  {{32384,16152,116},{32012,16083,150},{30532,15946,219}}, /* AW */
  {{32380,16152,116},{31975,16083,150},{30532,15946,219}}, /* AY */
  {{32491,16175,104},{31937,16083,150},{31564,15969,207}}, /* ER */
  {{32486,16175,104},{31443,16106,139},{30387,15946,219}}, /* EY */
  {{32514,16175,104},{31320,16083,150},{30461,15946,219}}, /* IH */
  {{32480,16175,104},{32230,16083,150},{30672,15946,219}}, /* OY */
  {{32502,16175,104},{32145,16083,150},{30884,15946,219}}, /* UH */
  {{32420,16060,162},{31616,15476,454},{30056,14935,725}}, /* B */
  {{32034,15698,343},{30489,15042,671},{27954,14412,986}}, /* CH */
  {{32394,16038,173},{30977,15476,454},{29111,14935,725}}, /* D */
  {{32386,16038,173},{31275,15587,398},{29366,15042,671}}, /* DH */
  {{31903,15587,398},{30656,14935,725},{27030,14007,1188}}, /* F */
  {{32417,16060,162},{31366,15476,454},{29937,14935,725}}, /* G */
  {{32232,15924,230},{31472,15698,343},{29682,15367,509}}, /* HH */
  {{32077,15743,320},{30707,15257,563},{28222,14515,934}}, /* JH */
  {{32029,15698,343},{31027,15257,563},{29199,14724,830}}, /* K */
  {{32523,16175,104},{31726,15833,275},{29818,15587,398}}, /* L */
  {{32585,16221,81},{31635,15521,432},{30151,15149,617}}, /* M */
  {{32560,16198,93},{31070,15521,432},{29319,15149,617}}, /* N */
  {{32555,16198,93},{31366,15476,454},{30151,15149,617}}, /* NG */
  {{32040,15698,343},{31198,15149,617},{29263,14515,934}}, /* P */
  {{32498,16152,116},{32002,16038,173},{31521,15833,365}}, /* R */
  {{31802,15476,454},{29443,14829,778},{25630,14007,1188}}, /* S */
  {{31903,15587,398},{30696,15149,617},{28597,14412,986}}, /* SH */
  {{31911,15587,398},{30056,14935,725},{26446,14208,1088}}, /* T */
  {{32022,15698,343},{30788,15149,617},{27954,14412,986}}, /* TH */
  {{32304,15969,207},{31289,15476,454},{28153,14619,882}}, /* V */
  {{32534,16175,104},{32280,16083,150},{30784,15924,230}}, /* W */
  {{32532,16175,104},{31003,16083,150},{29732,15924,230}}, /* Y */
  {{32212,15878,253},{29616,14935,725},{26029,14208,1088}}, /* Z */
  {{32177,15856,264},{30696,15149,617},{28597,14412,986}}, /* ZH */
  {{32232,15924,230},{31430,15698,343},{30079,15476,454}}, /* SIL */
 },
 {
 {{32372,16164,110},{32078,16085,150},{30384,15933,226}},
 {{32455,16164,110},{31361,16087,149},{30321,15933,225}},
 {{32524,16164,110},{30759,16089,148},{29395,15937,223}},
 {{32441,16164,110},{32236,16084,150},{30430,15933,226}},
 {{32518,16164,110},{32219,16084,150},{30684,15931,226}},
  {{32392,16152,116},{31496,16083,150},{30419,15924,230}}, /* AE */
  {{32345,16152,116},{31946,16060,162},{30277,15924,230}}, /* AA */
  {{32451,16175,104},{32234,16083,150},{30440,15946,219}}, /* AO */
  {{32364,16152,116},{31952,16083,150},{30298,15946,219}}, /* AW */
  {{32360,16152,116},{31911,16083,150},{30298,15946,219}}, /* AY */
  {{32482,16175,104},{31867,16083,150},{31461,15969,207}}, /* ER */
  {{32476,16175,104},{31306,16106,139},{30135,15946,219}}, /* EY */
  {{32508,16175,104},{31170,16083,150},{30217,15946,219}}, /* IH */
  {{32469,16175,104},{32199,16083,150},{30456,15946,219}}, /* OY */
  {{32495,16175,104},{32103,16083,150},{30695,15946,219}}, /* UH */
  {{32417,16060,162},{31586,15476,454},{29895,14935,725}}, /* B */
  {{32028,15698,343},{30370,15042,671},{27594,14412,986}}, /* CH */
  {{32390,16038,173},{30863,15476,454},{28829,14935,725}}, /* D */
  {{32382,16038,173},{31185,15587,398},{29102,15042,671}}, /* DH */
  {{31895,15587,398},{30574,14935,725},{26609,14007,1188}}, /* F */
  {{32413,16060,162},{31303,15476,454},{29761,14935,725}}, /* G */
  {{32223,15924,230},{31393,15698,343},{29415,15367,509}}, /* HH */
  {{32071,15743,320},{30587,15257,563},{27883,14515,934}}, /* JH */
  {{32023,15698,343},{30949,15257,563},{28956,14724,830}}, /* K */
  {{32518,16175,104},{31662,15833,275},{29539,15587,398}}, /* L */
  {{32583,16221,81},{31601,15521,432},{29974,15149,617}}, /* M */
  {{32558,16198,93},{30962,15521,432},{29035,15149,617}}, /* N */
  {{32552,16198,93},{31303,15476,454},{29974,15149,617}}, /* NG */
  {{32035,15698,343},{31157,15149,617},{29057,14515,934}}, /* P */
  {{32493,16152,116},{31947,16038,173},{31430,15833,365}}, /* R */
  {{31796,15476,454},{29217,14829,778},{25034,14007,1188}}, /* S */
  {{31895,15587,398},{30589,15149,617},{28320,14412,986}}, /* SH */
  {{31904,15587,398},{29895,14935,725},{25924,14208,1088}}, /* T */
  {{32015,15698,343},{30694,15149,617},{27594,14412,986}}, /* TH */
  {{32298,15969,207},{31216,15476,454},{27791,14619,882}}, /* V */
  {{32531,16175,104},{32255,16083,150},{30585,15924,230}}, /* W */
  {{32529,16175,104},{30812,16083,150},{29398,15924,230}}, /* Y */
  {{32206,15878,253},{29399,14935,725},{25455,14208,1088}}, /* Z */
  {{32169,15856,264},{30589,15149,617},{28320,14412,986}}, /* ZH */
  {{32223,15924,230},{31345,15698,343},{29848,15476,454}}, /* SIL */
 },
 {
 {{32320,16164,110},{31961,16085,150},{29814,15935,224}},
 {{32427,16164,110},{31032,16088,148},{29733,15936,224}},
 {{32517,16164,110},{30254,16090,147},{28539,15942,221}},
 {{32409,16164,110},{32167,16084,150},{29875,15935,224}},
 {{32509,16164,110},{32145,16084,150},{30202,15934,225}},
  {{32361,16152,116},{31293,16083,150},{30027,15924,230}}, /* AE */
  {{32305,16152,116},{31842,16060,162},{29856,15924,230}}, /* AA */
  {{32429,16175,104},{32185,16083,150},{30049,15946,219}}, /* AO */
  {{32328,16152,116},{31845,16083,150},{29878,15946,219}}, /* AW */
  {{32323,16152,116},{31794,16083,150},{29878,15946,219}}, /* AY */
  {{32466,16175,104},{31742,16083,150},{31275,15969,207}}, /* ER */
  {{32459,16175,104},{31059,16106,139},{29681,15946,219}}, /* EY */
  {{32498,16175,104},{30900,16083,150},{29780,15946,219}}, /* IH */
  {{32451,16175,104},{32144,16083,150},{30067,15946,219}}, /* OY */
  {{32481,16175,104},{32027,16083,150},{30356,15946,219}}, /* UH */
  {{32412,16060,162},{31531,15476,454},{29606,14935,725}}, /* B */
  {{32018,15698,343},{30156,15042,671},{26948,14412,986}}, /* CH */
  {{32384,16038,173},{30657,15476,454},{28321,14935,725}}, /* D */
  {{32374,16038,173},{31023,15587,398},{28628,15042,671}}, /* DH */
  {{31882,15587,398},{30425,14935,725},{25853,14007,1188}}, /* F */
  {{32407,16060,162},{31189,15476,454},{29444,14935,725}}, /* G */
  {{32205,15924,230},{31250,15698,343},{28935,15367,509}}, /* HH */
  {{32061,15743,320},{30371,15257,563},{27274,14515,934}}, /* JH */
  {{32012,15698,343},{30808,15257,563},{28520,14724,830}}, /* K */
  {{32510,16175,104},{31546,15833,275},{29038,15587,398}}, /* L */
  {{32578,16221,81},{31540,15521,432},{29655,15149,617}}, /* M */
  {{32553,16198,93},{30768,15521,432},{28524,15149,617}}, /* N */
  {{32546,16198,93},{31189,15476,454},{29655,15149,617}}, /* NG */
  {{32027,15698,343},{31083,15149,617},{28687,14515,934}}, /* P */
  {{32484,16152,116},{31848,16038,173},{31267,15833,365}}, /* R */
  {{31785,15476,454},{28812,14829,778},{23968,14007,1188}}, /* S */
  {{31882,15587,398},{30397,15149,617},{27821,14412,986}}, /* SH */
  {{31892,15587,398},{29606,14935,725},{24990,14208,1088}}, /* T */
  {{32002,15698,343},{30523,15149,617},{26948,14412,986}}, /* TH */
  {{32287,15969,207},{31084,15476,454},{27141,14619,882}}, /* V */
  {{32525,16175,104},{32211,16083,150},{30228,15924,230}}, /* W */
  {{32523,16175,104},{30468,16083,150},{28799,15924,230}}, /* Y */
  {{32195,15878,253},{29007,14935,725},{24429,14208,1088}}, /* Z */
  {{32155,15856,264},{30397,15149,617},{27821,14412,986}}, /* ZH */
  {{32205,15924,230},{31193,15698,343},{29434,15476,454}}, /* SIL */
 },
 {
 {{32269,16164,110},{31850,16085,149},{29271,15938,223}},
 {{32401,16164,110},{30717,16089,148},{29172,15939,223}},
 {{32510,16164,110},{29770,16092,146},{27723,15945,219}},
 {{32378,16164,110},{32100,16084,150},{29344,15938,223}},
 {{32501,16164,110},{32073,16085,150},{29742,15936,224}},
  {{32335,16152,116},{31118,16083,150},{29689,15924,230}}, /* AE */
  {{32270,16152,116},{31752,16060,162},{29493,15924,230}}, /* AA */
  {{32409,16175,104},{32143,16083,150},{29710,15946,219}}, /* AO */
  {{32297,16152,116},{31752,16083,150},{29514,15946,219}}, /* AW */
  {{32291,16152,116},{31694,16083,150},{29514,15946,219}}, /* AY */
  {{32453,16175,104},{31633,16083,150},{31114,15969,207}}, /* ER */
  {{32444,16175,104},{30846,16106,139},{29288,15946,219}}, /* EY */
  {{32489,16175,104},{30666,16083,150},{29402,15946,219}}, /* IH */
  {{32434,16175,104},{32095,16083,150},{29731,15946,219}}, /* OY */
  {{32470,16175,104},{31961,16083,150},{30062,15946,219}}, /* UH */
  {{32407,16060,162},{31484,15476,454},{29356,14935,725}}, /* B */
  {{32010,15698,343},{29970,15042,671},{26392,14412,986}}, /* CH */
  {{32378,16038,173},{30479,15476,454},{27882,14935,725}}, /* D */
  {{32367,16038,173},{30882,15587,398},{28217,15042,671}}, /* DH */
  {{31870,15587,398},{30296,14935,725},{25203,14007,1188}}, /* F */
  {{32402,16060,162},{31090,15476,454},{29170,14935,725}}, /* G */
  {{32190,15924,230},{31127,15698,343},{28521,15367,509}}, /* HH */
  {{32052,15743,320},{30184,15257,563},{26748,14515,934}}, /* JH */
  {{32003,15698,343},{30686,15257,563},{28143,14724,830}}, /* K */
  {{32502,16175,104},{31446,15833,275},{28606,15587,398}}, /* L */
  {{32574,16221,81},{31487,15521,432},{29378,15149,617}}, /* M */
  {{32548,16198,93},{30599,15521,432},{28082,15149,617}}, /* N */
  {{32540,16198,93},{31090,15476,454},{29378,15149,617}}, /* NG */
  {{32020,15698,343},{31019,15149,617},{28366,14515,934}}, /* P */
  {{32476,16152,116},{31762,16038,173},{31125,15833,365}}, /* R */
  {{31775,15476,454},{28461,14829,778},{23054,14007,1188}}, /* S */
  {{31870,15587,398},{30231,15149,617},{27390,14412,986}}, /* SH */
  {{31881,15587,398},{29356,14935,725},{24187,14208,1088}}, /* T */
  {{31991,15698,343},{30376,15149,617},{26392,14412,986}}, /* TH */
  {{32277,15969,207},{30969,15476,454},{26580,14619,882}}, /* V */
  {{32520,16175,104},{32173,16083,150},{29919,15924,230}}, /* W */
  {{32517,16175,104},{30171,16083,150},{28282,15924,230}}, /* Y */
  {{32186,15878,253},{28669,14935,725},{23548,14208,1088}}, /* Z */
  {{32143,15856,264},{30231,15149,617},{27390,14412,986}}, /* ZH */
  {{32190,15924,230},{31061,15698,343},{29076,15476,454}}, /* SIL */
 },
};
/* Connected tract engineering targets, generated offline; legacy grouped targets retained. */
typedef struct {int16_t a; int8_t dr,db;} ScripturePackedBand;
static const ScripturePackedBand scripture_connected_targets[4][15][3]={
 {
  {{32406,-18,8},{31992,-18,9},{30546,-9,5}}, /* 0 */
  {{32446,-18,8},{31499,-18,9},{30480,-9,5}}, /* 1 */
  {{32507,-18,8},{30930,-20,10},{29664,-11,5}}, /* 2 */
  {{32446,-18,8},{32222,-18,9},{30564,-9,5}}, /* 3 */
  {{32504,-18,8},{32224,-18,9},{30819,-9,5}}, /* 4 */
  {{32377,-12,6},{31490,-17,9},{30410,-6,3}}, /* 5 */
  {{32352,-12,6},{32022,-6,3},{30428,-6,3}}, /* 6 */
  {{32438,-23,12},{32228,-17,9},{30502,-17,9}}, /* 7 */
  {{32370,-12,6},{31978,-17,9},{30399,-17,9}}, /* 8 */
  {{32363,-12,6},{31946,-17,9},{30399,-17,9}}, /* 9 */
  {{32468,-23,12},{31885,-17,9},{31457,-29,15}}, /* 10 */
  {{32461,-23,12},{31346,-28,15},{30244,-17,9}}, /* 11 */
  {{32486,-23,12},{31254,-17,9},{30197,-17,9}}, /* 12 */
  {{32455,-23,12},{32198,-17,9},{30469,-17,9}}, /* 13 */
  {{32475,-23,12},{32090,-17,9},{30692,-17,9}}, /* 14 */
 },
 {
  {{32380,-18,8},{31906,-18,9},{30204,-11,5}}, /* 0 */
  {{32430,-18,8},{31312,-19,9},{30127,-11,5}}, /* 1 */
  {{32503,-18,8},{30633,-20,10},{29154,-13,7}}, /* 2 */
  {{32428,-18,8},{32178,-18,9},{30228,-11,5}}, /* 3 */
  {{32498,-18,8},{32180,-18,9},{30530,-9,5}}, /* 4 */
  {{32355,-12,6},{31346,-17,9},{30129,-6,3}}, /* 5 */
  {{32326,-12,6},{31961,-6,3},{30151,-6,3}}, /* 6 */
  {{32424,-23,12},{32194,-17,9},{30232,-17,9}}, /* 7 */
  {{32346,-12,6},{31906,-17,9},{30116,-17,9}}, /* 8 */
  {{32339,-12,6},{31872,-17,9},{30116,-17,9}}, /* 9 */
  {{32458,-23,12},{31800,-17,9},{31328,-29,15}}, /* 10 */
  {{32450,-23,12},{31180,-28,15},{29939,-17,9}}, /* 11 */
  {{32480,-23,12},{31076,-17,9},{29882,-17,9}}, /* 12 */
  {{32442,-23,12},{32160,-17,9},{30194,-17,9}}, /* 13 */
  {{32466,-23,12},{32036,-17,9},{30450,-17,9}}, /* 14 */
 },
 {
  {{32339,-18,8},{31766,-18,9},{29658,-11,6}}, /* 0 */
  {{32403,-18,8},{31011,-20,10},{29560,-12,6}}, /* 1 */
  {{32496,-18,8},{30158,-20,11},{28338,-15,7}}, /* 2 */
  {{32402,-18,8},{32108,-18,9},{29688,-11,6}}, /* 3 */
  {{32489,-18,8},{32109,-18,9},{30068,-11,5}}, /* 4 */
  {{32317,-12,6},{31100,-17,9},{29650,-6,3}}, /* 5 */
  {{32282,-12,6},{31856,-6,3},{29678,-6,3}}, /* 6 */
  {{32399,-23,12},{32137,-17,9},{29775,-17,9}}, /* 7 */
  {{32307,-12,6},{31786,-17,9},{29633,-17,9}}, /* 8 */
  {{32298,-12,6},{31744,-17,9},{29633,-17,9}}, /* 9 */
  {{32441,-23,12},{31656,-17,9},{31106,-29,15}}, /* 10 */
  {{32431,-23,12},{30897,-28,15},{29418,-17,9}}, /* 11 */
  {{32467,-23,12},{30773,-17,9},{29346,-17,9}}, /* 12 */
  {{32422,-23,12},{32096,-17,9},{29728,-17,9}}, /* 13 */
  {{32450,-23,12},{31943,-17,9},{30038,-17,9}}, /* 14 */
 },
 {
  {{32304,-18,8},{31659,-18,9},{29221,-13,7}}, /* 0 */
  {{32382,-18,8},{30768,-20,10},{29108,-13,7}}, /* 1 */
  {{32490,-18,8},{29775,-22,11},{27687,-17,9}}, /* 2 */
  {{32378,-18,8},{32051,-18,9},{29258,-13,7}}, /* 3 */
  {{32482,-18,8},{32052,-18,9},{29698,-12,6}}, /* 4 */
  {{32290,-12,6},{30922,-17,9},{29302,-6,3}}, /* 5 */
  {{32250,-12,6},{31778,-6,3},{29332,-6,3}}, /* 6 */
  {{32380,-23,12},{32096,-17,9},{29440,-17,9}}, /* 7 */
  {{32278,-12,6},{31698,-17,9},{29280,-17,9}}, /* 8 */
  {{32268,-12,6},{31650,-17,9},{29280,-17,9}}, /* 9 */
  {{32429,-23,12},{31550,-17,9},{30946,-29,15}}, /* 10 */
  {{32417,-23,12},{30690,-28,15},{29036,-17,9}}, /* 11 */
  {{32458,-23,12},{30550,-17,9},{28958,-17,9}}, /* 12 */
  {{32406,-23,12},{32048,-17,9},{29388,-17,9}}, /* 13 */
  {{32440,-23,12},{31876,-17,9},{29740,-17,9}}, /* 14 */
 },
};
/* Exact reconstruction at phoneme/control changes, never in the sample filter loop. */
static inline ScriptureBand scripture_band_target(uint8_t row,uint8_t phone,uint8_t j,uint8_t natural){
 const ScriptureStoredBand *b=&scripture_targets[row][phone][j];
 ScriptureBand out={b->a,b->r,b->b};
 if(natural&&phone<15u){const ScripturePackedBand *p=&scripture_connected_targets[row][phone][j];out.a=p->a;out.r+=p->dr;out.b+=p->db;}
 return out;
}
static inline uint8_t scripture_connected(uint8_t mode){return mode==SCRIPTURE_PHRASE||mode==SCRIPTURE_ONCE||mode==SCRIPTURE_LOOP;}
static inline uint8_t scripture_tract(uint8_t profile){static const uint8_t map[8]={0,1,2,3,0,3,2,0};return map[profile<8?profile:0];}
static inline uint8_t scripture_pct(uint8_t x){return x>100?100:x;}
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
  if(blend<4u){ScriptureBand a=scripture_band_target(row,from,j,natural);b.a=a.a+((b.a-a.a)*blend)/4;b.r=a.r+((b.r-a.r)*blend)/4;b.b=a.b+((b.b-a.b)*blend)/4;}
  int32_t edge=16384+b.r;
  int32_t distance=((edge-b.a)*factor)>>8;
  b.a=edge-(distance>0?distance:1);s->target[j]=b;
 }
}
static inline void scripture_formants(ScriptureVoice *s,uint8_t phone){scripture_formants_blend(s,phone,phone,4);}
static inline int32_t scripture_clamp(int32_t x,int32_t n){return x>n?n:x< -n?-n:x;}
static inline void scripture_reset(ScriptureVoice *s){*s=(ScriptureVoice){0};s->noise=0x9e3779b9u;s->personality=scripture_personality_default;s->articulation_q8=50*256;s->humanize_q8=20*256;s->vibrato_q8=35*256;s->pulse_gain=s->pulse_goal=256;s->tract_shift=5;}
static inline int32_t scripture_tract_approach(int32_t x,int32_t target,uint8_t shift){
 int32_t d=target-x;if(!d)return x;int32_t m=d<0?-d:d;int32_t step=m>>shift;if(!step)step=1;return x+(d<0?-step:step);
}
static inline int32_t scripture_approach(int32_t x,int32_t target){
 int32_t d=target-x;if(!d)return x;int32_t step=d/32;return x+(step?step:(d>0?1:-1));
}
/* New note clears the signal histories, not the block's prepared coefficients. */
static inline void scripture_note_reset(ScriptureVoice *s){
 s->script_pending=1u;s->hold_latched=s->release_tail=0;s->connected_stress_q8=0;s->noise_shape_left=0;
 if(!s->initialized)return;
 s->phase=0;s->vibrato_phase=0;s->pitch_delta=0;s->pitch_wander=0;s->wander_target=0;s->wander_clock=0;s->voiced_run=0;s->pulse_gain=s->pulse_goal=256;s->reduction=0;s->prosody=s->prosody_goal=0;s->prosody_final=0;s->closure_left=0;s->glottal_inc=0;s->glottal_band=s->glottal_mix=0;s->nasal_lp=0;s->nasal_low=0;s->nasal_mix=0;s->pause_breath=0;s->pause_breath_gain=0;s->diph_at=4410u;s->alternate=0;s->anticipating=0;s->noise_previous=s->noise_slow=0;s->phone_age=0;s->diph_done=0;s->noise=0x9e3779b9u;s->x1=s->x2=s->breath_lp=s->glottal_lp=s->cxs_dc_q8=s->cxs_previous=0;
 for(uint8_t j=0;j<3;j++){s->y1[j]=s->y2[j]=0;}scripture_formants(s,s->phone);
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
  if(shape!=s->noise_shape){s->noise_shape_from=s->noise_shape;s->noise_shape=shape;
   s->noise_shape_left=(scripture_connected(s->script_mode)&&(s->scaled_noise||s->scaled_direct))?128u:0u;}
  return;
 }
 uint8_t next_shape=scripture_noise_shape_mode(phone,s->script_mode,profile);
 /* The old frication gain can still be audible after a phone boundary.
  * Crossfade its color rather than applying the new shape abruptly. */
 s->noise_shape_from=s->noise_shape;
 s->noise_shape_left=(s->initialized&&scripture_connected(s->script_mode)&&profile<SCRIPTURE_WHISPER&&next_shape!=s->noise_shape&&(s->scaled_noise||s->scaled_direct))?128u:0u;
 s->phone=phone;s->profile=profile;s->glottal_row=scripture_glottal_row(profile);s->noise_shape=next_shape;s->phone_age=0;s->diph_done=0;s->anticipating=0;
 const ScriptureArticulation *art=&scripture_articulation[phone];
 s->kind=art->kind;s->diph_end=art->end;s->diph_at=4410u;scripture_stop_profile(s,phone);s->tract_shift=phone>=15u?4u:5u;
 s->target_voiced_q8=art->voiced*256;s->target_noise_q8=(phone==21u?88:art->noise)*256;
 if(profile==SCRIPTURE_WHISPER){s->target_noise_q8+=(art->voiced*150);s->target_voiced_q8=0;}
 s->target_direct_q8=(phone==21u?0:art->direct)*256;
 /* Attenuation-only profile trim, measured across 15 vowels and three pitches.
  * Whisper intentionally remains quieter. Existing envelope applies the trim. */
 s->target_gain_q8=scripture_phone_gain(phone,profile,s->script_mode);
 scripture_formants(s,phone);
 for(uint8_t j=0;j<3;j++){
  if(!s->initialized)s->current[j]=s->target[j];
 }
 if(!s->initialized){s->voiced_q8=s->target_voiced_q8;s->noise_q8=s->target_noise_q8;s->direct_q8=s->target_direct_q8;s->voice_gain_q8=s->target_gain_q8;}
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
 s->singing=(uint8_t)(script->mode==SCRIPTURE_SING);
 uint8_t mode=script->mode==SCRIPTURE_SING?SCRIPTURE_PHRASE:script->mode<=SCRIPTURE_PHRASE?script->mode:SCRIPTURE_MANUAL;
 uint8_t tract_change=scripture_connected(mode)!=scripture_connected(s->script_mode);
 if(mode!=s->script_mode||s->script_revision!=script->revision){s->script_revision=script->revision;s->script_mode=mode;s->script_pending=1;s->script_next=0;s->script_left=0;s->script_done=0;s->script_active=0;s->pause_breath=0;s->pause_breath_gain=0;s->hold_latched=s->release_tail=s->stress=0;}
 scripture_prepare(s,mode==SCRIPTURE_MANUAL?phone:(s->script_active?s->phone:SCRIPTURE_SIL),profile,breath,tone);
 if(tract_change&&s->phone<15u)scripture_formants(s,s->phone);
}
static inline void scripture_script_stop(ScriptureVoice *s){
 s->script_active=0;s->script_done=1;s->script_left=0;s->pause_breath=0;s->pause_breath_gain=0;s->hold_latched=s->release_tail=0;s->stress=0;s->prosody_goal=0;s->prosody_final=0;
 scripture_select(s,SCRIPTURE_SIL,s->profile);
}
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
 if(from==21u)return 3u;
 if(from<15u&&to>=15u&&!scripture_sonorant(to))return 1u;
 if(from>=15u&&to<15u&&scripture_sonorant(from))return 3u;
 return 2u;
}
static inline void scripture_script_start(ScriptureVoice *s,const ScriptureScript *script,uint8_t pos){
 if(pos>=SCRIPTURE_STEPS || script->phone[pos]>=SCRIPTURE_END){scripture_script_stop(s);return;}
 uint8_t duration=scripture_connected_duration(script,pos,s->script_mode,s->singing);
 s->script_pos=pos;s->script_left=s->script_total=((uint32_t)duration*44100u)/scripture_rate(script->rate);
 s->stress=script->stress[pos]>2?2:script->stress[pos];
 s->script_active=1;s->script_done=0;
 uint8_t previous_phone=s->phone;
 scripture_select(s,script->phone[pos],s->profile);s->target_gain_q8=scripture_phone_gain(s->phone,s->profile,s->script_mode);s->phone_age=0;s->diph_done=0;s->anticipating=0;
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
 if(scripture_connected(s->script_mode)){
  /* Longer overlap, retaining authored durations and closures. */
  window=s->script_total/2u;s->anticipate_left=(uint16_t)(window>1764u?1764u:window);
  if(scripture_sonorant(s->phone)&&s->profile!=SCRIPTURE_WHISPER){
   if(s->phone>=15u){int32_t base=scripture_articulation[s->phone].voiced;
    s->target_voiced_q8=(base+(255-base)/3)*256;}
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
  scripture_formants(s,script->phone[pos+1u]);
  s->anticipating=1u;s->tract_shift=3u;
 }
 /* Cache stop closure and local phrase contour at the phone boundary. */
 scripture_stop_profile(s,s->phone);uint32_t cap=s->stop_closure;
 uint32_t cl=s->script_total/3u;s->stop_closure=(uint16_t)(cl<cap?cl:cap);
 s->prosody_goal=0;s->prosody_final=0;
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
/* Called only when an audible voice exists. The script is the immutable
 * control snapshot for this audio block; no flash, allocation or parsing. */
static inline uint8_t scripture_grouped(uint8_t mode){return mode==SCRIPTURE_STEP||mode==SCRIPTURE_SYLLABLE||mode==SCRIPTURE_WORD;}
static inline void scripture_script_tick(ScriptureVoice *s,const ScriptureScript *script,uint8_t held){
 if(!s->script_mode)return;
 if(held&&(s->script_pending||!s->script_was_held)){
  uint8_t pos=scripture_grouped(s->script_mode)?s->script_next:0;
  if(pos>=SCRIPTURE_STEPS||script->phone[pos]>=SCRIPTURE_END)pos=0;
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
    scripture_formants_blend(s,next,from,blend);s->anticipating=1;s->tract_shift=connected?(s->profile<SCRIPTURE_WHISPER?6u:5u):4u;
   }
  }
  s->script_left--;
 }
}
/* Phase-continuous band selection; transitions end well below Nyquist
 * for the outgoing harmonic bank. No division, allocation or extra oscillator. */
static inline void scripture_glottal_band(ScriptureVoice *s,uint32_t inc){
 if(s->glottal_inc==inc)return;
 s->glottal_inc=inc;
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
 case 4:frication=(air+slow)>>1;break;
 case 5:frication=(air+high+2*slow)>>2;break;
 case 9:frication=(air+3*slow)>>2;break; /* soft /h/ */
 case 6:frication=(high*3+air)>>2;break; /* alveolar release */
 case 8:frication=(air+slow)>>1;break; /* diffuse bilabial */
 case 10:frication=(3*air+slow)>>2;break;
 case 11:frication=(air+slow+((air-slow)>>1))>>2;break;
 case 12:frication=air-(high>>1);break;
 case 13:frication=air-(high>>2);break;
 case 14:frication=air-(slow>>1);break;
 default:break;
 }
 return frication;
}
static inline int32_t scripture_tick_source(ScriptureVoice *s,uint32_t inc,int32_t cxs){
 const uint8_t connected=scripture_connected(s->script_mode);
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
  }else s->voiced_run=0;
  uint32_t voiced_age=(uint32_t)s->voiced_run<<4;
  int32_t depth=voiced_age>13230u?90:voiced_age>4410u?(int32_t)((voiced_age-4410u)>>7):0;
  if(s->phone>=15u&&!(connected&&scripture_sonorant(s->phone)))depth=0;
  depth=(depth*(s->vibrato_q8>>8)*117)>>12;
  if(s->singing)depth*=2; /* Wider bounded sung vibrato. */
  int32_t prior_delta=s->pitch_delta;
  s->pitch_delta=(t*depth)>>15;
  /* Slow, bounded drift continues through indefinite HOLD. */
  if((s->wander_clock++&63u)==0u){int32_t rnd=(int32_t)(s->noise>>24)-128;s->wander_target=(rnd*(s->humanize_q8>>8))>>7;}
  if(!s->humanize_q8)s->wander_target=0;
  s->pitch_wander=scripture_approach(s->pitch_wander,s->wander_target);
  if(s->phone<15u)s->pitch_delta+=s->pitch_wander;
  if(!s->singing&&s->phone<15u&&s->stress&&s->phone_age<2205u)s->pitch_delta+=((int32_t)(2205u-s->phone_age)*s->stress)>>7;
  int32_t goal=(!s->singing&&s->script_active&&!s->hold_latched&&(!s->prosody_final||s->script_left<s->script_total/2u))?s->prosody_goal:0;
  s->prosody=(int16_t)scripture_approach(s->prosody,goal);
  if(!s->singing&&s->phone<15u)s->pitch_delta+=(s->prosody*(s->humanize_q8>>8))/100;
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
  pulse+=(shape*weight)>>8;
 }
 /* Profile-specific spectral tilt: softer female 1 / male 1 excitation. */
 static const uint8_t tilt[8]={2,0,3,1,1,4,2,3};
 pulse+=((s->glottal_lp-pulse)*tilt[s->profile])>>3;
 s->glottal_lp+=(pulse-s->glottal_lp)>>3;
 int32_t voiced=pulse-(s->glottal_lp>>2);
 /* The source table is already a flow derivative. The resonator numerator
  * adds another differentiating stage. Restore some low-frequency body
  * from the existing flow history, without changing phase or adding poles.
  * The external excitation is mixed later, so full VOCAL CXS is unaffected. */
 if(connected&&s->profile<SCRIPTURE_WHISPER){
  static const uint8_t body[6]={3,2,2,2,1,3};
  voiced+=((s->glottal_lp-pulse)*body[s->profile])>>3;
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
   scripture_formants_blend(s,s->diph_end,s->phone,1u);s->tract_shift=6u;s->diph_done=1;
  }
  if(s->diph_done==1u&&s->phone_age>=s->diph_at){
   scripture_formants_blend(s,s->diph_end,s->phone,s->phone==3u?2u:4u);s->tract_shift=6u;s->diph_done=2;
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
   if(tail<edge)edge=tail;if(edge>512u)edge=512u;
   s->pause_breath_gain=(uint16_t)((edge*(uint32_t)(s->humanize_q8>>8)*(uint32_t)(12+(s->breath_q8>>9)))>>16);
  }
  {int32_t d=s->target_voiced_q8-s->voiced_q8;int32_t step=d/(s->phone>=15u?8:16);s->voiced_q8+=step?step:(d>0?1:d<0?-1:0);}
  /* Faster consonant attack/release: 16-sample control update. */
  int32_t old_noise=s->noise_q8>>8,old_direct=s->direct_q8>>8;
  int32_t nd=s->target_noise_q8-s->noise_q8,dd=s->target_direct_q8-s->direct_q8;
  s->noise_q8+=nd/8?nd/8:nd;
  s->direct_q8+=dd/8?dd/8:dd;
  if(old_noise!=(s->noise_q8>>8)||old_direct!=(s->direct_q8>>8)||previous_articulation!=(s->articulation_q8>>8))scripture_noise_gains(s);
  /* Faster gain ramp at script end and deliberate pauses. */
  if(connected){
   int32_t stress=(s->script_active&&s->phone<15u)?(int32_t)s->stress*256:0;
   s->connected_stress_q8=(int16_t)scripture_tract_approach(s->connected_stress_q8,stress,5u);
  }
  if(connected&&s->phone<SCRIPTURE_SIL)s->voice_gain_q8=scripture_tract_approach(s->voice_gain_q8,s->target_gain_q8,4u);
  else s->voice_gain_q8+=(s->target_gain_q8-s->voice_gain_q8)/4;
  if(s->voice_gain_q8-s->target_gain_q8<4&&s->voice_gain_q8-s->target_gain_q8> -4)s->voice_gain_q8=s->target_gain_q8;
  /* Once the tract has reached its stable target, skip the entire control-rate sweep. */
  if(!s->tract_settled){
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
  int32_t open=(int32_t)(s->phase>>24);open=open<128?open:255-open;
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
 if(s->noise_shape_left&&connected&&s->profile<SCRIPTURE_WHISPER){
  int32_t old=scripture_frication(s->noise_shape_from,air,s->noise_slow,high);
  frication+=((old-frication)*s->noise_shape_left)>>7;
 }
 }
 if(s->noise_shape_left)s->noise_shape_left--;
 int32_t x=scripture_clamp(((voiced*vg)>>8)+((frication*ng)>>8)+((asp_noise*aspiration)>>8)+((creak_noise*rough_air)>>8),20000);
 int32_t sum=0,excitation=x-s->x2;
 for(uint8_t j=0;j<3;j++){
  ScriptureBand *c=&s->current[j];
  /* Products/sum bounded below INT32_MAX. Symmetric saturation keeps state finite. */
  int32_t y=scripture_clamp((c->a*s->y1[j]-c->r*s->y2[j]+c->b*excitation)>>14,24000);
  s->y2[j]=s->y1[j];s->y1[j]=y;
  if(j==0)sum+=y;else if(j==1)sum+=(y*(64+(int32_t)brightness))>>7;
  else sum+=(y*(16+(int32_t)brightness))>>8;
 }
 s->x2=s->x1;s->x1=x;
 /* Nasal tract approximation: low oral energy, nasal murmur and a broad
  * cancellation of upper oral formants. Place remains defined by M/N/NG
  * tract coefficients. Anticipatory nasalization only within a word. */
 s->nasal_lp+=(sum-s->nasal_lp)>>4;
 s->nasal_low+=(s->nasal_lp-s->nasal_low)>>5;
 if((s->clock&15u)==0u){int32_t nasal=(s->phone>=25u&&s->phone<=27u)?256:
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
 return scripture_clamp(output,30000);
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
