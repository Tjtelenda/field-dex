#pragma once
typedef struct {const char *name;uint16_t first;uint8_t count;} Chapter;
typedef struct {const Chapter *chapters;int n;} Edition;
#include "books.inc"
enum {READER=23,ASK_LAST,CONTENTS,READ_PAGE};
static struct {int mode,pos,ch,leaf;bool full;} reader;
typedef struct {uint16_t pos[53][2];} Bookmarks;
static Bookmarks readerMarks;
_Static_assert(sizeof editions/sizeof *editions==53,"guide map");
#include "next_guide.h"
static int nextEdition(int g,int direction){
 do g=(g-1+direction+53)%53+1;while(!editions[g-1].n);
 return g;
}
static void guidePicker(void){
 gameOrigin=17;gameCursor=game>=1&&game<=53&&editions[game-1].n?game:9;page=13;
}
static int bookmark(bool full){
 int m=readerMarks.pos[game-1][full],k=(m>>4)-1;
 return k>=0&&k<editions[game-1].n&&(m&15)<editions[game-1].chapters[k].count?m:0;
}
static void readHere(int chapter,int leaf){
 reader.ch=chapter;reader.leaf=leaf;reader.mode=READ_PAGE;
 uint16_t value=(chapter+1)*16+leaf;
 if(bookmark(reader.full)!=value){readerMarks.pos[game-1][reader.full]=value;prefDirty=true;}
}
static void readerMenu(bool full){
 page=READER;reader.mode=full?CONTENTS:ASK_LAST;reader.full=full;reader.pos=0;
}
static int menuSize(void){
 return editions[game-1].n+hasJourney()+!!bookmark(reader.full)+(reader.full?1:2);
}
static void readerPress(int count){
 const Edition *e=&editions[game-1];int mark=bookmark(reader.full);
 if(count>=3){
  if(reader.mode==READ_PAGE){
   readerMenu(reader.full);reader.pos=reader.ch+hasJourney()+!!mark+!reader.full;
  }else if(reader.full)readerMenu(false);
  else guidePicker();
  return;
 }
 if(reader.mode==READ_PAGE){
  if(count==1){
   if(reader.leaf)readHere(reader.ch,reader.leaf-1);
   else if(reader.ch)readHere(reader.ch-1,e->chapters[reader.ch-1].count-1);
   else readerMenu(reader.full);
  }else if(reader.leaf+1<e->chapters[reader.ch].count)readHere(reader.ch,reader.leaf+1);
  else if(reader.ch+1<e->n)readHere(reader.ch+1,0);
  else readerMenu(reader.full);
  return;
 }
 if(count==1){reader.pos=(reader.pos+1)%menuSize();return;}
 if(hasJourney()&&!reader.pos){readerMenu(true);readHere(lastJourney.ch,0);return;}
 int k=reader.pos-!!mark-hasJourney();
 if(k<0){readHere((mark>>4)-1,mark&15);return;}
 if(!reader.full&&k==0){readerMenu(true);return;}
 k-=!reader.full;
 if(k==e->n){if(reader.full)readerMenu(false);else guidePicker();return;}
 readHere(k,0);
}
static const char *menuName(int i){
 if(hasJourney()&&!i)return "WHAT'S NEXT";
 int k=i-!!bookmark(reader.full)-hasJourney();
 if(k<0)return reader.full?"RESUME FULL":"RESUME QUICK";
 if(!reader.full&&k==0)return "WHOLE GUIDE";
 k-=!reader.full;
 if(k==editions[game-1].n)return reader.full?"QUICK GUIDE":"CHANGE GAME";
 if(!reader.full&&!k)return "JUST STARTED";
 return editions[game-1].chapters[k-!reader.full].name;
}
static void readerDraw(void){
 const Edition *e=&editions[game-1];char label[48];
 if(reader.mode!=READ_PAGE){
  header(reader.full?"CONTENTS":"WHAT DID YOU DO?");
  text(-1,20,games[game-1].name,1,SUN);
  int n=menuSize();
  for(int j=-2;j<=2;j++){
   if(!j)rect(2,59,124,13,TEAL);
   text(-1,62+j*14,menuName((reader.pos+j+n)%n),1,j?IVORY:BG);
  }
  int m=bookmark(reader.full);
  if(!reader.pos&&hasJourney())text(-1,102,e->chapters[lastJourney.ch].name,1,SUN);
  else if(reader.pos==hasJourney()&&m)text(-1,102,e->chapters[(m>>4)-1].name,1,SUN);
  else{snprintf(label,sizeof label,"%d/%d  2R MENU",reader.pos+1,n);text(-1,102,label,1,SUN);}
  keysBar("Next","Open");return;
 }
 const Chapter *ch=&e->chapters[reader.ch];
 snprintf(label,sizeof label,"%s %d/%d",reader.full?"GUIDE":"NEXT",reader.ch+1,e->n);
 header(label);text(-1,21,ch->name,1,SUN);
 const char *s=pagesText[ch->first+reader.leaf];
 for(int i=0;i<7&&*s;i++){
  int len=strcspn(s,"\n");memcpy(label,s,len);label[len]=0;
  text(4,34+i*9,label,1,IVORY);s+=len;if(*s)s++;
 }
 rect(4,98,120,2,DIM);rect(4,98,120*(reader.leaf+1)/ch->count,2,TEAL);
 snprintf(label,sizeof label,"%d/%d  2R MENU",reader.leaf+1,ch->count);text(-1,104,label,1,TEAL);
 keysBar("Prev",reader.ch+1==e->n&&reader.leaf+1==ch->count?"Index":"Next");
}
