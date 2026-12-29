#define PIN_TEST
#include "context_test.c"
#undef main
#include "main/favorites.h"
static void tap(int k){dexPress(k==1,k==3?2:1);render(0,NULL);}
static void shotPin(void){render(0,NULL);assert(fwrite(display,1,sizeof display,shots)==sizeof display);}
static void addCtx(void){tap(3);assert(page==APP_MENU);tap(1);tap(1);tap(1);shotPin();tap(2);}
static void fixture(const char *name){
 FILE *out=fopen(name,"wb");assert(out);
 fwrite(lifeFlash,1,sizeof lifeFlash,out);fwrite(flashmem,1,sizeof flashmem,out);fclose(out);
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;initTest();setupContext();setupPins();shots=fopen("private/pins.raw","wb");assert(shots);
 enter(25);tap(3);tap(1);shotPin();tap(2);assert(page==0&&pinCount(0)==1);
 game=9;readerMenu(true);readHere(2,0);addCtx();assert(page==READER&&pinCount(1)==1);
 game=ranges[0].game;enter(ranges[0].species);act(6000);addCtx();assert(page==11&&pinCount(3)==1);
 assert(arrive(nativeArea[25],25));toggleMember(1);assert(isMemberPinned(1));
 extras.team[4000]=55;extras.social[4010]=12;extras.trail.badge[1].routes=3;
 assert(journalAppend());fixture("private/trainer-fixture.bin");
 memset(&extras,0,sizeof extras);assert(journalRead()&&extras.team[4000]==55&&extras.social[4010]==12&&extras.trail.badge[1].routes==3);
 int savedPlaying=playing;
 for(int k=0;k<4;k++){
  openIndex();homeCursor=HOME_PINS;tap(2);assert(page==PIN_VIEW);for(int l=0;l<k;l++)tap(1);
  if(!k)shotPin();
  assert(pinCount(k)==1);tap(2);shotPin();tap(2);tap(2);
  if(!k)assert(!page&&number==25);
  if(k==1)assert(page==READER&&reader.full&&reader.ch==2&&reader.leaf==0);
  if(k==2){assert(pinShelf.depth==3);tap(2);assert(pinShelf.depth==1);}
  if(k==3)assert(page==11&&areaRow()==0);
  assert(playing==savedPlaying);
 }
 for(int i=1;i<=50;i++){enter(i);pinAction(0,true);}
 assert(pinCount(0)==32);toggleMember(1);assert(!isMemberPinned(1));
 lifeFault=7;assert(!journalAppend());lifeFault=0;assert(journalRead()&&isMemberPinned(1));
 extras.team[4000]=99;assert(journalAppend());
 lifeFlash[profileSlot*CSTRIDE+EXTRA_START+7]^=1;
 assert(journalRead()&&extras.team[4000]==55);
 assert(journalAppend());colony.walking=123;colony.trip=1;colony.reserved=0;assert(journalAppend());fixture("private/away-fixture.bin");
 fclose(shots);puts("PASS four favorite types, removal, cap, profile integrity, torn save and active trip");
}
