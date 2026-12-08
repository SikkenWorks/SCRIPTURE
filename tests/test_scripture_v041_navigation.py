#!/usr/bin/env python3
"""Compile the actual SAVE and NAME routing blocks with instrumented storage/UI stubs.
This tests routing only; the native flash codec is covered by v039_names.
"""
from pathlib import Path
import subprocess, tempfile
root=Path(__file__).resolve().parents[1]
n=root/'vendor/etch-v1.88-source/firmware/fm1-native'
s=(n/'bringup.c').read_text(); ui=(n/'rupture_ui.c').read_text()
def between(a,b):
 return s[s.index(a):s.index(b,s.index(a))]
helper=between('static void ru_open_project_browser(void){','static uint8_t ru_name_parent_prev')
modal=between(' /* Modal keyboard: consume keys',' /* A sequence archive is part of a project.')
unnamed_seq=between(' /* A sequence archive is part of a project.',' /* Dedicated visible RENAME shortcut')
rename=between(' /* Dedicated visible RENAME shortcut',' /* EDIT opens the phrase QWERTY')
first=between(' /* A SAVE edge from another ordinary page',' /* HOME held + SEL tap:')
second=between(' /* Physical SAVE opens the PROJECTS browser','\n if(ru_page==RU_PAGE_NAME){/* Opening key')
name_decision=between('  const uint8_t used=(uint8_t)!!(native_project_present&(1u<<(ru_project_slot-1u)));','  /* Change project explicitly and commit it')
assert 'ru_begin_name' not in helper+first+unnamed_seq
assert 'ru_open_project_browser();*pressed_ptr=0;return;' in first
assert 'ru_page==entry_page' in second
assert 'ru_name_parent_prev=ru_prev;' in s
assert 'ru_store_project' not in helper+first+unnamed_seq
assert s.index(modal)<s.index(unnamed_seq)<s.index(first)<s.index(second)
page_def='\n'.join(x for x in ui.splitlines() if x.startswith('#define RU_PAGE_'))
code='''#include <assert.h>
#include <stdint.h>
#include <stdio.h>
'''+page_def+'''
#include "scripture_project_name.h"
#include "rupture_save_route.h"
#define RU_SEQ_BANK_BASE 24u
#define SAVE (1u<<9)
#define SEL (1u<<3)
#define EDIT (1u<<6)
#define HOME (1u<<8)
#define FX (1u<<2)
static uint8_t ru_page,ru_prev,ru_project_slot,ru_selected,ru_project_new,ru_project_confirm,ru_project_feedback,ru_seq_slot=1,ru_seq_confirm,ru_manager_project,ru_manager_name,native_safe,native_updating,ru_name_error,ru_name_parent_prev,ru_home_used,ru_name_key,ru_edit_pos,selected_slot,sequence_used,first_frame;
static uint16_t native_project_present;
static uint32_t ru_home_since,etch_ms=1;
static char ru_edit_name[13];
static unsigned reads,writes,opens,commits,renames,seq_writes;
static uint8_t etch_store_project_selected(void){return selected_slot;}
static void native_project_browser_refresh(void){reads++;}
static void ru_nav_to(uint8_t page){ru_prev=ru_page;ru_page=page;ru_project_confirm=0;ru_project_feedback=0;}
static uint8_t ru_seq_slot_used(uint8_t slot){(void)slot;return sequence_used;}
static void ru_begin_name(uint8_t sequence,uint8_t save_after){(void)sequence;ru_name_parent_prev=ru_prev;ru_nav_to(RU_PAGE_NAME);opens++;if(!save_after)renames++;}
static void ru_commit_name(void){if(scr_name_valid(ru_edit_name)){commits++;writes++;ru_page=ru_prev;}}
static void ru_manager_commit_name(void){commits++;writes++;ru_page=ru_prev;}
static void ru_seq_slot_action(uint8_t save){seq_writes+=save;}
static void ru_project_action(uint8_t save){if(!save)return;
'''+name_decision+'''
 writes++;
}
'''+helper+'''
static void route(uint32_t buttons,uint32_t *pressed_ptr){
 uint32_t pressed=*pressed_ptr;uint8_t entry_page=ru_page;int32_t dm=0,dd=0,up=0,select=0;
'''+modal+unnamed_seq+rename+first+second+'''
}
static void reset(uint8_t page,uint8_t slot,uint8_t fresh,uint16_t mask){
 ru_page=page;ru_prev=RU_PAGE_PLAY;selected_slot=slot;ru_project_new=fresh;native_project_present=mask;ru_project_slot=slot+1;
 ru_project_confirm=0;ru_manager_name=0;native_safe=0;native_updating=0;ru_home_used=0;ru_home_since=0;
 reads=writes=opens=commits=renames=seq_writes=0;sequence_used=1;ru_name_error=0;scr_name_init(ru_edit_name,0);
}
static void press(uint32_t bits){uint32_t edge=bits;route(bits,&edge);}
int main(void){
 unsigned cases=0;
 for(unsigned page=0;page<RU_PAGE_COUNT;page++){
  if(ru_save_destination(page)!=RU_SAVE_PROJECT_MENU||page==RU_PAGE_PROJECTS)continue;
  for(unsigned slot=0;slot<12;slot++)for(unsigned fresh=0;fresh<=2;fresh++)for(unsigned occupied=0;occupied<=1;occupied++){
   reset(page,slot,fresh,occupied?(1u<<slot):0);
   press(SAVE);assert(ru_page==RU_PAGE_PROJECTS&&ru_project_slot==slot+1&&selected_slot==slot&&reads==1&&!writes&&!opens);
   uint32_t edge=0;route(SAVE,&edge);assert(ru_page==RU_PAGE_PROJECTS&&!writes&&!opens);
   press(SAVE);
   unsigned kind=scr_name_save_kind(fresh,occupied,1,0);
   if(kind==2){assert(ru_page==RU_PAGE_PROJECTS&&ru_project_confirm==1&&!writes&&!opens);press(SAVE);kind=1;}
   if(kind==1){assert(ru_page==RU_PAGE_NAME&&opens==1&&!writes);route(SAVE,&edge);assert(!writes);press(HOME);assert(ru_page==RU_PAGE_PROJECTS&&ru_prev==page&&!writes);}
   else assert(ru_page==RU_PAGE_PROJECTS&&writes==1&&!opens);
   cases++;
  }
 }
 reset(RU_PAGE_PLAY,0,2,1);press(SAVE);press(SAVE);scr_name_init(ru_edit_name,"HELLO");press(SAVE);assert(writes==1&&commits==1&&ru_page==RU_PAGE_PROJECTS&&ru_prev==RU_PAGE_PLAY);
 reset(RU_PAGE_PLAY,0,0,3);press(SAVE);ru_project_slot=2;press(EDIT);assert(ru_page==RU_PAGE_NAME&&renames==1&&!writes);press(SAVE);assert(writes==1&&ru_page==RU_PAGE_PROJECTS);
 reset(RU_PAGE_PLAY,0,0,3);press(SAVE);ru_project_slot=2;press(SAVE);assert(ru_project_confirm==1&&!writes);press(SAVE);assert(writes==1&&!opens);
 for(unsigned p=RU_PAGE_SEQ;p<=RU_PAGE_SEQ_SLOTS;p++){
  reset(p,0,1,0);press(SAVE);assert(ru_page==RU_PAGE_PROJECTS&&!writes&&!opens&&!seq_writes);
  reset(p,0,0,1);press(SAVE);assert(ru_page==RU_PAGE_SEQ_SLOTS&&!writes&&!opens);assert(seq_writes==(p==RU_PAGE_SEQ_SLOTS));
 }
 reset(RU_PAGE_PLAY,0,1,0);press(SAVE|FX);assert(ru_page==RU_PAGE_PLAY&&!opens&&!writes);
 reset(RU_PAGE_PLAY,0,1,0);press(SAVE|HOME);assert(ru_page==RU_PAGE_PLAY&&!opens&&!writes);
 reset(RU_PAGE_PLAY,0,1,0);native_safe=1;press(SAVE);assert(ru_page==RU_PAGE_PLAY&&!writes);
 reset(RU_PAGE_PLAY,0,1,0);native_updating=1;press(SAVE);assert(ru_page==RU_PAGE_PLAY&&!writes);
 reset(RU_PAGE_PLAY,0,1,0);press(SAVE|SEL);assert(ru_page==RU_PAGE_PROJECTS&&!opens&&!writes);
 printf("PASS %u project navigation/save state combinations; held SAVE, cancellation, commit, rename, overwrite, sequence exceptions and guards\\n",cases);
}
'''
with tempfile.TemporaryDirectory() as d:
 f=Path(d)/'navigation.c';f.write_text(code)
 for flags in [['-O2'],['-O1','-fsanitize=address,undefined','-fno-sanitize-recover=all','-no-pie']]:
  subprocess.run(['cc','-std=c11',*flags,'-I',str(n),str(f),'-o',str(Path(d)/'test')],check=True)
  subprocess.run([str(Path(d)/'test')],check=True)
