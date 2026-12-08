/* Foreground-only expressive eye sprites. No audio state changes. */
#ifndef SCRIPTURE_WITNESS_ANIM_H
#define SCRIPTURE_WITNESS_ANIM_H
#include <stdint.h>
#include "scripture_witness_frames.h"
typedef struct { uint8_t frame; } ScrWitnessAnim;
typedef struct { uint32_t age; uint8_t audible,phone,diph,partial,closure; } ScrWitnessSample;
static inline uint8_t scr_witness_reset(ScrWitnessAnim *a){uint8_t changed=a->frame!=0u;a->frame=0u;return changed;}
static inline uint8_t scr_witness_update(ScrWitnessAnim *a,ScrWitnessSample s){
 if(s.audible==2u)return 0u;
 if(!s.audible||s.phone>=39u)return scr_witness_reset(a);
 static const uint8_t gaze[39]={5,7,8,1,2,5,5,1,2,7,8,7,6,2,6,6,7,6,8,6,7,3,7,6,8,2,1,2,6,8,6,7,6,8,6,2,1,7,8};
 uint8_t frame=gaze[s.phone];
 if(s.closure==1u)frame=3u;
 else if(s.phone==21u)frame=s.age<882u?3u:s.age<2646u?4u:3u;
 else if(s.diph)frame=s.partial?1u:8u;
 uint8_t changed=a->frame!=frame;a->frame=frame;return changed;
}
#endif
