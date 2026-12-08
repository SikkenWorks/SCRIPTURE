/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "scripture_voice.h"
/* Compare the connected source independently of the vocal tract. This is
 * not a speech intelligibility test. Use actual band-selected table data. */
static double harmonic(const int32_t *x,unsigned n,unsigned k){
 double re=0,im=0;
 for(unsigned i=0;i<n;i++){double t=6.283185307179586*k*i/n;re+=x[i]*cos(t);im+=x[i]*sin(t);}
 return re*re+im*im;
}
static double ratio(const int32_t *x,unsigned n){
 double e=0;for(unsigned k=5;k<=16;k++)e+=harmonic(x,n,k);
 return 10*log10(e/harmonic(x,n,1));
}
int main(void){
 static const uint8_t tilt[6]={2,0,3,1,1,4},body[6]={3,2,2,2,1,3};
 unsigned improved=0,cases=0;double sum=0;
 for(unsigned p=0;p<6;p++){
  int32_t last=0;for(unsigned i=0;i<256;i++){
   int32_t w=scripture_human_air_window(i<<24,p);
   assert(w>=0&&w<=127);assert(w-last<=2&&last-w<=2);last=w;
  }assert(last==0);
  for(unsigned period=512;period>=128;period/=2){
   uint32_t inc=(uint32_t)(0x100000000ull/period);
   ScriptureVoice s;scripture_reset(&s);scripture_glottal_band(&s,inc);
   int32_t old[512],fresh[512],lp=0,flow=0;
   for(unsigned rep=0;rep<24;rep++)for(unsigned i=0;i<period;i++){
    uint32_t phase=i*inc;unsigned idx=phase>>25,frac=(phase>>17)&255u,b=s.glottal_band;
    const int16_t *wave=b?scripture_glottal_banks[b-1][p]:scripture_glottal_unique[p];
    int32_t pulse=scripture_glottal_read(wave,idx,frac);
    if(s.glottal_mix){int32_t next=scripture_glottal_read(scripture_glottal_banks[b][p],idx,frac);pulse+=((next-pulse)*s.glottal_mix)>>8;}
    fresh[i]=scripture_human_source(pulse,&flow,inc,p);
    pulse+=((lp-pulse)*tilt[p])>>3;lp+=(pulse-lp)>>3;
    old[i]=pulse-(lp>>2)+(((lp-pulse)*body[p])>>3);
    assert(flow>=-32768&&flow<=32767&&fresh[i]>=-32768&&fresh[i]<=32767);
   }
   double a=ratio(old,period),b=ratio(fresh,period);assert(isfinite(a)&&isfinite(b));
   printf("source profile %u, %u Hz: H5-H16/H1 %.2f -> %.2f dB\n",p+1,44100/period,a,b);
   improved+=b<a;sum+=b-a;cases++;
  }
 }
 assert(improved>=15);printf("PASS %u/%u harmonic ratios reduced; mean delta %.2f dB\n",improved,cases,sum/cases);
 /* Full fixed-point voice at pitch extremes and in all eight profiles. */
 static const uint32_t incs[]={1u,0x00100000u,0x01000000u,0x01800000u,0x04000000u,0x08000000u,0x18000000u,0x30000000u};
 unsigned voice_cases=0;
 for(unsigned p=0;p<8;p++)for(unsigned phone=0;phone<40;phone++)for(unsigned k=0;k<8;k++){
  ScriptureVoice v;scripture_reset(&v);v.script_mode=SCRIPTURE_PHRASE;
  scripture_prepare(&v,phone,p,100,65);
  for(unsigned i=0;i<512;i++){int32_t y=scripture_tick(&v,incs[k]);assert(y>=-30000&&y<=30000);}
  scripture_note_reset(&v);assert(v.glottal_lp==0);voice_cases++;
 }
 printf("PASS %u full voice/pitch cases (extreme phase increments included), 1536 phase-window checks\n",voice_cases);
 return 0;
}
