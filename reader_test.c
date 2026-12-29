#define main ignore_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/home_partner.h"
#include "main/panorama.h"
static void pic(void){render(4,NULL);fwrite(display,1,sizeof display,shots);}
static void left(void){dexPress(true,1);}
static void right(void){dexPress(false,1);}
static void back(void){dexPress(false,2);}
int main(){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();onboardingDone=1;showHomePartner=showCompanion;cardDraw=trainerCard;
 shots=fopen("private/reader.raw","wb");assert(shots);openIndex();pic();
 assert(arrive(nativeArea[25],25));colony.selected=1;pic();colony.walking=lifeID(partner());colony.member[1].steps=2456;pic();colony.walking=0;
 page=CARD;cardPage=0;pic();game=9;act(6001);pic();right();pic();left();pic();right();pic();right();pic();right();pic();back();pic();back();pic();
 int gamesSeen=0,pagesSeen=0;
 memset(&readerMarks,0,sizeof readerMarks);
 for(int g=1;g<=53;g++){
  if(!editions[g-1].n)continue;
  gamesSeen++;game=g;act(6001);assert(page==13&&gameCursor==g);right();assert(page==READER);
  const Edition *e=&editions[g-1];
  left();left();right();assert(reader.ch==1&&!reader.full);int q=bookmark(false);
  back();back();right();left();right();assert(reader.full&&reader.mode==CONTENTS);
  for(int i=0;i<e->n;i++){
   assert(!strcmp(menuName(reader.pos),e->chapters[i].name));right();
   for(int j=0;j<e->chapters[i].count;j++){
    assert(reader.ch==i&&reader.leaf==j);render(0,NULL);pagesSeen++;
    if(j+1<e->chapters[i].count)right();
   }
   back();left();
  }
  assert(bookmark(false)==q&&bookmark(true));
  act(6001);right();right();assert(reader.ch==1&&!reader.full);
  back();back();right();left();right();right();assert(reader.full&&reader.ch==e->n-1);
  right();assert(reader.mode==CONTENTS);left();right();left();assert(reader.mode==CONTENTS);
 }
 assert(gamesSeen==38);
 Bookmarks saved=readerMarks;
 assert(journalAppend());memset(&readerMarks,0,sizeof readerMarks);assert(journalRead()&&!memcmp(&readerMarks,&saved,sizeof saved));
 int old=profileSlot;readHere(2,0);assert(journalAppend()&&profileSlot!=old);readHere(3,0);lifeFault=6;assert(!journalAppend());lifeFault=0;assert(journalRead()&&bookmark(true)==48);
 printf("PASS %d games, %d pages, two independent saves per title, power failure and rollback\n",gamesSeen,pagesSeen);
 fclose(shots);
}
