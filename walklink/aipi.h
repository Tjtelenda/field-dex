#pragma once
#ifndef WL_LOCAL_TEST
#include "radio.h"
#endif
#include "Transfer.h"
#include "dex_actor.h"
enum {WL_SCAN,WL_CODE,WL_READY,WL_ASK,WL_SAVED,WL_ERROR,WL_RECALL,WL_HOME_OK,WL_ROUTES,WL_REPORT};
static struct {
 uint32_t born,draw,last,delta,done;
 int stage,flight,reportPage;uint32_t arrival;bool received;
 bool released,returning,training;
 uint64_t preferred;
 unsigned count;
 WlEntry roster[25],chosen,previous;
 WlOffer offer;
 WlBinding before,next;
 const char *error;
} walkPanel;
#ifdef WL_EXPEDITIONS
#include "../main/trail_ui.h"
#endif
static inline void wlStop(void){wlRadioOff();memset(&walkPanel,0,sizeof walkPanel);}
static void wlFail(const char *why){
 wlRadioOff();walkPanel.stage=WL_ERROR;walkPanel.error=why;
}
static bool wlStart(uint32_t ms){
 memset(&walkPanel,0,sizeof walkPanel);
 walkPanel.born=walkPanel.last=ms;walkPanel.draw=ms-140;
 walkPanel.count=wlRoster(walkPanel.roster);
 walkPanel.before=wlCurrent();
 walkPanel.preferred=wlPreferred?wlPreferred:walkPanel.before.id;wlPreferred=0;
 walkPanel.training=wlTraining();
 if(walkPanel.count<=25)for(unsigned i=0;i<walkPanel.count;i++)
  if(walkPanel.roster[i].id==walkPanel.before.id)walkPanel.previous=walkPanel.roster[i];
 if(!walkPanel.count||walkPanel.count>25)wlFail("NO ROSTER");
#ifdef WL_EXPEDITIONS
 else{
  trailChoice=walkPanel.training?trailCurrent():extras.trail.log.route<ROUTES?extras.trail.log.route:0;
  walkPanel.stage=WL_ROUTES;
 }
#else
 else if(!wlRadioOn(0,ms))wlFail("RADIO BUSY");
#endif
 return true;
}
static void wlReply(int action,unsigned index){
 WlMsg m;memset(&m,0,sizeof m);
 m.action=action;m.binding=wlCurrent();m.count=walkPanel.count;m.page=index;
 if(action==WL_PAGE&&index<walkPanel.count)m.item=walkPanel.roster[index];
 else {m.offer=walkPanel.offer;m.item=walkPanel.chosen;}
 if(action==WL_DONE)m.page=walkPanel.flight;
 wlSend(&m);
}
static bool wlMatch(WlBinding a,WlBinding b){return a.id==b.id&&a.trip==b.trip&&a.credited==b.credited;}
static void wlPacket(const WlMsg *m,uint32_t ms){
 if(walkPanel.stage==WL_SAVED){
  if(m->action==WL_RECEIVED){walkPanel.received=true;walkPanel.arrival=ms;wlRadioOff();return;}
  if(m->action==WL_OFFER)wlReply(WL_DONE,0);
  return;
 }
 if(walkPanel.stage!=WL_READY&&walkPanel.stage!=WL_ASK)return;
 if(m->action==WL_GET&&walkPanel.stage==WL_READY){
  unsigned page=m->page;
  if(page==255){ // First page asks for current partner, or first available entry.
   page=0;
   for(unsigned k=0;k<walkPanel.count;k++)if(walkPanel.roster[k].id==walkPanel.preferred){page=k;break;}
  }
  if(page<walkPanel.count)wlReply(WL_PAGE,page);
  return;
 }
 if(m->action!=WL_OFFER)return;
 if(walkPanel.stage==WL_ASK){wlReply(WL_REVIEW,0);return;}
 walkPanel.offer=m->offer;
 int status=wlPlan(walkPanel.before,m->offer,&walkPanel.next,&walkPanel.delta);
 unsigned j=0;while(j<walkPanel.count&&walkPanel.roster[j].id!=m->offer.to)j++;
 if(status==WL_BAD||j==walkPanel.count||!wlMatch(walkPanel.before,wlCurrent())){
  wlReply(WL_REFUSE,0);wlFail("LINK MISMATCH");return;
 }
 walkPanel.chosen=walkPanel.roster[j];
 walkPanel.returning=walkPanel.training&&walkPanel.before.id==m->offer.to;
 if(status==WL_REPEAT&&m->offer.id!=m->offer.to){
  walkPanel.done=ms;walkPanel.stage=WL_SAVED;wlReply(WL_DONE,0);return;
 }
 walkPanel.stage=WL_ASK;walkPanel.released=false;wlReply(WL_REVIEW,0);
}
static void dexInk(void *ctx,int x,int y,int w,int h,int ink){
 (void)ctx;
 static const uint16_t colors[]={BG,DIM,0x11e9,0x3350,0xacfe,IVORY,SUN,0xf925,0xb106,0x4926,0x35b2,TEAL,IVORY,0xffff};
 rect(x,y,w,h,colors[ink]);
}
static void wlPaint(uint32_t ms){
 char line[32];int phase=(ms/100)%12;
 rect(0,0,128,128,BG);header("FIELD WALK");
 int mode=walkPanel.stage;
 if(mode==WL_SAVED&&walkPanel.received&&ms-walkPanel.arrival<flightLength(walkPanel.flight)){
  Flight f=flightFrame(NULL,dexInk,false,walkPanel.flight,ms-walkPanel.arrival);
  WlEntry *subject=f.returning?&walkPanel.previous:&walkPanel.chosen;
  text(-1,24,f.returning?"TO FIELD DEX":"TO ARTEMIS",1,TEAL);
  if(f.actor)dexActor(subject->species,subject->egg,subject->shiny,f.foot,f.phase);
  text(-1,92,subject->egg?"FIELD EGG":subject->name,1,IVORY);
  text(-1,116,"IN TRANSIT",1,TEAL);flush();return;
 }
 for(int j=0;j<12;j++)rect(5+j*10,19,8,2,j==phase||mode==WL_SAVED?TEAL:DIM);
 if(mode==WL_SCAN||mode==WL_READY){
  for(int j=0;j<7;j++){
   int h=(phase+3*j)%12;
   rect(26+j*12,62-h*2,6,2+h*2,j==phase%7?SUN:TEAL);
  }
  text(-1,73,mode==WL_SCAN?"OPEN ARTEMIS":"CHOOSE ON WATCH",1,IVORY);
 }else if(mode==WL_CODE){
  text(-1,28,"MATCH ON BOTH",1,IVORY);
  snprintf(line,sizeof line,"%06u",(unsigned)airWalk.code);text(-1,45,line,2,SUN);
  text(-1,72,"SAME CODE ONLY",1,TEAL);
 }else if(mode==WL_RECALL){
  text(-1,31,"RETURN WITHOUT",1,SUN);text(-1,45,"THE WATCH?",1,IVORY);
  text(-1,69,"UNSYNCED STEPS",1,SUN);text(-1,81,"WILL BE LOST",1,SUN);
 }else if(mode==WL_HOME_OK){
  text(-1,50,"BACK HOME",1,TEAL);text(-1,71,"TRAIN TO RESUME",1,IVORY);
 }else if(mode==WL_ERROR){
  text(-1,45,walkPanel.error,1,SUN);text(-1,69,"RETRY BOTH",1,IVORY);
 }else{
  text(-1,29,mode==WL_SAVED?"SAVED":walkPanel.training?"RETURN STEPS":"START A WALK",1,TEAL);
  snprintf(line,sizeof line,"+%u",(unsigned)(walkPanel.training?walkPanel.delta:0));text(-1,45,line,strlen(line)>10?1:2,SUN);
  text(-1,69,walkPanel.returning?"BACK HOME":"WALK WITH",1,TEAL);text(-1,82,walkPanel.chosen.egg?"EGG":walkPanel.chosen.name,1,IVORY);
 }
 if(mode<WL_SAVED){
  unsigned elapsed=ms-walkPanel.born;
  snprintf(line,sizeof line,"%u S",(unsigned)(45-elapsed/1000));text(-1,99,line,1,TEAL);
 }else if(mode==WL_SAVED)text(-1,99,walkPanel.received?"SYNC COMPLETE":airWalk.air?"WAIT FOR WATCH":"CHECK WATCH",1,TEAL);
 if(mode==WL_SAVED&&airWalk.air)text(-1,116,"SYNCING",1,TEAL);
 else if(mode==WL_RECALL)keysBar("Cancel","Confirm");
 else if((mode==WL_SCAN||mode==WL_ERROR)&&wlTraining())keysBar("Back","Recall");
 else keysBar(mode>=WL_SAVED?"Back":"Cancel",mode==WL_CODE?"Match":mode==WL_ASK?"Save":mode>=WL_SAVED?"Done":"-");
 flush();
}
static bool wlFrame(uint32_t ms){
#ifdef WL_EXPEDITIONS
 if(walkPanel.stage==WL_SAVED&&walkPanel.received&&walkPanel.training&&walkPanel.flight&&
    ms-walkPanel.arrival>=flightLength(walkPanel.flight)){
  walkPanel.stage=WL_REPORT;walkPanel.last=ms;walkPanel.released=false;
 }
 if(wlLocalPanel()){
  bool l=left_key(),r=button();
  if(!l&&!r&&ms-walkPanel.last>=110)walkPanel.released=true;
  if(ms-walkPanel.last>=60000){wlStop();return false;}
  if((l||r)&&walkPanel.released){
   walkPanel.last=ms;walkPanel.released=false;
   if(walkPanel.stage==WL_REPORT){
    if(r){wlStop();return false;}
    walkPanel.reportPage^=1;
   }else if(l){
    trailChoice=(trailChoice+1)%(TRAIL_EXIT+1);
    if(trailChoice==TRAIL_REPORT&&!extras.trail.log.report.partnerSerial)trailChoice=TRAIL_EXIT;
   }else if(trailChoice==TRAIL_REPORT)walkPanel.stage=WL_REPORT;
   else if(trailChoice==TRAIL_EXIT){wlStop();return false;}
   else{
    walkPanel.born=ms;walkPanel.stage=WL_SCAN;
    if(!wlRadioOn(0,ms))wlFail("RADIO BUSY");
    return true;
   }
   walkPanel.draw=ms-120;
  }
  if(ms-walkPanel.draw>=100){
   walkPanel.draw=ms;
   if(walkPanel.stage==WL_REPORT)trailReportDraw((ms/100)%1000);
   else trailMenuDraw((ms/100)%1000);
   flush();
  }
  return true;
 }
#endif
 if(ms-walkPanel.born>=45000&&walkPanel.stage<WL_SAVED)wlFail("LINK TIMEOUT");
 if(walkPanel.stage==WL_SAVED&&airWalk.air&&ms-walkPanel.done>=5000)wlRadioOff();
 if(ms-walkPanel.born>=52000&&(!walkPanel.received||ms-walkPanel.arrival>=flightLength(walkPanel.flight))){wlStop();return false;}
 WlMsg m;
 if(wlPoll(ms,&m))wlPacket(&m,ms);
 if(airWalk.keyed&&walkPanel.stage==WL_SCAN){walkPanel.stage=WL_CODE;walkPanel.released=false;}
 bool l=left_key(),r=button();
 if(walkPanel.stage==WL_SAVED&&(airWalk.air||(walkPanel.received&&ms-walkPanel.arrival<flightLength(walkPanel.flight)))){
  walkPanel.released=false;walkPanel.last=ms;
 }
 if(!l&&!r&&ms-walkPanel.last>=110)walkPanel.released=true;
 if((l||r)&&walkPanel.released){
  walkPanel.released=false;walkPanel.last=ms;
  if(!l&&walkPanel.stage==WL_RECALL){
   if(wlMatch(wlCurrent(),walkPanel.before)&&wlRecall())walkPanel.stage=WL_HOME_OK;
   else wlFail("SAVE FAILED");
  }else if(!l&&(walkPanel.stage==WL_SCAN||walkPanel.stage==WL_ERROR)&&wlTraining()){
   wlRadioOff();walkPanel.stage=WL_RECALL;
  }else if(l||walkPanel.stage>=WL_SAVED){wlStop();return false;}
  if(walkPanel.stage==WL_CODE){airWalk.confirmed=true;walkPanel.stage=WL_READY;}
  else if(walkPanel.stage==WL_ASK){
   if(!wlMatch(wlCurrent(),walkPanel.before)||!wlCommit(walkPanel.next,walkPanel.before.id,walkPanel.delta)||!wlMatch(wlCurrent(),walkPanel.next)){
    wlReply(WL_REFUSE,0);wlFail("SAVE FAILED");
   }else{
    walkPanel.flight=walkPanel.returning?FLY_IN:walkPanel.training&&walkPanel.previous.id?FLY_SWAP:FLY_OUT;
    walkPanel.done=ms;walkPanel.stage=WL_SAVED;wlReply(WL_DONE,0);}
  }
 }
 if(ms-walkPanel.draw>=(walkPanel.received&&ms-walkPanel.arrival<flightLength(walkPanel.flight)?40u:100u)){walkPanel.draw=ms;wlPaint(ms);}
 return true;
}
