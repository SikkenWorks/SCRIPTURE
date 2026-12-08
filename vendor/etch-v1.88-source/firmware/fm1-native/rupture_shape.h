/* RUPTURE: optional four-parameter post-CXS sound shaper.
 * Pure deterministic fixed-point DSP; zeroed controls preserve baseline PCM.
 * SPDX-License-Identifier: GPL-3.0-only */
#ifndef RUPTURE_SHAPE_H
#define RUPTURE_SHAPE_H
#include <stdint.h>
static inline int32_t rupture_shape_clamp(int32_t x){
 return (int32_t)(x>32767?32767:x< -32767?-32767:x);
}
static inline int32_t rupture_shape_sample(int32_t *body_low,int32_t sample,
     uint8_t weight,uint8_t bite,uint8_t punch,uint32_t cycles){
 /* 220 Hz approx at 44.1kHz. One existing one-pole state is reused.
  * Both controls have musically distinct, SUSTAINED frequency response:
  * WEIGHT: gentle bass shelf plus controlled high-band attenuation.
  * PUNCH: high-band transient/edge emphasis throughout the held note,
  *        retaining the familiar first-eight-cycle attack accent.
  * At WEIGHT=PUNCH=0 the original PCM is bit-identical; no new state or
  * buffer is needed, and all products fit within signed 32 bits. */
 *body_low+=(sample-*body_low)/32;
 if(weight){
  /* Expand the original shelf algebraically; the unity term is an
   * integer sample, so factoring it out preserves signed rounding. */
  int32_t weighted=sample+(((3*(*body_low)-sample)*(int32_t)weight)>>8);
  sample=rupture_shape_clamp(weighted);
 }
 /* Original odd-order soft saturation / bite preserved. */
 if(bite){
  /* Exact signed Q22 product without a 64-bit multiplication. The input
   * is bounded to signed 16-bit by CXS and the WEIGHT clamp. Split the signed
   * product at bit 16; the nonnegative remainder retains all rounding. */
  int32_t x=sample;
  int32_t reduced=(x*x)>>15;
  int32_t p=x*(32767-reduced);
  int32_t high=(p>>16)*(int32_t)bite;
  uint32_t low=((uint32_t)p&65535u)*(uint32_t)bite;
  sample=rupture_shape_clamp(x+((high+(int32_t)(low>>16))>>6));
 }
 if(punch){
  /* Persistent emphasis: never stop PUNCH after oscillator cycle eight.
   * 3/512 scale gives a strong but bounded colour at high knob settings. */
  /* Exact single-product shelf, complementary to WEIGHT. */
  int32_t shaped=sample+(((sample-3*(*body_low))*(int32_t)punch)>>8);
  sample=rupture_shape_clamp(shaped);
  if(cycles<8u){
   int32_t taper=(int32_t)(8u-cycles);
   sample=rupture_shape_clamp(sample+((sample*(int32_t)punch*taper)>>12));
  }
 }
 return sample;
}
#endif
