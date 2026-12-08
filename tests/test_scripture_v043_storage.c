/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "scripture_project_name.h"
#include "native_project_codec.h"
#include "scripture_factory.h"
#include "scripture_word_store.h"
#include "rupture_patch_state.h"
static uint8_t flash[0x100000],backup[0x100000];
static struct etch_wave_library lib,decoded;
static struct etch_native_pattern seq,seq_loaded;
static struct etch_project_settings project,loaded;
static struct etch_preset_dsp_bank dsp,dsp_loaded;
static int remaining=-1,erases,writes;
static int rd(uint32_t a,void *d,uint32_t n){if(a>sizeof flash||n>sizeof flash-a)return -1;memcpy(d,flash+a,n);return 0;}
static int erase(uint32_t a){assert(a>=ETCH_STORE_OWNED_BASE&&a+4096<=ETCH_STORE_OWNED_END&&!(a&4095));erases++;memset(flash+a,255,4096);return 0;}
static int wr(uint32_t a,const void *p,uint32_t n){assert(a>=ETCH_STORE_OWNED_BASE&&a+n<=ETCH_STORE_OWNED_END&&n<=256&&(a&255)+n<=256);if(remaining==0)return -1;if(remaining>0)remaining--;writes++;const uint8_t *b=p;for(uint32_t i=0;i<n;i++){assert((flash[a+i]&b[i])==b[i]);flash[a+i]&=b[i];}return 0;}
static const struct etch_store_io io={rd,erase,wr};
static void keytype(char name[13],uint8_t *pos,const char *text){for(;*text;text++){const char *k=strchr(scr_name_keys,*text);assert(k);assert(scr_name_press(name,pos,(uint8_t)(k-scr_name_keys)));}}
static void keyboard(void){
 char name[13];uint8_t pos=0;
 scr_name_init(name,0);assert(!scr_name_valid(name)&&!pos);
 keytype(name,&pos,"HELLO WORLD1");assert(pos==12&&!memcmp(name,"HELLO WORLD1",12));assert(!scr_name_press(name,&pos,0));assert(!memcmp(name,"HELLO WORLD1",12));
 assert(scr_name_press(name,&pos,28)&&pos==11);assert(!memcmp(name,"HELLO WORLD ",12));
 pos=scr_name_cursor(name,pos,-6);assert(pos==5);assert(scr_name_press(name,&pos,19));assert(!memcmp(name,"HELLO- WORLD",12));
 assert(scr_name_press(name,&pos,28));assert(!memcmp(name,"HELLO WORLD ",12));
 assert(scr_name_press(name,&pos,29));assert(!scr_name_valid(name)&&pos==0);
 keytype(name,&pos,"A B  C");assert(!memcmp(name,"A B  C",6));assert(pos==6);
 scr_name_init(name,"OLD NAME");assert(scr_name_len(name)==8);pos=8;
 assert(scr_name_press(name,&pos,28));assert(scr_name_press(name,&pos,0));assert(!memcmp(name,"OLD NAMQ",8));
 scr_name_init(name,"A");pos=1;assert(scr_name_press(name,&pos,27));assert(pos==2);assert(scr_name_press(name,&pos,0));assert(!memcmp(name,"A Q",3));
 for(unsigned k=0;k<40;k++)for(int x=-12;x<=12;x++)for(int y=-5;y<=5;y++){unsigned moved=scr_name_move(k,x,y);assert(moved<40);}
 for(unsigned fresh=0;fresh<3;fresh++)for(unsigned used=0;used<2;used++)for(unsigned cur=0;cur<2;cur++)for(unsigned conf=0;conf<2;conf++){
  unsigned kind=scr_name_save_kind(fresh,used,cur,conf);if(!used||(fresh==2&&cur))assert(kind==1);else if((fresh||!cur)&&!conf)assert(kind==2);else assert(kind==(fresh?1:0));
 }
 /* Fuzz every editor operation, keeping sentinel and printable bytes intact. */
 unsigned rng=123;for(unsigned i=0;i<100000;i++){rng=rng*1664525u+1013904223u;unsigned k=(rng>>16)%40u;pos=scr_name_cursor(name,pos,(int)((rng>>9)%9)-4);scr_name_press(name,&pos,k);assert(pos<=12&&name[12]==0&&scr_name_len(name)<=12);for(int j=0;j<12;j++)assert(name[j]>=' '&&name[j]<='~');}
 puts("PASS QWERTY: insert, middle edit, digits, spaces, backspace, clear, full field, 11000 navigation cases, 24 save routes, 100000 editor events");
}
static uint32_t u32(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
/* Inspect exact v13 record payloads, not just decoded fields. */
static const uint8_t *record(const uint8_t *f,unsigned slot,uint32_t *len){
 const uint8_t *a=f+ETCH_STORE_OWNED_BASE,*b=a+ETCH_STORE_OWNED_BANK_BYTES;
 const uint8_t *bank=(u32(b+4)==13&&(u32(a+4)!=13||u32(b+8)>u32(a+8)))?b:a;
 assert(u32(bank+4)==13);const uint8_t *item=bank+256+8+24*slot;*len=u32(item+4);assert(*len&&u32(item)+*len<=ETCH_STORE_OWNED_BANK_BYTES-256);return bank+256+u32(item);
}
static void same_payloads(void){for(unsigned s=0;s<2;s++){uint32_t a,b;const uint8_t *x=record(backup,s,&a),*y=record(flash,s,&b);assert(a==b&&!memcmp(x,y,a));}}
static void names(const char *a,const char *b){uint16_t mask;char v[12][12];assert(etch_store_projects(&io,&mask,v)==0&&mask==3);char x[13],y[13];scr_name_init(x,a);scr_name_init(y,b);char actual[13];scr_name_init(actual,v[0]);assert(!memcmp(actual,x,12));scr_name_init(actual,v[1]);assert(!memcmp(actual,y,12));}
static void storage(void){
 memset(flash,255,sizeof flash);flash[0x97001]=0x55;flash[0xe0000]=0xaa;
 project.seq_length=16;project.seq_gate=75;project.tempo=120;project.source_version=36;
 etch_fx_defaults(&project.global_fx);ru_fxm_defaults(&project.rupture_fx);rupture_eq2_defaults(&project.eq2,1);ru_v190_defaults(&project.v190);etch_project_bind_preset_dsp(&project,&dsp);etch_project_bind_preset_dsp(&loaded,&dsp_loaded);etch_perf_init(&dsp.performance);etch_key_groups_init(&dsp.groups);
 ScriptureWordSettings w=scripture_word_default;w.syll_in=67;w.syll_out=13;w.sib_level=41;w.sib_soft=58;w.sib_in=21;w.sib_out=32;scripture_word_store(&project.global_fx,w);project.preset_valid=1;project.preset_fx[0]=project.global_fx;w.syll_in=4;w.syll_out=99;w.sib_level=78;w.sib_soft=12;w.sib_in=3;w.sib_out=97;scripture_word_store(&project.preset_fx[0],w);
 lib.valid[0]=1;lib.patches[0].valid=1;ScriptureMemory m;assert(scripture_factory_make(0,0,&m));assert(scripture_phrase_store(&dsp.phrases,0,m.text,&m.script));
 char draft[13];uint8_t pos=0;scr_name_init(draft,0);keytype(draft,&pos,"HELLO 2026");
 etch_store_project_select(0);etch_store_project_name(draft);assert(etch_store_save_project(&io,&lib,&seq,&project)==0);
 project.tempo=137;assert(scripture_factory_make(1,0,&m));assert(scripture_phrase_store(&dsp.phrases,0,m.text,&m.script));
 etch_store_project_select(1);etch_store_project_name("SECOND BANK");assert(etch_store_save_project(&io,&lib,&seq,&project)==0);names("HELLO 2026","SECOND BANK");
 memcpy(backup,flash,sizeof flash);scr_name_init(draft,"RENAMED A");
 assert(etch_store_catalog_edit(&io,2,0,0,draft,ETCH_STORE_ERASE_CONFIRM)==0);assert(etch_store_project_selected()==1);names("RENAMED A","SECOND BANK");same_payloads();
 /* Ordinary commit of active project after inactive rename retains its name. */
 assert(etch_store_save_project(&io,&lib,&seq,&project)==0);names("RENAMED A","SECOND BANK");
 assert(etch_store_load_project_slot(&io,0,&decoded,&seq_loaded,&loaded)==0&&loaded.tempo==120);assert(etch_store_load_project_slot(&io,1,&decoded,&seq_loaded,&loaded)==0&&loaded.tempo==137);
 memcpy(backup,flash,sizeof flash);scr_name_init(draft,"RENAMED B");
 for(int i=0;i<8;i++){memcpy(flash,backup,sizeof flash);remaining=i;assert(etch_store_catalog_edit(&io,2,1,1,draft,ETCH_STORE_ERASE_CONFIRM)!=0);remaining=-1;names("RENAMED A","SECOND BANK");same_payloads();}
 assert(etch_store_catalog_edit(&io,2,1,1,draft,ETCH_STORE_ERASE_CONFIRM)==0);names("RENAMED A","RENAMED B");same_payloads();assert(etch_store_project_selected()==1);
 /* No explicit etch_store_project_name call: active rename must survive a normal commit. */
 assert(etch_store_save_project(&io,&lib,&seq,&project)==0);names("RENAMED A","RENAMED B");
 assert(etch_store_load_project_slot(&io,1,&decoded,&seq_loaded,&loaded)==0&&loaded.tempo==137);assert(etch_store_load_project_slot(&io,0,&decoded,&seq_loaded,&loaded)==0&&loaded.tempo==120);assert(flash[0x97001]==0x55&&flash[0xe0000]==0xaa);
 w=scripture_word_load(&loaded.global_fx);assert(w.syll_in==67&&w.syll_out==13&&w.sib_level==41&&w.sib_soft==58&&w.sib_in==21&&w.sib_out==32);assert(loaded.preset_valid&1);w=scripture_word_load(&loaded.preset_fx[0]);assert(w.syll_in==4&&w.syll_out==99&&w.sib_level==78&&w.sib_soft==12&&w.sib_in==3&&w.sib_out==97);puts("PASS independent syllable and sibilance settings survive actual global/preset flash codec and rename");
 puts("PASS real A/B catalog: typed name, active/inactive rename, exact project payload preservation, 8 interrupted renames, subsequent save retains name, independent tempo, protected flash");
}
int main(void){keyboard();storage();return 0;}
