#!/usr/bin/env python3
# Compile the actual EDIT branch with a minimal host fixture (no GPIO/IRQ).
from pathlib import Path
import tempfile,subprocess
root=Path(__file__).resolve().parents[1]; n=root/'vendor/etch-v1.88-source/firmware/fm1-native'
s=(n/'bringup.c').read_text(); a=s.index('  if(ru_script_text_edit){',s.index('static void ru_handle_input(')); b=s.index('  if((pressed&(1u<<13))',a)
code=r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_text.h"
#include "scripture_memory.h"
#include "scripture_save_hold.h"
static ScriptureSaveHold ru_script_save_hold;
static ScriptureScript ru_script;
static ScripturePersonality ru_personality;
static uint8_t ru_script_text_edit,ru_home_used,ru_script_status,ru_script_prior_status,ru_script_key,ru_script_cursor,ru_script_draft_loop,ru_script_draft_rate,ru_phrase_slot,ru_phrase_active,ru_phrase_open,ru_phrase_notice,ru_main_wave,ru_sub_blend_amount[2],ru_script_advanced,ru_script_edit,first_frame;
static uint32_t etch_ms,ru_home_since,dirty;
static char ru_script_text[SCRIPTURE_TEXT_MAX+1],ru_script_draft[SCRIPTURE_TEXT_MAX+1];
static struct {ScripturePhraseBank phrases;} native_preset_dsp;
static struct {ScriptureScript scripture_script;ScripturePersonality scripture_personality;uint8_t main_wave,sub_blend[2];} native_controls;
static void fm1_irq_off(void){} static void fm1_irq_enable_all(void){} static void ru_touch_active_refresh(void){} static void ru_touch_reverb_sync(void){} static void ru_mark_dirty(void){dirty++;}
static int32_t ui_bound(int32_t v,int32_t l,int32_t h){return v<l?l:v>h?h:v;}
static void input(uint32_t buttons,uint32_t pressed,int32_t dm,int32_t dd,int32_t up,int32_t down,int32_t select){uint32_t *pressed_ptr=&pressed;const uint8_t ru_touch_wave_before=ru_main_wave;
'''+s[a:b]+r'''
}
#define SAVE (1u<<9)
#define HOME (1u<<8)
static void step(uint32_t ms,uint32_t buttons,uint32_t edge,int dm){etch_ms=ms;input(buttons,edge,dm,0,0,0,0);}
static void edit(const char *draft){ru_script_text_edit=1;ru_script_save_hold=(ScriptureSaveHold){0};ru_phrase_open=0;ru_home_used=0;ru_script_status=ru_script_prior_status=0;strcpy(ru_script_draft,draft);ru_script_cursor=strlen(draft);ru_script_draft_rate=100;ru_script_draft_loop=2;}
static void longpress(uint32_t t){step(t,SAVE,SAVE,0);step(t+649,SAVE,0,0);assert(ru_script_save_hold.phase==1);step(t+650,SAVE,0,0);assert(ru_script_save_hold.phase==2);step(t+1000,SAVE,0,0);assert(ru_script_save_hold.phase==2);step(t+1010,0,0,0);assert(ru_script_save_hold.phase==3);}
int main(void){
 strcpy(ru_script_text,"HELLO");assert(scripture_compile(ru_script_text,&ru_script)<=1);ru_script.mode=SCRIPTURE_PHRASE;ru_phrase_active=255;ru_main_wave=1;
 edit("MY NAME");step(100,SAVE,SAVE,0);assert(!dirty&&ru_script_text_edit);step(200,0,0,0);assert(dirty==1&&!ru_script_text_edit&&!native_preset_dsp.phrases.mask&&!strcmp(ru_script_text,"MY NAME"));
 edit("GOOD MORNING");longpress(1000);assert(dirty==1&&ru_script_text_edit&&!native_preset_dsp.phrases.mask&&!strcmp(ru_script_text,"MY NAME"));step(2050,0,0,3);assert(ru_phrase_slot==3);step(2100,SAVE,SAVE,0);assert(dirty==2&&ru_phrase_open&&!ru_script_text_edit&&ru_phrase_active==3&&native_preset_dsp.phrases.mask==8&&!strcmp(ru_script_text,"GOOD MORNING"));
 char text[64];ScriptureScript copy=ru_script;assert(scripture_phrase_recall(&native_preset_dsp.phrases,3,text,&copy)&&!strcmp(text,"GOOD MORNING"));assert(!memcmp(copy.phone,ru_script.phone,sizeof copy.phone));
 edit("DO NOT SAVE");longpress(3000);assert(ru_phrase_slot==0);step(4050,HOME,HOME,0);step(4100,HOME,0,0);step(4150,0,0,0);assert(ru_script_text_edit&&!ru_script_save_hold.phase&&!strcmp(ru_script_draft,"DO NOT SAVE")&&dirty==2&&native_preset_dsp.phrases.mask==8);step(4200,HOME,HOME,0);assert(!ru_script_text_edit);
 edit("REPLACEMENT");longpress(5000);step(6050,0,0,3);step(6100,SAVE,SAVE,0);assert(ru_phrase_active==3&&dirty==3&&native_preset_dsp.phrases.mask==8);assert(scripture_phrase_recall(&native_preset_dsp.phrases,3,text,&copy)&&!strcmp(text,"REPLACEMENT"));
 ScripturePhraseBank old=native_preset_dsp.phrases;edit("");longpress(7000);step(8050,0,0,3);step(8100,SAVE,SAVE,0);assert(ru_script_text_edit&&ru_script_status==3&&dirty==3&&!memcmp(&old,&native_preset_dsp.phrases,sizeof old));
 edit("HELLO");step(9000,SAVE,SAVE,0);step(9700,0,0,0);assert(ru_script_save_hold.phase==3&&dirty==3);step(9750,SAVE,SAVE,0);assert(dirty==4&&native_preset_dsp.phrases.mask==9);
 for(unsigned mask=0;mask<256;mask++)for(unsigned active=0;active<9;active++){unsigned slot=scripture_save_slot(mask,active);assert(slot<8);if(mask!=255){assert(!(mask&(1u<<slot)));assert((mask&((1u<<slot)-1u))==((1u<<slot)-1u));}else assert(slot==(active<8?active:0));}
 ScriptureSaveHold h={0};assert(scripture_save_event(&h,0xffffff00u,1,1)==SCR_SAVE_NONE);assert(scripture_save_event(&h,0x0000018au,1,0)==SCR_SAVE_PROMPT);assert(scripture_save_event(&h,0x00000200u,0,0)==SCR_SAVE_NONE);assert(scripture_save_event(&h,0x00000300u,1,1)==SCR_SAVE_CONFIRM);
 puts("PASS exact native EDIT branch: tap apply, 650ms hold, release, choose, confirm, replace, HOME held/cancel, empty rejection, late release, time wrap, 2304 slot choices");return 0;
}
'''
with tempfile.TemporaryDirectory() as d:
 f=Path(d)/'test.c';f.write_text(code);exe=Path(d)/'test';subprocess.run(['cc','-std=c11','-O1','-g','-fsanitize=address,undefined','-fno-sanitize-recover=all','-no-pie','-I',str(n),str(f),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
