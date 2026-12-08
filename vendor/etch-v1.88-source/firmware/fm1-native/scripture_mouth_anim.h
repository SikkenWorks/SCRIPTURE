/* UI-only phonetic lip sync. No timer, audio callback or dynamic allocation. */
#ifndef SCRIPTURE_MOUTH_ANIM_H
#define SCRIPTURE_MOUTH_ANIM_H
#include <stdint.h>
#include "scripture_mouth_frames.h"
typedef struct { uint8_t frame,pose,phone; } ScrMouthAnim;
typedef struct { uint32_t age; uint8_t audible,phone,diph,partial; } ScrMouthSample;
static inline uint8_t scr_mouth_reset(ScrMouthAnim *a){uint8_t changed=a->frame!=0u;a->frame=a->pose=0u;a->phone=255u;return changed;}
static inline uint8_t scr_mouth_update(ScrMouthAnim *a,ScrMouthSample s){
 if(s.audible==2u)return 0u; /* interrupted snapshot: retain last valid pose */
 if(!s.audible||s.phone>=39u)return scr_mouth_reset(a);
 uint8_t p=scr_mouth_phone[s.phone][s.diph!=0u];
 uint8_t frame=p;
 /* The DSP's first connected diphthong gesture is partial, not its final pose. */
 if(s.partial&&scr_mouth_phone[s.phone][0]!=p)frame=scr_mouth_partial[s.phone];
 /* Adjacent sounds never close the mouth just to start a new sprite loop.
  * A single supplied direct transition is allowed only at the actual onset.
  * Late UI updates skip intermediate art, not audio time. */
 else if(a->pose&&a->pose!=p&&a->phone!=s.phone&&s.age<882u){
  uint8_t t=scr_mouth_transition[a->pose][p];if(t)frame=t;
 }
 uint8_t changed=a->frame!=frame;a->frame=frame;a->pose=p;a->phone=s.phone;return changed;
}
#endif
