/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_SAVE_HOLD_H
#define SCRIPTURE_SAVE_HOLD_H
#include <stdint.h>
#define SCR_SAVE_HOLD_MS 650u
typedef struct {uint32_t since;uint8_t phase;} ScriptureSaveHold;
enum {SCR_SAVE_NONE, SCR_SAVE_APPLY, SCR_SAVE_PROMPT, SCR_SAVE_CONFIRM};
/* phase 2 requires release; phase 3 awaits a separate physical press. */
static inline uint8_t scripture_save_event(ScriptureSaveHold *h,uint32_t now,uint8_t held,uint8_t edge){
 if(h->phase==0u){if(held&&edge){h->since=now;h->phase=1u;}return SCR_SAVE_NONE;}
 if(h->phase==1u){
  if((uint32_t)(now-h->since)>=SCR_SAVE_HOLD_MS){h->phase=held?2u:3u;return SCR_SAVE_PROMPT;}
  if(!held){h->phase=0u;return SCR_SAVE_APPLY;}return SCR_SAVE_NONE;
 }
 if(h->phase==2u){if(!held)h->phase=3u;return SCR_SAVE_NONE;}
 if(held&&edge){h->phase=0u;return SCR_SAVE_CONFIRM;}return SCR_SAVE_NONE;
}
static inline uint8_t scripture_save_slot(uint8_t mask,uint8_t active){
 for(uint8_t i=0;i<8;i++)if(!(mask&(1u<<i)))return i;
 return active<8u?active:0u;
}
#endif
