#include "portable.h"
#include "WalkSteps.h"
#include "WalkAir.h"
#include <nvs.h>
namespace FieldWalk {
namespace {
enum {FLY_IN=2, FLY_SWAP=3};
static unsigned flightLength(int){return 0;}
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
  panel.index=m.page;panel.count=m.count;panel.item=m.item;panel.page=CHOOSE;
 }
 if(panel.page==SEND_DATA&&m.action==WL_DONE&&!apply(m,now))fail("CHECK TOTAL");
}
static Peaks detector;
}
void invalidate(){sensor=false;counter.valid=false;detector=Peaks{};}
void steps(uint16_t value,uint64_t ms){
 load();sensor=true;
 unsigned n=counter.delta(value,ms);
 if(n&&data.record(n)&&data.total-lastSaved>=128)store(data);
}
void acceleration(float x,float y,float z,uint64_t ms){
 if(!isfinite(x)||!isfinite(y)||!isfinite(z)){invalidate();return;}
 detector.sample(x,y,z,ms);steps(detector.total,ms);
}
void checkpoint(){if(loaded&&data.total!=lastSaved)store(data);}
View view(){
 View v{panel.page,panel.code,data.total,{},panel.index,panel.count,panel.screenOff,panel.error};
 const WlEntry& e=panel.page==CHOOSE?panel.item:data.partner;
 if(e.egg)memcpy(v.name,"EGG",4);else memcpy(v.name,e.name,sizeof e.name);
 return v;
}
void open(){load();panel=Panel{};}
void close(){checkpoint();release();panel=Panel{};}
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
  // The host must release Wi-Fi before starting a sync.
  panel.owns=true;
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

}
