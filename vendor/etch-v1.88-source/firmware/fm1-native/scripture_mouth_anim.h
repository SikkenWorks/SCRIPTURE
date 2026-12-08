/* UI-only wall-clock playback; no audio callbacks or dynamic allocation. */
#ifndef SCRIPTURE_MOUTH_ANIM_H
#define SCRIPTURE_MOUTH_ANIM_H
#include <stdint.h>
#include "scripture_mouth_frames.h"
typedef struct { uint32_t started_ms; uint16_t frame; uint8_t playing; } ScrMouthAnim;
static inline uint8_t scr_mouth_update(ScrMouthAnim *a,uint32_t now,uint8_t playing){
 uint16_t previous=a->frame;
 if(!playing){a->playing=0u;a->frame=0u;}
 else{
  if(!a->playing){a->playing=1u;a->started_ms=now;}
  uint32_t elapsed=now-a->started_ms;
  uint32_t frame=(elapsed/1000u)*30u+((elapsed%1000u)*30u)/1000u;
  a->frame=(uint16_t)(frame%SCR_MOUTH_COUNT);
 }
 /* Identical source frames do not require new LCD paint. */
 return (uint8_t)(scr_mouth_timeline[previous]!=scr_mouth_timeline[a->frame]);
}
#endif
