#!/usr/bin/env python3
"""Exercise the actual UI reset and preset restore blocks using the real text/memory codecs."""
from pathlib import Path
import tempfile,subprocess
root=Path(__file__).resolve().parents[1]
n=root/'vendor/etch-v1.88-source/firmware/fm1-native'
s=(n/'bringup.c').read_text(); ui=(n/'rupture_ui.c').read_text()
a=s.index('static void ru_scripture_reset(void){'); b=s.index('static void native_new_project(void){',a)
reset=s[a:b]
a=s.index(' ru_scripture_reset();',s.index('static void native_preset_dsp_restore(uint8_t slot){'));b=s.index(' /* Tagged CXS preset performance',a)
restore=s[a:b]
assert 'ru_word=' not in reset+restore
assert 'ru_word=scripture_word_default;scripture_word_store' in s[s.index('static void native_new_project(void){'):s.index('/* NEW is always')]
assert 'ru_scripture_reset();\n native_controls.main_wave=ru_main_wave;' in s
assert 'ru_page==RU_PAGE_GLIDE || ru_page==RU_PAGE_BEND' in s
assert 'ru_glide_tunnel_play_step(' not in s
assert 'page==RU_PAGE_ENV||page==RU_PAGE_GLIDE' in ui
code='''#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_text.h"
#include "scripture_memory.h"
#include "scripture_word.h"
#include "scripture_save_hold.h"
static ScriptureSaveHold ru_script_save_hold;
static ScriptureScript ru_script;
static ScripturePersonality ru_personality;
static ScriptureWordSettings ru_word;
static char ru_script_text[SCRIPTURE_TEXT_MAX+1];
static uint8_t ru_script_edit,ru_script_text_edit,ru_script_advanced,ru_script_status,ru_phrase_active,ru_phrase_open,ru_phrase_slot,ru_phrase_notice;
static uint8_t ru_main_wave,ru_sub_type[2],ru_sub_oct[2],ru_sub_detune[2],ru_sub_drift[2],ru_sub_blend_amount[2];
static struct {uint32_t scripture_valid; ScripturePackedMemory scripture[1];} native_preset_dsp;
static unsigned scripture_memory_index(uint32_t mask,unsigned slot){assert(mask==(1u<<slot));return 0;}
'''+reset+'\nstatic void restore(unsigned slot){\n'+restore+'''\n}
static void check_defaults(void){
 assert(ru_script.mode==SCRIPTURE_SYLLABLE && scripture_sustain_ui(&ru_script)==2 && ru_script.sustain==SCRIPTURE_SUSTAIN_HOLD && !ru_script.loop);
 assert(ru_sub_oct[0]==4 && ru_main_wave==1 && ru_sub_blend_amount[0]==0);
 ScriptureRoute r=scripture_route(ru_main_wave,ru_sub_blend_amount[0],ru_personality.cxs_source);
 assert(r.formant==100 && !r.human && scripture_route_weight(r)==32768 && scripture_route_source(r)==256);
 assert(!strcmp(ru_script_text,"HELLO") && ru_script.phone[0]==21);
 assert(ru_phrase_active==255 && !ru_phrase_open);
}
int main(void){
 unsigned count=0;
 for(unsigned mode=0;mode<8;mode++)for(unsigned profile=0;profile<8;profile++)for(unsigned sustain=0;sustain<4;sustain++){
  ru_word=scripture_word_default;ru_word.sib_level=23;ru_word.syll_in=67;ru_word.attack=99;
  ScriptureWordSettings saved_word=ru_word;
  ru_script.mode=mode;ru_sub_oct[0]=profile;ru_script.sustain=sustain%3;
  ru_scripture_reset();check_defaults();
  assert(!memcmp(&ru_word,&saved_word,sizeof ru_word));
  ScriptureMemory m={0};m.script=ru_script;m.script.mode=mode; m.script.loop=sustain==1; m.script.sustain=sustain==2?1:sustain==3?2:0;
  m.personality=scripture_personality_default;m.personality.cxs_source=scripture_route_encode((ScriptureRoute){37,63});
  m.enabled=1;m.phone=7;m.profile=profile;m.breath=31;m.tone=59;m.blend=37;strcpy(m.text,"HELLO");
  assert(scripture_memory_pack(&native_preset_dsp.scripture[0],&m));
  unsigned slot=(count%32);native_preset_dsp.scripture_valid=1u<<slot;
  restore(slot);
  assert(ru_script.mode==mode && ru_script.sustain==m.script.sustain && ru_script.loop==m.script.loop && ru_sub_oct[0]==profile && ru_main_wave==1);
  ScriptureRoute r=scripture_route(ru_main_wave,ru_sub_blend_amount[0],ru_personality.cxs_source);assert(r.human==37 && r.formant==63);
  assert(!memcmp(&ru_word,&saved_word,sizeof ru_word));
  native_preset_dsp.scripture_valid=0;restore(slot);check_defaults();count++;
 }
 printf("PASS %u reset/legacy/packed preset restore combinations; WORD settings preserved\\n",count);
 return 0;
}
'''
with tempfile.TemporaryDirectory() as d:
 f=Path(d)/'defaults.c';f.write_text(code);exe=Path(d)/'test'
 subprocess.run(['cc','-std=c11','-O1','-g','-fsanitize=address,undefined','-fno-sanitize-recover=all','-no-pie','-I',str(n),str(f),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
