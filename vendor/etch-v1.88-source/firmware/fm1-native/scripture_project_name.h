/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_PROJECT_NAME_H
#define SCRIPTURE_PROJECT_NAME_H
#include <stdint.h>
#define SCR_NAME_MAX 12u
#define SCR_NAME_KEYS 40u
static const char scr_name_keys[41]="QWERTYUIOPASDFGHJKL-ZXCVBNM <>0123456789";
static inline uint8_t scr_name_len(const char name[13]){uint8_t n=12;while(n&&(!name[n-1]||name[n-1]==' '))--n;return n;}
static inline uint8_t scr_name_valid(const char name[13]){return scr_name_len(name)!=0;}
static inline void scr_name_init(char dst[13],const char *src){uint8_t end=src==0;for(uint8_t i=0;i<12;i++){char c=end?' ':src[i];if(!c){end=1;c=' ';}dst[i]=(c>=' '&&c<='~')?c:' ';}dst[12]=0;}
static inline uint8_t scr_name_bound(int32_t v,uint8_t max){return v<0?0:v>max?max:(uint8_t)v;}
static inline uint8_t scr_name_move(uint8_t key,int32_t dx,int32_t dy){if(key>=40)key=0;return (uint8_t)(scr_name_bound((int32_t)(key/10)+dy,3)*10+scr_name_bound((int32_t)(key%10)+dx,9));}
/* 27 SPACE, 28 BACKSPACE, 29 CLEAR. Reject overflow without altering draft. */
static inline uint8_t scr_name_press(char name[13],uint8_t *cursor,uint8_t key){
 uint8_t len=scr_name_len(name),pos=*cursor;if(pos>12)pos=12;
 if(key>=40)return 0;
 if(key==29){scr_name_init(name,0);*cursor=0;return 1;}
 if(key==28){if(pos){--pos;for(uint8_t i=pos;i<11;i++)name[i]=name[i+1];name[11]=' ';}*cursor=pos;return 1;}
 if(len>=12||pos>=12)return 0;
 for(uint8_t i=11;i>pos;i--)name[i]=name[i-1];name[pos]=scr_name_keys[key];*cursor=pos+1;return 1;
}
static inline uint8_t scr_name_cursor(const char name[13],uint8_t cursor,int32_t delta){uint8_t end=scr_name_len(name);if(cursor>end&&cursor<=12)end=cursor;return scr_name_bound((int32_t)cursor+delta,end);}
/* State 2 is the initial project created by the confirmed format journal. */
static inline uint8_t scr_name_save_kind(uint8_t fresh,uint8_t occupied,uint8_t current,uint8_t confirmed){if(!occupied)return 1;if(fresh==2&&current)return 1;if((fresh||!current)&&!confirmed)return 2;return fresh?1:0;}
#endif
