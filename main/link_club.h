#pragma once
#include "link_wire.h"
extern void pocketCable(bool (*fn)(bool,uint8_t,uint8_t*));
static LinkWire cableWire;
static bool linked,linkLost;
static uint32_t clubLast,clubPing;
static WlMsg waitingCall;
static void clubSend(int action,uint32_t seq,uint8_t value){
 WlMsg m={.action=action,.page=value};m.binding.trip=seq;wlSend(&m);
}
static void clubStop(void){
 if(linked)clubSend(LC_END,0,0);
 pocketCable(NULL);
 if(wlClub){wlRadioOff();wlClub=false;}
 linked=false;linkLost=false;
}
static bool clubPump(bool armed,uint8_t tx,uint8_t *rx,uint32_t expected){
 if(!linked||linkLost)return false;
 uint32_t t=now();
 if(t-clubLast>30000){linkLost=true;return false;}
 if(t-clubPing>=350){clubSend(LC_ACK,0,0);clubPing=t;}
 WlMsg m={0};
 if(waitingCall.action&&armed){m=waitingCall;waitingCall.action=0;}
 else if(!wlPoll(t,&m))return false;
 uint32_t seq=m.binding.trip;clubLast=t;
 if(m.action==LC_END){linkLost=true;return false;}
 if(m.action==LC_READY)clubSend(LC_ACK,0,0);
 if(m.action==LC_REPLY&&expected&&seq==expected){*rx=m.page;return true;}
 if(m.action!=LC_CALL)return false;
 int result=lcCall(&cableWire,seq,armed,tx);
 if(!result&&seq==cableWire.served+1)waitingCall=m;
 if(result)clubSend(LC_REPLY,seq,cableWire.reply);
 if(result==2){*rx=m.page;return true;}
 return false;
}
static bool clubByte(bool clock,uint8_t tx,uint8_t *rx){
 if(!clock)return clubPump(true,tx,rx,0);
 if(linkLost)return false;
 uint32_t start=now(),last=start-10,seq=++cableWire.sent;
 while(now()-start<1800&&!linkLost){
  if(now()-last>=8){clubSend(LC_CALL,seq,tx);last=now();}
  if(clubPump(false,0,rx,seq))return true;
  WAIT(1);
 }
 linkLost=true;return false;
}
#ifndef CLUB_TEST
static void clubMenu(void){
 if(linked){clubStop();return;}
 header("LINK CLUB");text(-1,40,"SAVE FIRST",1,SUN);
 text(-1,61,"BOTH / CANCEL",1,TEAL);keysBar("Host","Join");flush();
 int role=cartEvent()-1;if(role<0||role>1)return;
 wlClub=true;
 if(!wlRadioOn(role,now())){clubStop();footer("RADIO BUSY");flush();WAIT(900);return;}
 uint32_t begin=now(),ping=begin-200;int shown=-1;bool ready=false;
 while(now()-begin<45000){
  WlMsg m={0};bool got=wlPoll(now(),&m);
  if(left_key())break;
  int stage=airWalk.confirmed?2:airWalk.keyed?1:0;
  if(shown!=stage){
   shown=stage;header("LINK CLUB");
   if(!stage)text(-1,43,role?"FINDING HOST":"FINDING GUEST",1,IVORY);
   else{char buf[20];snprintf(buf,sizeof buf,"%06u",(unsigned)airWalk.code);
    text(-1,40,buf,2,SUN);text(-1,72,stage==1?"SAME CODE?":"WAITING",1,IVORY);}
   keysBar("Cancel",stage==1?"Match":"Wait");flush();
  }
  if(stage==1&&button()){cartRelease();airWalk.confirmed=true;}
  if(airWalk.confirmed){
   if(got&&(m.action==LC_READY||m.action==LC_ACK)){
    ready=true;clubSend(LC_ACK,0,0);
    if(m.action==LC_ACK) {
     cableWire=(LinkWire){0};waitingCall=(WlMsg){0};linked=true;
     clubLast=clubPing=now();pocketCable(clubByte);return;
    }
   }
   if(now()-ping>=150){clubSend(ready?LC_ACK:LC_READY,0,0);ping=now();}
  }
  WAIT(8);
 }
 clubStop();cartRelease();
}
#endif
