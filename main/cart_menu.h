#pragma once
// A short chord backs out. Keep all emulator controls independent of Game Boy key repeat.
static uint32_t cartActive;
static int cartEvent(void){
 int prev=0;uint32_t start=now();
 for(;;){
  int in=left_key()+button()*2;
  uint32_t ms=now();
  if(in){cartActive=ms;if(!prev)start=ms;if(in==3||!prev)prev=in;}
  else if(prev){
   if(ms-start>=18)return prev;
   prev=0;
  }
  if(ms-cartActive>=(dockUpdate(ms,usb_serial_jtag_is_connected())?300000:idleLimit(false,batteryPercent())))return -1;
  WAIT(8);
 }
}
static void cartRelease(void){
 while(left_key()||button())WAIT(10);
 cartActive=now();
}
// Pause emulation during a chord. Lifting either key locks in the duration.
static uint32_t cartHold(void){
 uint32_t start=now(),elapsed=0,last=0;
 while(left_key()&&button()){
  elapsed=now()-start;
  if(elapsed>=100&&(!last||elapsed-last>=24||(last<850&&elapsed>=850))){
   last=elapsed;
   int fill=elapsed>=850?112:elapsed*112/850;
   rect(0,101,128,27,BG);
   text(-1,104,elapsed>=850?"RELEASE FOR DEX MENU":"HOLD FOR DEX MENU",1,elapsed>=850?SUN:IVORY);
   rect(8,117,112,6,DIM);
   rect(8,117,fill,5,elapsed>=850?SUN:TEAL);
   for(int x=15;x<120;x+=8)rect(x,117,1,6,BG);
   flush();
  }
  WAIT(6);
 }
 cartRelease();
 return elapsed;
}
static int cartPicker(bool resume){
 int choice=0;
 for(;;){
  header("VICTORY ROAD");
  rect(42,22,44,36,IVORY);rect(45,25,38,23,DIM);
  rect(48,28,32,17,0x2412);rect(53,34,22,5,TEAL);
  for(int i=0;i<6;i++)rect(51+5*i,52,3,6,SUN);
  text(-1,65,CART_NAME,1,IVORY);
  rect(6,80,116,15,SUN);
  text(-1,84,choice==2?"PARTNER STATION":choice?"FROM GAME SAVE":resume?"RESUME":"PLAY",1,BG);
  text(-1,101,"TAP BOTH / BACK",1,TEAL);keysBar("Next","Pick");flush();
  int key=cartEvent();
  if(key==1)choice=choice==2?0:resume?choice+1:2;
  else return key==2?(choice==2?2:choice==0&&resume?1:0):-1;
 }
}
static void cartTeam(void){
 // Hold the core and its cart in PSRAM. Return from the planner without advancing a frame.
 int prevPage=page,priorHome=homeCursor;void (*oldFinish)(const char *)=finishName;
 teamOpen(0);
 while(page==TEAM_VIEW){
  teamDraw(0);flush();
  int k=cartEvent();if(k<0||k==3)break;
  if(k==2){
   uint32_t start=now();
   while(!button()&&!left_key()&&now()-start<245)WAIT(8);
   if(button()){cartRelease();k=3;}
  }
  teamKey(k);
 }
 finishName=oldFinish;homeCursor=priorHome;page=prevPage;
 if(prefDirty){pending=true;prefDirty=false;checkpoint();}
}
static bool cartFreeze(uint8_t *ram){
 int n=pocketFreeze(quickPoint);
 return n&&storeCart(ram,n);
}
static void journeyOverlay(uint8_t*ram){
 int ed=isYellow?3:isRed?1:2;
 Journey j=journeyRead(ed,ram);
 header("WHAT'S NEXT");
 if(!j.edition){
  text(-1,42,"NO IN-GAME SAVE",1,SUN);text(-1,64,"USE START / SAVE",1,IVORY);
  keysBar("Back","Back");flush();cartEvent();return;
 }
 char line[24];snprintf(line,sizeof line,"%s / %d BADGES",games[ed-1].name,j.badges);
 text(-1,24,line,1,TEAL);text(-1,40,j.hint,1,IVORY);text(-1,64,"SUGGESTED CHAPTER",1,TEAL);
 text(-1,80,editions[ed-1].chapters[j.ch].name,1,SUN);text(-1,101,"FROM GAME SAVE",1,IVORY);
 keysBar("Back","Read");flush();if(cartEvent()!=2)return;
 int prev=page,g=game,origin=gameOrigin,cursor=gameCursor;__typeof__(reader) old=reader;
 uint16_t mark=readerMarks.pos[ed-1][1];bool dirty=prefDirty;
 game=ed;readerMenu(true);readHere(j.ch,0);
 while(page==READER&&reader.full){
  readerDraw();rect(0,101,128,13,BG);text(-1,104,"BOTH / TO GAME",1,TEAL);flush();
  int k=cartEvent();if(k<1||k==3)break;
  readerPress(k);
 }
 readerMarks.pos[ed-1][1]=mark;prefDirty=dirty;reader=old;game=g;page=prev;gameOrigin=origin;gameCursor=cursor;
}
#include "link_club.h"
static int cartOverlay(uint8_t *ram,bool saved){
 int row=0;
 const char *choices[]={"Continue","What's Next","Team Dex","Volume",linked?"Disconnect":"Link Club","Victory Road","Save and Quit"};
 const char *levels[]={"OFF","1","2","3","4","5"};
 cartRelease();
 for(;;){
  header(linked?"LINK ACTIVE":saved?"GAME SAVED":"VICTORY ROAD");
  for(int i=0;i<7;i++){
   int y=19+i*12;rect(4,y-2,120,12,i==row?SUN:DIM);
   text(9,y,choices[i],1,i==row?BG:IVORY);
   if(i==3)text(98,y,levels[cartLevel],1,i==row?BG:TEAL);
  }
  text(-1,104,quiet?"DEX SOUND OFF":CART_NAME,1,TEAL);keysBar("Next",row==3?"Change":"Pick");flush();
  int k=cartEvent();
  if(k==3||(k==2&&!row))return 0;
  if(k==1){row=(row+1)%7;continue;}
  if(k==2&&row==1){journeyOverlay(ram);return 0;}
  if(k==2&&row==2){cartTeam();return 0;}
  if(k==2&&row==3){cartLevel=(cartLevel+1)%6;continue;}
  if(k==2&&row==4){clubMenu();return 0;}
  clubStop();
  if(cartFreeze(ram))return row==5&&k==2?1:2;
  footer("WRITE ERROR / RETRY");flush();WAIT(1100);cartActive=now();
 }
}
