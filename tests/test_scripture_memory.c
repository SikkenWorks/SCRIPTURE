/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "native_project_codec.h"
#include "scripture_text.h"
#include "scripture_factory.h"
#include "scripture_word_store.h"
#include "rupture_patch_state.h"
static uint8_t flash[0x100000],backup[0x100000],packet[ETCH_PROJECT_MAX_BYTES];
static struct etch_wave_library lib,decoded;
static struct etch_native_pattern seq,seq_loaded;
static struct etch_project_settings project,loaded;
static struct etch_preset_dsp_bank dsp,dsp_loaded;
static int remaining=-1,erases,writes;
static int rd(uint32_t a,void *d,uint32_t n){if(a>sizeof flash||n>sizeof flash-a)return -1;memcpy(d,flash+a,n);return 0;}
static int erase(uint32_t a){assert(a>=ETCH_STORE_OWNED_BASE&&a+4096<=ETCH_STORE_OWNED_END&&!(a&4095));erases++;memset(flash+a,255,4096);return 0;}
static int wr(uint32_t a,const void *p,uint32_t n){assert(a>=ETCH_STORE_OWNED_BASE&&a+n<=ETCH_STORE_OWNED_END&&n<=256&&(a&255)+n<=256);if(remaining==0)return -1;if(remaining>0)remaining--;writes++;const uint8_t *b=p;for(uint32_t i=0;i<n;i++){assert((flash[a+i]&b[i])==b[i]);flash[a+i]&=b[i];}return 0;}
static const struct etch_store_io io={rd,erase,wr};
static int fail_erase=-1,verify_bad=0;
static int format_erase(uint32_t a){assert(a>=ETCH_STORE_BASE&&a+4096<=0xe0000&&!(a&4095));if(fail_erase==0)return -1;if(fail_erase>0)fail_erase--;erases++;memset(flash+a,255,4096);if(verify_bad)flash[a+77]=0;return 0;}
static const struct etch_store_io fmt={rd,format_erase,wr};
static void record(uint8_t slot,const char *text,uint8_t profile){
 lib.patches[slot].valid=1;ru_patch_cxs_save(&lib.patches[slot],50,50,50,50);
 ScriptureMemory full={0};ScriptureMemory *m=&full;
 strcpy(m->text,text);m->personality=scripture_personality_default;m->personality.cxs_source=profile&1;m->profile=profile;m->enabled=1;m->blend=64;m->breath=33;m->tone=81;m->phone=2;
 assert(scripture_compile(m->text,&m->script)<=1);m->script.mode=slot==7?SCRIPTURE_SING:SCRIPTURE_WORD;m->script.rate=150;m->script.sustain=SCRIPTURE_SUSTAIN_HOLD;m->script.stress[0]=2;m->script.duration[0]=29;assert(scripture_memory_valid(m));
 ScripturePackedMemory *packed=scripture_memory_capture(&dsp,slot);assert(packed&&scripture_memory_pack(packed,m));
 ScriptureMemory decoded_full;scripture_memory_unpack(&decoded_full,packed);assert(!memcmp(m,&decoded_full,sizeof full));
}
static void check(uint8_t slot){assert(etch_store_load_project_slot(&io,slot,&decoded,&seq_loaded,&loaded)==0);assert(loaded.source_version==36);assert(dsp_loaded.scripture_valid==dsp.scripture_valid);assert(!memcmp(dsp.scripture,dsp_loaded.scripture,scripture_memory_count(dsp.scripture_valid)*sizeof(ScripturePackedMemory)));if(dsp.phrases.mask!=dsp_loaded.phrases.mask)fprintf(stderr,"slot %u expected mask %u got %u\n",slot,dsp.phrases.mask,dsp_loaded.phrases.mask);assert(dsp.phrases.mask==dsp_loaded.phrases.mask);for(unsigned i=0;i<8;i++)if(dsp.phrases.mask&(1u<<i))assert(!memcmp(&dsp.phrases.phrase[i],&dsp_loaded.phrases.phrase[i],sizeof(ScripturePackedMemory)));}
int main(void){
 project.seq_length=16;project.seq_gate=75;project.tempo=120;project.source_version=36;
 etch_fx_defaults(&project.global_fx);ru_fxm_defaults(&project.rupture_fx);rupture_eq2_defaults(&project.eq2,1);ru_v190_defaults(&project.v190);
 etch_project_bind_preset_dsp(&project,&dsp);etch_project_bind_preset_dsp(&loaded,&dsp_loaded);etch_perf_init(&dsp.performance);etch_key_groups_init(&dsp.groups);
 for(uint8_t i=0;i<ETCH_PATCH_SLOTS;i++){dsp.slot[i].spectral_part=2;dsp.slot[i].spectral_gain=50;dsp.slot[i].spectral_tilt=50;dsp.slot[i].blend_a=i;dsp.slot[i].blend_b=i;}
 lib.valid[0]=1;record(7,"WE ARE NOT ALONE",7);record(0,"HELLO WORLD",0);record(5,"SPEAK",4);record(2,"DISTORT",2);
 record(1,"I AM ALIVE",1);record(3,"SING WITH ME",3);record(4,"IN THE DARK",5);record(6,"DO NOT LOOK BACK",6);
 assert(scripture_memory_count(dsp.scripture_valid)==8);uint32_t n=0;
 assert(etch_project_encode(&lib,&seq,&project,packet,sizeof packet,&n)==0);
 assert(!memcmp(packet,"SCR1",4));
 /* Actual four-slot fixture encoded by unmodified V0.9 codec. */
 {FILE *f=fopen("tests/scripture-v09-fixture.scr","rb");assert(f);static uint8_t oldpacket[ETCH_PROJECT_MAX_BYTES],again[ETCH_PROJECT_MAX_BYTES];uint32_t count=(uint32_t)fread(oldpacket,1,sizeof oldpacket,f);fclose(f);assert(count>0);assert(etch_project_decode(oldpacket,count,&decoded,&seq_loaded,&loaded)==0);assert(scripture_memory_count(dsp_loaded.scripture_valid)==4);uint32_t len=0;assert(etch_project_encode(&decoded,&seq_loaded,&loaded,again,sizeof again,&len)==0);assert(len==count&&!memcmp(again,oldpacket,count));puts("PASS V0.9 fixture decoded and re-encoded byte-identically");}
assert(etch_project_decode(packet,n,&decoded,&seq_loaded,&loaded)==0);
 assert(dsp_loaded.scripture_valid==dsp.scripture_valid&&!memcmp(dsp.scripture,dsp_loaded.scripture,sizeof dsp.scripture));
 assert(etch_project_decode(packet,n-1,&decoded,&seq_loaded,&loaded)!=0);packet[n-1]=255;assert(etch_project_decode(packet,n,&decoded,&seq_loaded,&loaded)!=0);
 assert(!scripture_memory_capture(&dsp,9));assert(etch_project_measure(&lib,&seq,&project,&n)==-2);dsp.scripture_full=0;
 /* V0.35 project codec: tagged former FX fields store word ADSR per preset. */
 {struct etch_fx_settings prev=project.global_fx,prev0=project.preset_fx[0];uint32_t prev_valid=project.preset_valid;
  /* V0.43+ adds explicit syllable and sibilance fields. The old nine-field
   * fixture omitted them and compared against canonical configured defaults.
   * Specify every field; exercise legacy defaults separately. */
  ScriptureWordSettings a={1,250,249,73,230,80,95,89,99,13,72,1,79,27,6,19},b={1,3,7,92,12,44,55,100,25,48,21,1,24,51,12,4};
  etch_fx_defaults(&project.global_fx);etch_fx_defaults(&project.preset_fx[0]);project.preset_valid|=1u;
  scripture_word_store(&project.global_fx,a);scripture_word_store(&project.preset_fx[0],b);
  assert(etch_project_encode(&lib,&seq,&project,packet,sizeof packet,&n)==0);
  assert(etch_project_decode(packet,n,&decoded,&seq_loaded,&loaded)==0);
  ScriptureWordSettings aa=scripture_word_load(&loaded.global_fx),bb=scripture_word_load(&loaded.preset_fx[0]);
  assert(!memcmp(&a,&aa,sizeof a)&&!memcmp(&b,&bb,sizeof b));
  project.global_fx=prev;project.preset_fx[0]=prev0;project.preset_valid=prev_valid;
  puts("PASS WORD ADSR and crossfades through actual global and preset project codec");
 }
 /* New phrase extension: all eight slots, hand corrections, playback independence. */
 for(unsigned j=0;j<8;j++){ScriptureMemory m;assert(scripture_factory_make(j,0,&m));m.script.duration[0]=29+j;assert(scripture_phrase_store(&dsp.phrases,j,m.text,&m.script));}
 assert(dsp.phrases.mask==255);assert(etch_project_encode(&lib,&seq,&project,packet,sizeof packet,&n)==0);
 assert(etch_project_decode(packet,n,&decoded,&seq_loaded,&loaded)==0);assert(dsp_loaded.phrases.mask==255);assert(!memcmp(&dsp.phrases,&dsp_loaded.phrases,sizeof dsp.phrases));
 assert(etch_project_decode(packet,n-1,&decoded,&seq_loaded,&loaded)!=0);assert(!dsp_loaded.phrases.mask);
 ScriptureScript live={0};live.mode=SCRIPTURE_SING;live.rate=75;live.sustain=SCRIPTURE_SUSTAIN_HOLD;live.revision=255;char text[64];
 assert(scripture_phrase_recall(&dsp.phrases,5,text,&live));assert(!strcmp(text,"IN THE DARK")&&live.duration[0]==34&&live.mode==SCRIPTURE_SING&&live.rate==75&&live.sustain==SCRIPTURE_SUSTAIN_HOLD&&live.revision==0);
 for(unsigned mask=1;mask<256;mask++)for(unsigned i=0;i<9;i++)for(int d=-17;d<=17;d++)if(d){uint8_t cur=i==8?255:i;int dir=d>0?1:7;for(int z=0;z<(d>0?d:-d);z++){if(cur>=8)cur=d>0?7:0;do{cur=(cur+dir)&7;}while(!(mask&(1u<<cur)));}assert(scripture_phrase_next(mask,i==8?255:i,d)==cur);}
 assert(scripture_phrase_next(0,255,1)==255);puts("PASS eight phrase slots, compact extension, truncated rejection, 78030 sparse navigation cases, exact edited timing and SING settings preservation");
 memset(flash,255,sizeof flash);flash[0x97001]=0x55;flash[0xe0000]=0xaa;
 etch_store_project_select(0);etch_store_project_name("VOICE BANK");assert(etch_store_save_project(&io,&lib,&seq,&project)==0);check(0);
 assert(flash[0x97001]==0x55&&flash[0xe0000]==0xaa);
 etch_store_project_select(1);etch_store_project_name("SECOND BANK");assert(etch_store_save_project(&io,&lib,&seq,&project)==0);check(0);check(1);
 uint8_t cx=0,vo=0;assert(etch_store_preset_assign_pair_save(&io,1,96)==0);assert(etch_store_preset_assign_pair_load(&io,&cx,&vo)==0&&cx==1&&vo==96);puts("PASS new global PRESETS assignment 96 persisted");
 memcpy(backup,flash,sizeof flash);int trials[]={0,1,3,10,20};for(unsigned i=0;i<sizeof trials/sizeof *trials;i++){
  memcpy(flash,backup,sizeof flash);remaining=trials[i];etch_store_project_select(1);assert(etch_store_save_project(&io,&lib,&seq,&project)!=0);remaining=-1;check(0);check(1);
 }
 /* Deletion is RAM-only until an explicit project save. Check all masks,
  * slots and two distinct confirmation edges, then a flash roundtrip. */
 {ScripturePhraseBank original=dsp.phrases,trial;unsigned cases=0;
  for(unsigned mask=0;mask<256;mask++)for(unsigned slot=0;slot<9;slot++){
   trial=original;trial.mask=(uint8_t)mask;
   uint8_t notice=scripture_phrase_delete_press(&trial,(uint8_t)slot,0);
   assert(trial.mask==mask&&!memcmp(trial.phrase,original.phrase,sizeof trial.phrase));
   if(slot<8&&(mask&(1u<<slot))){
    assert(notice==4);assert(scripture_phrase_delete_press(&trial,(uint8_t)slot,notice)==5);
    assert(trial.mask==(mask&~(1u<<slot)));ScripturePackedMemory zero={0};assert(!memcmp(&trial.phrase[slot],&zero,sizeof zero));
    for(unsigned j=0;j<8;j++)if(j!=slot)assert(!memcmp(&trial.phrase[j],&original.phrase[j],sizeof zero));
    assert(!scripture_phrase_delete(&trial,(uint8_t)slot));
   }else{assert(notice==2);assert(scripture_phrase_delete_press(&trial,(uint8_t)slot,4)==2);assert(trial.mask==mask);}
   cases++;
  }
  assert(scripture_phrase_delete_press(&dsp.phrases,5,0)==4);
  assert(scripture_phrase_delete_press(&dsp.phrases,5,4)==5);
  ScriptureScript saved=live;char saved_text[64];memcpy(saved_text,text,64);
  assert(!scripture_phrase_recall(&dsp.phrases,5,text,&live));assert(!memcmp(&saved,&live,sizeof saved)&&!memcmp(saved_text,text,64));
  /* Slot 0 and slot 1 still have the original bank until project SAVE. */
  assert(etch_store_load_project_slot(&io,1,&decoded,&seq_loaded,&loaded)==0);assert(dsp_loaded.phrases.mask==255);
  etch_store_project_select(1);assert(etch_store_save_project(&io,&lib,&seq,&project)==0);check(1);
  assert(dsp_loaded.phrases.mask==223);assert(etch_store_load_project_slot(&io,0,&decoded,&seq_loaded,&loaded)==0);assert(dsp_loaded.phrases.mask==255);
  for(unsigned j=0;j<8;j++)if(j!=5)assert(scripture_phrase_delete(&dsp.phrases,(uint8_t)j));
  assert(!dsp.phrases.mask);etch_store_project_select(1);assert(etch_store_save_project(&io,&lib,&seq,&project)==0);check(1);
  printf("PASS %u phrase deletion cases, confirmation, empty recall, isolated project persistence and empty bank\n",cases);
 }
 memset(flash,255,sizeof flash);memcpy(flash+ETCH_STORE_OWNED_BASE,"EWW8",4);erases=writes=0;assert(etch_store_save_project(&io,&lib,&seq,&project)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 memset(flash,255,sizeof flash);memcpy(flash+0xa0000,"FSMP",4);assert(etch_store_save_project(&io,&lib,&seq,&project)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 memset(flash,255,sizeof flash);flash[ETCH_STORE_OWNED_BASE+512]=0;assert(etch_store_save_project(&io,&lib,&seq,&project)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 assert(etch_store_initialize_project(&io,&lib,&seq,&project,0)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 assert(etch_store_initialize_project(&io,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);assert(erases&&writes);check(0);
 /* Genuine V2.1.5 host-generated journal from the baseline's own codec. */
 memset(flash,255,sizeof flash);{FILE *f=fopen("tests/rupture-v215-owned-banks.bin","rb");assert(f);assert(fread(flash+ETCH_STORE_OWNED_BASE,2*ETCH_STORE_OWNED_BANK_BYTES,1,f)==1);assert(fgetc(f)==EOF);fclose(f);}
 flash[0x100]=0x42;flash[0x93000]=0x43;flash[0xe0000]=0x44;memcpy(backup,flash,sizeof flash);erases=writes=0;
 assert(etch_store_load_project(&io,&decoded,&seq_loaded,&loaded)==ETCH_STORE_FOREIGN);
 assert(etch_store_save_project(&io,&lib,&seq,&project)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);check(0);
 assert(!memcmp(flash,backup,ETCH_STORE_OWNED_BASE)&&!memcmp(flash+ETCH_STORE_OWNED_END,backup+ETCH_STORE_OWNED_END,sizeof flash-ETCH_STORE_OWNED_END));puts("PASS exact RUPTURE V2.1.5 codec-generated dual bank migration");
 /* Confirmed foreign migration: RUPTURE's real EWW8 ownership magic,
  * both old banks, interrupted erase/program, read-back failure, blank,
  * repeat format, and protected non-user bytes. */
 memset(flash,255,sizeof flash);memset(flash+ETCH_STORE_OWNED_BASE,0x33,2*ETCH_STORE_OWNED_BANK_BYTES);
 memcpy(flash+ETCH_STORE_OWNED_BASE,"EWW8",4);memcpy(flash+ETCH_STORE_OWNED_BASE+ETCH_STORE_OWNED_BANK_BYTES,"EWW8",4);
 flash[0x100]=0x12;flash[0x93000]=0x34;flash[0x97000]=0x56;flash[0xa0000]=0x78;flash[0xdc000]=0x9a;flash[0xe0000]=0xbc;flash[0xfffff]=0xde;
 memcpy(backup,flash,sizeof flash);erases=writes=0;
 assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,0)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 assert(etch_store_save_project(&io,&lib,&seq,&project)==ETCH_STORE_FOREIGN);assert(!erases&&!writes);
 for(int interruption=0;interruption<40;interruption+=7){memcpy(flash,backup,sizeof flash);fail_erase=interruption;assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_IO);fail_erase=-1;assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);check(0);assert(!memcmp(flash,backup,ETCH_STORE_OWNED_BASE));assert(!memcmp(flash+ETCH_STORE_OWNED_END,backup+ETCH_STORE_OWNED_END,sizeof flash-ETCH_STORE_OWNED_END));}
 memcpy(flash,backup,sizeof flash);verify_bad=1;assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_VERIFY);verify_bad=0;
 for(int interruption=0;interruption<15;interruption+=3){memcpy(flash,backup,sizeof flash);remaining=interruption;assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_IO);remaining=-1;assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);check(0);}
 memcpy(backup,flash,sizeof flash);erases=writes=0;assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);assert(!erases&&!writes&&!memcmp(flash,backup,sizeof flash));
 /* One valid own bank, foreign peer: preserve the valid record. */
 memcpy(flash+ETCH_STORE_OWNED_BASE+ETCH_STORE_OWNED_BANK_BYTES,"EWW8",4);assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);check(0);assert(!memcmp(flash+ETCH_STORE_OWNED_BASE,backup+ETCH_STORE_OWNED_BASE,ETCH_STORE_OWNED_BANK_BYTES));
 /* Explicit user-area format for Felucca FSMP: preserve protected regions. */
 memset(flash+ETCH_STORE_BASE,0x33,0xe0000-ETCH_STORE_BASE);memcpy(flash+0xa0000,"FSMP",4);memcpy(backup,flash,sizeof flash);assert(etch_store_initialize_project(&fmt,&lib,&seq,&project,ETCH_STORE_ERASE_CONFIRM)==ETCH_STORE_OK);check(0);assert(!memcmp(flash,backup,ETCH_STORE_BASE));assert(!memcmp(flash+0xe0000,backup+0xe0000,sizeof flash-0xe0000));assert(flash[0xa0000]==255);
 puts("PASS confirmed EWW8 takeover, six interrupted erase retries, five interrupted program retries, readback failure, repeat preservation, foreign peer repair, FSMP and protected flash ranges");
 for(unsigned k=0;k<SCRIPTURE_FACTORY_COUNT;k++){ScriptureMemory m;assert(scripture_factory_make(k,73,&m));assert(m.profile==k&&m.enabled&&m.script.revision==74);}
 /* Exhaust every field position, including inactive tail slots. */
 ScriptureMemory full;assert(scripture_factory_make(0,0,&full));
 for(unsigned j=0;j<256;j++){
  for(unsigned i=0;i<SCRIPTURE_STEPS;i++){full.script.phone[i]=(i+j)%41;full.script.duration[i]=3+(i+j)%98;full.script.boundary[i]=(i+j)%4;full.script.stress[i]=(i+j)%3;}
  ScripturePackedMemory pk;ScriptureMemory out;assert(scripture_memory_pack(&pk,&full));scripture_memory_unpack(&out,&pk);assert(!memcmp(&out,&full,sizeof full));
 }
 /* Exhaust all 48216 legal single-step encodings in groups of 96. */
 for(unsigned base=0;base<48216u;base+=SCRIPTURE_STEPS){
  for(unsigned i=0;i<SCRIPTURE_STEPS;i++){unsigned code=(base+i)%48216u;full.script.phone[i]=code%41u;full.script.boundary[i]=(code/41u)%4u;full.script.duration[i]=3u+(code/164u)%98u;full.script.stress[i]=code/(164u*98u);}
  ScripturePackedMemory pk;ScriptureMemory out;assert(scripture_memory_pack(&pk,&full));scripture_memory_unpack(&out,&pk);assert(!memcmp(&out,&full,sizeof full));
 }
 puts("PASS all 48216 legal step combinations");
 assert(!scripture_memory_capture(&dsp,32));
 puts("PASS 256 full-field lossless roundtrips and eight factory templates");
 puts("PASS SCR1 eight independent preset roundtrip, capacity rejection, flash A/B, five interrupted writes, foreign ownership and protected ranges");
}
