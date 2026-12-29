#include "FieldWalk.h"
#include "WalkSteps.h"
#include "Transfer.h"
#include "egg_frames.inc"
#include "WalkAir.h"
#include "Console.h"
#include "Devices/IMU.h"
#include "Screens/Radio.h"
#include "Screens/StationArt.h"
#include "TravelArt.h"
#include "Util/Services.h"
#include <esp_timer.h>
#include <nvs.h>

namespace FieldWalk {
namespace {
enum Page { HOME, WAIT, MATCH, READ, CHOOSE, SEND_DATA, RESULT, FAILED, OPTIONS };
struct Panel {
 Page page=HOME;
 uint32_t born{},tx{},done{},code{};
 int index=0,count=0;
 WlEntry item{},previous{};int flight=0;
 const char *error=nullptr;
 bool owns=false,screenOff=true;
};
static Panel panel;
static Counter counter;
static Ledger data;
static bool loaded=false,storageError=false,sensor=false;
static uint32_t lastSaved=0;
static void load(){
 if(loaded)return;
 loaded=true;
 nvs_handle_t handle;
 auto e=nvs_open("fieldwalk",NVS_READONLY,&handle);
 if(e==ESP_ERR_NVS_NOT_FOUND)return;
 if(e!=ESP_OK){storageError=true;return;}
 Ledger copy{};size_t size=sizeof copy;
 e=nvs_get_blob(handle,"trip1",&copy,&size);nvs_close(handle);
 if(e==ESP_ERR_NVS_NOT_FOUND)return;
 if(e!=ESP_OK||copy.schema<Ledger::ALL||copy.schema>Ledger::ASK||size!=sizeof copy||copy.owner.credited>copy.total||
    copy.owner.id!=copy.partner.id||copy.pending.total>copy.total){storageError=true;return;}
 data=copy;lastSaved=data.total;
}
static bool store(const Ledger& d){
 if(storageError)return false;
 nvs_handle_t handle;
 if(nvs_open("fieldwalk",NVS_READWRITE,&handle)!=ESP_OK)return false;
 bool ok=nvs_set_blob(handle,"trip1",&d,sizeof d)==ESP_OK&&nvs_commit(handle)==ESP_OK;
 nvs_close(handle);
 if(ok){data=d;lastSaved=data.total;}
 return ok;
}
static void release(){
 if(panel.owns){wlRadioOff();panel.owns=false;}
}
static void fail(const char* why){release();panel.page=FAILED;panel.error=why;}
static bool apply(const WlMsg& msg,uint32_t now){
 Ledger next=data;
 if(!next.accept(msg.binding,msg.item))return false;
 WlEntry before=data.partner;
 // FLY_IN retains the binding for duplicate suppression. It is not a live assignment.
 bool home=msg.action==WL_DONE&&msg.page==FLY_IN;
 if(msg.action!=WL_DONE&&data.away()&&data.owner.id==msg.binding.id)home=true;
 next.schema=home?Ledger::RETURNED:Ledger::ASK;
 if(home)next.total=next.owner.credited;
 if(!store(next)){fail("CHECK SAVE");return true;}
 panel.previous=before;
 panel.flight=msg.action==WL_DONE&&msg.page<=FLY_SWAP?msg.page:0;
 WlMsg ack{};ack.action=WL_RECEIVED;wlSend(&ack);
 panel.page=RESULT;panel.done=now;
 return true;
}
static void handle(const WlMsg& m,uint32_t now){
 if(m.action==WL_REFUSE){fail("CHECK AIPI");return;}
 if(panel.page==READ&&m.action==WL_PAGE&&(m.page==panel.index||panel.index==255)&&m.count&&m.count<=25&&m.page<m.count&&m.item.id){
  if(!data.matches(m.binding)){
   // A prior save ACK may have been lost. Never guess an identity or re-credit.
   if(!data.pendingMatches(m.binding)){fail("OTHER TRIP");return;}
   WlMsg recovered=m;recovered.item=data.requested;apply(recovered,now);return;
  }
  // A legacy trip can acquire its XP snapshot without any ownership change.
  // Only a matched session and an exact live traveller can fill the missing data.
  if(data.away()&&!data.pending.to&&!wlHasXP(&data.partner)&&wlHasXP(&m.item)&&
     data.partner.id==m.item.id&&data.partner.species==m.item.species&&!data.partner.egg){
   Ledger fresh=data;fresh.partner=m.item;
   if(!store(fresh)){fail("CHECK SAVE");return;}
  }
  panel.index=m.page;panel.count=m.count;panel.item=m.item;panel.page=CHOOSE;
 }
 if(panel.page==SEND_DATA&&m.action==WL_DONE&&!apply(m,now))fail("CHECK TOTAL");
}
static const char* title(const WlEntry& e){return e.egg?"FIELD EGG":e.name;}
}
void sample(IMU& imu,bool force){
 load();
 uint64_t ms=esp_timer_get_time()/1000;
 if(!force&&counter.valid&&ms-counter.when<1000)return;
 uint16_t value=0;
 sensor=imu.walkCounter(value);
 if(!sensor)return;
 unsigned n=counter.delta(value,ms);
 if(n){
  Console::steps+=n;Console::history[0]+=n;
  if(data.record(n)&&data.total-lastSaved>=128)store(data);
 }
}
static bool suspended=false;
void standby(IMU& imu,bool entering){
 if(entering){
  sample(imu,true);
  suspended=!data.sleepSteps();
  if(suspended){imu.walkEnabled(false);counter.valid=false;}
 }else{
  if(suspended){imu.walkEnabled(true);counter.valid=false;suspended=false;}
  sample(imu,true);
 }
}
void beforeReset(IMU& imu){
 if(counter.valid)sample(imu,true);
 counter.valid=false;
}
void checkpoint(IMU& imu){
 sample(imu,true);
 if(data.total!=lastSaved)store(data);
}
bool counterOK(){return sensor;}
void open(){load();panel=Panel{};}
void close(){release();panel=Panel{};}
bool busy(){return panel.owns;}
void press(int d,uint32_t now){
 if(panel.page==OPTIONS){
  if(d){panel.screenOff=!panel.screenOff;return;}
  Ledger next=data;next.schema=panel.screenOff?Ledger::ALL:Ledger::ACTIVE;
  if(!store(next)){fail("CHECK SAVE");return;}
  panel.page=HOME;return;
 }
 if(panel.page==RESULT&&now-panel.done<flightLength(panel.flight))return;
 if((panel.page==HOME||panel.page==RESULT)&&d&&data.away()){
  panel.screenOff=data.sleepSteps();panel.page=OPTIONS;return;
 }
 if(panel.page==CHOOSE){
  if(d){
   panel.index=(panel.index+panel.count+d)%panel.count;
   panel.page=READ;panel.tx=now-300;
  }else{
   auto imu=static_cast<IMU*>(Services.get(Service::IMU));
   if(imu)sample(*imu,true);
   if(!sensor){fail("STEP SENSOR");return;}
   Ledger next=data;
   next.pending={data.owner.id,panel.item.id,data.owner.trip,data.total};
   next.requested=panel.item;
   if(!store(next)){fail("CHECK SAVE");return;}
   panel.page=SEND_DATA;panel.tx=now-300;
  }
  return;
 }
 if(d)return;
 if(panel.page==HOME||panel.page==FAILED||panel.page==RESULT){
  close();
  if(storageError){fail("CHECK STORAGE");return;}
  if(!sensor){fail("STEP SENSOR");return;}
  // Home Deck uses the same Wi-Fi driver. Release its idle grace lease first.
  radioRelease();panel.owns=true;
  if(!wlRadioOn(1,now)){fail("RADIO BUSY");return;}
  panel.page=WAIT;panel.born=now;
 }else if(panel.page==MATCH){
  airWalk.confirmed=true;panel.index=255;panel.page=READ;panel.tx=now-300;
 }
}
void tick(uint32_t now){
 if(panel.page==RESULT&&now-panel.done>=flightLength(panel.flight)&&data.schema==Ledger::ASK){
  release();panel.page=OPTIONS;panel.screenOff=true;return;
 }
 if(!panel.owns)return;
 if(panel.page==RESULT){if(now-panel.done>=240)release();return;}
 if(now-panel.born>=45000){fail("RETRY BOTH");return;}
 WlMsg m{};
 if(wlPoll(now,&m))handle(m,now);
 if(panel.page==WAIT&&airWalk.keyed){panel.page=MATCH;panel.code=airWalk.code;}
 if((panel.page==READ||panel.page==SEND_DATA)&&now-panel.tx>=250){
  WlMsg tx{};
  if(panel.page==READ){tx.action=WL_GET;tx.page=panel.index;}
  else{tx.action=WL_OFFER;tx.offer=data.pending;}
  wlSend(&tx);panel.tx=now;
 }
}
#include "watch_anim.inc"
const char* draw(Surface& s,uint32_t now){
 char buf[32];auto t=now/100;
 s.rect(0,16,128,93,0);
 for(int i=0;i<12;i++)s.rect(5+10*i,18,8,2,int(t%12)==i?6:2);
 if(panel.page==OPTIONS){
  s.center(25,"COUNT STEPS",11);
  for(int i=0;i<2;i++){
   int y=43+i*20;bool selected=(i==0)==panel.screenOff;
   s.rect(5,y,118,16,selected?6:2);
   s.center(y+4,i?"AWAKE ONLY":"SCREEN OFF TOO",selected?0:5);
  }
  s.center(90,"THIS TRIP",4);
  return "ROCK / SET";
 }
 if(panel.page==MATCH){
  s.center(30,"COMPARE WITH AIPI",5);
  snprintf(buf,sizeof buf,"%06u",(unsigned)panel.code);
  s.center(52,buf,6,2);s.center(82,"BACK IF DIFFERENT",11);return "SELECT MATCH";
 }
 if(panel.page==FAILED){
  s.center(40,panel.error,7);s.center(65,"NO STEPS CLEARED",5);return "SELECT RETRY";
 }
 if(panel.page==READ||panel.page==WAIT||panel.page==SEND_DATA){
  for(int i=0;i<5;i++){
   int a=8+((t+4*i)%20);s.rect(31+14*i,63-a,8,a,i%2?6:11);
  }
  s.center(72,panel.page==WAIT?"OPEN WALK SYNC":panel.page==READ?"MATCH ON AIPI":"SAVE ON AIPI",5);
  snprintf(buf,sizeof buf,"%u SEC",(unsigned)(45-std::min<uint32_t>(45,(now-panel.born)/1000)));s.center(91,buf,4);
  return "BACK CANCELS";
 }
 if(panel.page==RESULT&&now-panel.done<flightLength(panel.flight)){
  auto f=flightFrame(&s,watchInk,true,panel.flight,now-panel.done);
  const auto& subject=f.returning?panel.previous:data.partner;
  s.center(24,f.returning?"TO FIELD DEX":"TO ARTEMIS",11);
  if(f.actor)partnerArt(s,subject,f.foot,f.phase,48);
  s.center(92,title(subject),5);return "SYNC SAVED";
 }
 if((panel.page==HOME||panel.page==RESULT)&&data.away()&&!data.pending.to){
  const auto& who=data.partner;
  unsigned steps=data.total-data.owner.credited;
  unsigned frame=(now/240)%12;
  s.center(22,title(who),5);
  int bounce=frame==1||frame==7?1:frame==2?2:0;
  for(int y=0;y<3;y++)s.rect(46+3*y+bounce,69+y,36-6*y-2*bounce,1,2);
  partnerArt(s,who,68-bounce,t,37);
  for(int j=0;j<2;j++){
   int x=j?99:27,y=62-(int)((t+11*j)%26);
   if(y<55){s.rect(x-2,y,5,1,11);s.rect(x,y-2,1,5,6);}
  }
  snprintf(buf,sizeof buf,"%u STEPS",steps);s.center(74,buf,5);
  unsigned fill=steps%100,unit=100;
  if(wlHasXP(&who)){
   unit=who.unit;
   unsigned xp=who.progress+(steps+uint64_t(who.carry))/100;
   unsigned lv=who.level+xp/unit;
   if(lv>=who.cap){fill=unit;snprintf(buf,sizeof buf,"LV %u  XP CAP",unsigned(who.cap));}
   else{fill=xp%unit;snprintf(buf,sizeof buf,"LV %u  XP %u/%u",lv,fill,unit);}
  }else snprintf(buf,sizeof buf,who.egg?"EGG  %u/100":"TRIP  %u/100",fill);
  s.center(85,buf,6);
  s.rect(8,96,112,7,2);s.rect(10,98,108,3,0);
  if(fill)s.rect(10,98,(108*fill+unit-1)/unit,3,11);
  return "ROCK MODE SEL RETURN";
 }
 const bool choose=panel.page==CHOOSE;
 const auto& it=choose?panel.item:data.partner;
 if(choose)snprintf(buf,sizeof buf,"%s %d/%d",data.away()&&it.id==data.owner.id?"RETURN":"WALK",panel.index+1,panel.count);
 else snprintf(buf,sizeof buf,"%s",panel.page==RESULT?(panel.flight==FLY_IN?"BACK ON DEX":"SYNC SAVED"):data.pending.to?"VERIFY SYNC":"FIELD WALK");
 s.center(25,buf,11);
 if(it.id&&(choose||data.away()))partnerArt(s,it,68,t,32);
 else capsule(&s,watchInk,64,52,0,0);
 s.center(71,it.id&&(choose||data.away())?title(it):"NO PARTNER",5);
 if(choose)snprintf(buf,sizeof buf,data.away()?"BANK %u STEPS":"TAKE ON WALK",unsigned(data.total-data.owner.credited));
 else if(data.away())snprintf(buf,sizeof buf,"%u %s",unsigned(data.total-data.owner.credited),data.sleepSteps()?"ALL DAY":"AWAKE");
 else snprintf(buf,sizeof buf,"SELECT SYNC");
 s.center(90,buf,6);
 return choose?"ROCK / SELECT":data.away()?"ROCK MODE  SEL SYNC":"FIELD WALK";
}
}
