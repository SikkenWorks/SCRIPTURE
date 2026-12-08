/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef SCRIPTURE_TEXT_H
#define SCRIPTURE_TEXT_H
#include "scripture_phonemes.h"
#include "scripture_lexicon.h"
/* Offline, bounded English grapheme-to-phoneme compiler. No allocation.
 * Unknown words use a visibly flagged approximation, never silent truncation. */
static inline char scripture_upper(char c){return c>='a'&&c<='z'?(char)(c-'a'+'A'):c;}
static inline uint8_t scripture_letter(char c){return c>='A'&&c<='Z';}
static inline uint8_t scripture_wordchar(char c){return scripture_letter(c)||c=='\'';}
static inline int scripture_compare(const char *a,const char *b){while(*a&&*a==*b){a++;b++;}return (unsigned char)*a-(unsigned char)*b;}
static inline const ScriptureLexEntry *scripture_lookup(const char *word){
 unsigned lo=0,hi=sizeof(scripture_lex)/sizeof(scripture_lex[0]);
 while(lo<hi){unsigned mid=lo+(hi-lo)/2;int c=scripture_compare(word,scripture_lex[mid].word);if(!c)return &scripture_lex[mid];if(c<0)hi=mid;else lo=mid+1;}return 0;
}
typedef struct {const char *grapheme;uint8_t a,b;} ScriptureRule;
static const ScriptureRule scripture_rules[]={
 {"TION",31,0},{"SION",38,0},{"TCH",16,255},{"DGE",22,255},{"IGH",9,255},{"SCH",30,23},{"SH",31,255},{"CH",16,255},{"TH",33,255},{"PH",19,255},{"NG",27,255},{"CK",23,255},{"QU",23,35},{"WH",35,255},{"EE",2,255},{"EA",2,255},{"OO",4,255},{"AI",11,255},{"AY",11,255},{"OA",3,255},{"OW",3,255},{"OI",13,255},{"OY",13,255},{"OU",8,255},{"ER",10,255},{"IR",10,255},{"UR",10,255},{"AR",6,29},{"OR",7,29},{"AU",7,255},{"AW",7,255}
};
static inline uint8_t scripture_emit(ScriptureScript *s,unsigned *pos,uint8_t packed){
 uint8_t id=packed&63u;if(*pos>=SCRIPTURE_STEPS-1u||id>=SCRIPTURE_PHONEME_COUNT)return 0;
 s->phone[*pos]=id;s->stress[*pos]=(packed&64u)?2u:(packed&128u)?1u:0u;s->duration[*pos]=scripture_default_duration(id,s->stress[*pos]);(*pos)++;return 1;
}
static inline uint8_t scripture_fallback(ScriptureScript *s,unsigned *pos,const char *w){
 static const uint8_t single[]={5,15,23,17,1,19,20,21,12,22,23,24,25,26,6,28,23,29,30,32,14,34,35,23,36,37};
 unsigned length=0;while(w[length])length++;
 unsigned begin=*pos;
 for(unsigned i=0;w[i];){char c=w[i],next=w[i+1];
  if(!i&&((c=='K'&&next=='N')||(c=='W'&&next=='R')||(c=='G'&&next=='N'))){i++;continue;}
  if(c=='B'&&i&&w[i-1]=='M'&&!next){i++;continue;}
  /* Syllabic consonant+LE ending. */
  if(c=='L'&&next=='E'&&i>=2u&&i+2u==length&&w[i-1]!='A'&&w[i-1]!='E'&&w[i-1]!='I'&&w[i-1]!='O'&&w[i-1]!='U'&&w[i-1]!='Y'){
   if(!scripture_emit(s,pos,0)||!scripture_emit(s,pos,24))return 0;i+=2;continue;}
  /* Simple CVCe long-vowel rule; don't override r-colored vowels or common
   * irregular endings. Restricted to a single consonant before final E. */
  if(i+3u==length&&w[i+2]=='E'&&scripture_letter(next)&&next!='A'&&next!='E'&&next!='I'&&next!='O'&&next!='U'&&next!='R'&&next!='W'&&next!='X'&&next!='V'&&next!='Y'){
   uint8_t longv=c=='A'?11:c=='I'?9:c=='O'?3:c=='U'?4:c=='E'?2:255;
   if(longv!=255){if(!scripture_emit(s,pos,longv))return 0;i++;continue;}}
if(c=='\''){i++;continue;}
  if(i&&c==w[i-1]&&c!='A'&&c!='E'&&c!='I'&&c!='O'&&c!='U'){i++;continue;}
  if(c=='E'&&!next&&i>1){i++;continue;}
  uint8_t matched=0;for(unsigned r=0;r<sizeof(scripture_rules)/sizeof(scripture_rules[0]);r++){
   const ScriptureRule *rule=&scripture_rules[r];unsigned j=0;while(rule->grapheme[j]&&w[i+j]&&rule->grapheme[j]==w[i+j])j++;
   if(rule->grapheme[j])continue;
   if(!scripture_emit(s,pos,rule->a)||(rule->b!=255&&!scripture_emit(s,pos,rule->b)))return 0;
   if(j==4u&&rule->grapheme[1]=='I'&&rule->grapheme[2]=='O'&&!scripture_emit(s,pos,26))return 0;i+=j;matched=1;break;
  }if(matched)continue;
  if(!scripture_letter(c)){i++;continue;}
  uint8_t id=single[c-'A'];if(c=='C'&&(next=='E'||next=='I'||next=='Y'))id=30;if(c=='G'&&(next=='E'||next=='I'||next=='Y'))id=22;
  if(c=='Y'&&i&&!next)id=2;
  /* Word-final S is voiced after voiced segments. */
  if(c=='S'&&!next&&*pos>begin){uint8_t prev=s->phone[*pos-1];if(prev<15u||prev==15u||prev==17u||prev==20u||prev==24u||prev==25u||prev==26u||prev==27u||prev==29u||prev==34u)id=37;}

  if(!scripture_emit(s,pos,id)||(c=='X'&&!scripture_emit(s,pos,30)))return 0;i++;
 }
 /* Approximate words receive first-nucleus stress rather than flat timing. */
 for(unsigned j=begin;j<*pos;j++)if(s->phone[j]<15u){s->stress[j]=2;s->duration[j]+=5u;break;}
 return 1;
}
/* Status 0 = dictionary only, 1 = approximation, 2 = overflow/invalid,
 * 3 = empty. Commit output only on success. Syllables are heuristic:
 * one vowel nucleus each, with the final intervocalic consonant as onset. */
static inline uint8_t scripture_compile(const char *text,ScriptureScript *out){
 ScriptureScript temp={0};for(unsigned j=0;j<SCRIPTURE_STEPS;j++){temp.phone[j]=SCRIPTURE_END;temp.duration[j]=12;}
 unsigned pos=0,i=0;uint8_t status=0;
 while(i<=SCRIPTURE_TEXT_MAX&&text[i]){
  char c=scripture_upper(text[i]);if(!scripture_wordchar(c)){if(c!=' '&&c!='.'&&c!=','&&c!='!'&&c!='?')return 2;
   if(c!=' '&&pos&&temp.phone[pos-1]!=SCRIPTURE_SIL){if(!scripture_emit(&temp,&pos,SCRIPTURE_SIL))return 2;temp.duration[pos-1]=c==','?9:16;temp.stress[pos-1]=c=='?'?2u:c=='!'?1u:0u;temp.boundary[pos-1]=temp.boundary[pos-2];temp.boundary[pos-2]=0;}
   i++;continue;}
  char word[SCRIPTURE_TEXT_MAX+1];unsigned len=0;while(i<=SCRIPTURE_TEXT_MAX&&scripture_wordchar(scripture_upper(text[i]))){if(len>=SCRIPTURE_TEXT_MAX)return 2;word[len++]=scripture_upper(text[i++]);}word[len]=0;
  unsigned begin=pos;const ScriptureLexEntry *entry=scripture_lookup(word);
  if(entry){for(unsigned j=0;j<entry->count;j++)if(!scripture_emit(&temp,&pos,scripture_lex_phones[entry->offset+j]))return 2;}
  else{status=1;if(!scripture_fallback(&temp,&pos,word))return 2;}
  if(pos==begin)continue;
  unsigned prev=SCRIPTURE_STEPS;for(unsigned j=begin;j<pos;j++)if(temp.phone[j]<15u){if(prev!=SCRIPTURE_STEPS){unsigned split=j>prev+1?j-2:j-1;temp.boundary[split]|=SCRIPTURE_SYLL_END;}prev=j;}
  temp.boundary[pos-1]|=SCRIPTURE_WORD_END|SCRIPTURE_SYLL_END;
 }
 if(i>SCRIPTURE_TEXT_MAX)return 2;if(!pos)return 3;
 temp.mode=out->mode==SCRIPTURE_MANUAL?SCRIPTURE_PHRASE:out->mode;temp.loop=out->loop;temp.rate=out->rate;temp.sustain=out->sustain;temp.revision=(uint8_t)(out->revision+1u);*out=temp;return status;
}
/* Unchanged text retains edited phonemes. New text compiles transactionally. */
static inline uint8_t scripture_commit_text(const char *original,const char *draft,ScriptureScript *out,uint8_t sustain,uint8_t rate,uint8_t prior){
 ScriptureScript temp=*out;scripture_set_sustain(&temp,sustain);temp.rate=scripture_rate(rate);
 if(!draft[0])return 3;
 if(temp.mode==SCRIPTURE_MANUAL){temp.mode=SCRIPTURE_PHRASE;temp.revision++;}
 uint8_t result=scripture_compare(original,draft)?scripture_compile(draft,&temp):prior;
 if(result<=1)*out=temp;return result;
}
static inline unsigned scripture_text_length(const char *text){unsigned n=0;while(n<SCRIPTURE_TEXT_MAX&&text[n])n++;return n;}
static inline void scripture_text_key(char *text,uint8_t *cursor,uint8_t key){
 unsigned len=scripture_text_length(text),p=*cursor;if(p>len)p=len;if(key>=33)return;
 if(key==28){if(p){for(unsigned i=p-1;i<len;i++)text[i]=text[i+1];p--;}}
 else if(len<SCRIPTURE_TEXT_MAX){for(unsigned i=len+1;i>p;i--)text[i]=text[i-1];text[p++]=scripture_keyboard[key];}
 *cursor=(uint8_t)p;
}
#endif
