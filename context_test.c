#define CONTEXT_TEST
#include "voice_lab_test.c"
#undef main
#include "main/tour.h"
#include "main/context.h"
static void tickPad(int dt,bool r){
 simtime+=dt;rightHeld=r;assert(researchFrame(simtime));
}
static void prompt(void){
 page=15;runningGame=true;resetPad(simtime);tickPad(10,0);tickPad(10,1);tickPad(45,0);tickPad(60,1);
 assert(page==APP_MENU);rightHeld=false;shot();
 dexPress(true,1);dexPress(false,1);shot();dexPress(false,2);dexPress(false,2);
 assert(page==15);
}
#ifndef PIN_TEST
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();setupInfoTour();setupContext();memset(slots,255,sizeof slots);studioInit();shots=fopen("private/menus.raw","wb");
 enter(25);dexPress(false,2);assert(page==7&&choice==16);shot();dexPress(false,1);assert(page==NAME_ENTRY);typeName(3);
 for(int mode=0;mode<STATIONS;mode++){
  campAt(mode);prompt();assert(tr.scene==CAMP&&tr.mode==mode&&!walkRequested);
 }
 campAt(PROF);goBrief();liveStart();int round=tr.round;prompt();assert(tr.scene==LIVE&&tr.round==round);
 researchBack();prompt();assert(tr.scene==PAUSE);
 campAt(GARDEN);resetPad(simtime);tickPad(5,0);tickPad(20,1);tickPad(50,0);tickPad(260,0);assert(tr.scene==BRIEF);
 campAt(RUN);goBrief();liveStart();tickPad(20,1);assert(!keys.waiting&&keys.immediate);tickPad(40,0);tickPad(40,1);assert(page==15&&keys.immediate);tickPad(40,0);
 page=HOME;studioOpen(HOME);dexPress(false,2);assert(page==APP_MENU);shot();dexPress(false,1);assert(page==HOME);
 settingsOpen(HOME);dexPress(false,2);assert(page==APP_MENU&&ctxCount()==3);shot();for(int j=0;j<3;j++)dexPress(true,1);assert(ctxRow==0);dexPress(false,2);assert(page==SETTINGS);
 page=CARD;cardPage=0;dexPress(false,2);assert(page==APP_MENU);shot();dexPress(false,1);assert(page==NAME_ENTRY);
 game=9;readerMenu(true);dexPress(false,2);assert(page==APP_MENU);shot();dexPress(false,1);assert(page==READER&&reader.mode==ASK_LAST);
 fclose(shots);puts("PASS app menus, 15 Park stations, quiz, pause, immediate jump, single R and close");
}
#endif
