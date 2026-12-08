/* SPDX-License-Identifier: GPL-3.0-only
 * SCRIPTURE: nine sequential church frames, 180ms each. Foreground only.
 */
#ifndef RU_SAVER_LOOP_H
#define RU_SAVER_LOOP_H
#include <stdint.h>
#define RU_SAVER_FRAME_COUNT 9u
#define RU_SAVER_FRAME_MS 180u
static inline uint8_t ru_saver_step(uint8_t *frame,uint32_t *last,uint32_t now){
 uint32_t elapsed=now-*last;
 if(elapsed<RU_SAVER_FRAME_MS)return 0u;
 uint32_t steps=elapsed/RU_SAVER_FRAME_MS;
 *last+=steps*RU_SAVER_FRAME_MS;
 uint8_t next=(uint8_t)((*frame+steps%RU_SAVER_FRAME_COUNT)%RU_SAVER_FRAME_COUNT);
 if(next==*frame)return 0u;
 *frame=next;return 1u;
}
#endif
