#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <vector>
#include <deque>
#include <algorithm>
#include <mbedtls/ecdh.h>
#include <mbedtls/gcm.h>
#include <mbedtls/md.h>
#include <mbedtls/platform_util.h>
#include "WalkSteps.h"
#include "StationArt.h"
#include "TravelArt.h"
#include "Transfer.h"
#include "egg_frames.inc"
extern "C" void actorHost(uint16_t *,int,bool,bool,int,int);
using Bytes=std::vector<uint8_t>;
struct FakeQueue{size_t size; std::deque<Bytes> v;};
using QueueHandle_t=FakeQueue*;
static QueueHandle_t xQueueCreate(int,size_t n){return new FakeQueue{n};}
static void xQueueReset(QueueHandle_t q){q->v.clear();}
static void xQueueSend(QueueHandle_t q,const void *b,int){auto p=(const uint8_t*)b;q->v.emplace_back(p,p+q->size);}
static bool xQueueReceive(QueueHandle_t q,void *b,int){
 if(q->v.empty())return false;
 memcpy(b,q->v.front().data(),q->size);q->v.pop_front();return true;
}
enum {ESP_OK=0, ESP_ERR_INVALID_STATE=1, ESP_ERR_NVS_NOT_FOUND=2, ESP_NOW_MAX_DATA_LEN=250, WIFI_SECOND_CHAN_NONE=0, WIFI_IF_STA=0, WIFI_MODE_STA=1, WIFI_STORAGE_RAM=1,pdTRUE=1};
using esp_err_t=int;
struct esp_now_recv_info_t{uint8_t src_addr[6];};
struct esp_now_peer_info_t{uint8_t peer_addr[6];int channel,ifidx;};
struct wifi_init_config_t{int static_rx_buf_num,static_tx_buf_num,dynamic_rx_buf_num,rx_ba_win,nvs_enable;};
#define WIFI_INIT_CONFIG_DEFAULT() {}
static void esp_fill_random(void *p,size_t n){arc4random_buf(p,n);}
static int radios,airs,loops;
static bool failInit=false;
static int esp_netif_init(){return 0;}
static int esp_event_loop_create_default(){loops++;return 0;}
static int esp_event_loop_delete_default(){loops--;return 0;}
static int esp_wifi_init(wifi_init_config_t *c){assert(!c->nvs_enable);radios++;return 0;}
static int esp_wifi_stop(){return 0;}
static int esp_wifi_deinit(){radios--;return 0;}
static int esp_wifi_set_storage(int n){assert(n==WIFI_STORAGE_RAM);return 0;}
static int esp_wifi_set_mode(int){return 0;}
static int esp_wifi_start(){return 0;}
static int esp_wifi_set_channel(int n,int){assert(n==1);return 0;}
static int esp_now_init(){if(failInit)return 1;airs++;return 0;}
static int esp_now_deinit(){airs--;return 0;}
static int esp_now_add_peer(esp_now_peer_info_t*){return 0;}
static int esp_now_register_recv_cb(void (*)(const esp_now_recv_info_t*,const uint8_t*,int)){return 0;}
static int esp_now_unregister_recv_cb(){return 0;}
static std::deque<Bytes> packets;
static int esp_now_send(const uint8_t*,const uint8_t *p,size_t n){packets.emplace_back(p,p+n);return 0;}
static uint32_t fakeMs=1000;
struct IMU{bool enabled=true;void walkEnabled(bool on){enabled=on;}uint16_t steps=0;bool walkCounter(uint16_t& n){n=steps;return enabled;}} imu;
enum class Service{IMU};
struct ServicesFake{IMU* get(Service){return &imu;}}Services;
static int64_t esp_timer_get_time(){return (int64_t)fakeMs*1000;}
namespace Console{unsigned steps=0,history[12]={};}
using nvs_handle_t=int;
enum{NVS_READONLY,NVS_READWRITE};
static Bytes flash,temp;
static int nvs_open(const char*,int mode,int *h){*h=1;return mode==NVS_READONLY&&flash.empty()?ESP_ERR_NVS_NOT_FOUND:0;}
static int nvs_set_blob(int,const char*,const void *data,size_t n){auto p=(const uint8_t*)data;temp.assign(p,p+n);return 0;}
static int nvs_get_blob(int,const char*,void *data,size_t *n){assert(*n==flash.size());memcpy(data,flash.data(),*n);return 0;}
static int nvs_commit(int){flash=temp;return 0;}
static void nvs_close(int){}
static void radioRelease(){}
namespace Dex {
#include "wire.inc"
static WlBinding state{};
static unsigned steps{};
static uint64_t wlPreferred;
static bool away;
static bool wlTraining(){return away;}
static bool wlRecall(){away=false;return true;}
static bool failCommit=false;
static unsigned wlRoster(WlEntry *out){
 out[0]={123,25,0,0,"PIKACHU",0xd7,8,25,24,25,30};out[1]={456,0,1,0,"EGG"};return 2;
}
static WlBinding wlCurrent(){return state;}
static bool wlCommit(WlBinding b,uint64_t prev,uint32_t delta){
 assert(prev==state.id);if(failCommit)return false;if(away)steps+=delta;away=!(away&&prev==b.id);state=b;return true;
}
static bool right,left;
static bool left_key(){return left;}
static bool button(){return right;}
static void flush(){}
static uint16_t fb[128*128];
#include "lcd.inc"
static void dexActor(int id,bool egg,bool shiny,int foot,int tick){actorHost(fb,id,egg,shiny,foot,tick);}
#include "hostAipi.inc"
}
#include "wire.inc"
#include "watch.inc"
namespace Watch=FieldWalk;
static void deliver(){
 while(!packets.empty()){
  auto p=packets.front();packets.pop_front();
  esp_now_recv_info_t info{{0,1,2,3,4,(uint8_t)(5+p[4])}};
  if(p[4])Dex::wlReceive(&info,p.data(),p.size());
  else wlReceive(&info,p.data(),p.size());
 }
}
static void advance(unsigned ms){
 for(unsigned j=0;j<ms;j+=40){
  fakeMs+=40;deliver();Dex::wlFrame(fakeMs);Watch::tick(fakeMs);
 }
}
static void click(){Dex::right=true;advance(40);Dex::right=false;advance(160);}
static void screen(FILE *out){
 Dex::wlPaint(fakeMs);
 for(auto px:Dex::fb){
  uint16_t c=__builtin_bswap16(px);fputc((c>>11)*255/31,out);fputc((c>>5&63)*255/63,out);fputc((c&31)*255/31,out);
 }
 Surface s;s.clear(Prints::Teal);auto hint=Watch::draw(s,fakeMs);s.header(2,"FIELD WALK",true);s.foot(hint,true);
 for(unsigned char p:s.pix){unsigned c=Prints::rgb[s.paper][p];fputc(c>>16,out);fputc(c>>8,out);fputc(c,out);}
}
static void recordFlight(int expected){
 assert(Watch::panel.flight==expected&&Dex::walkPanel.received&&Dex::walkPanel.flight==expected);
 static FILE *f=fopen("handoff.rgb","wb");assert(f);
 unsigned restore=fakeMs;
 for(unsigned t=0;t<flightLength(expected);t+=40){fakeMs=Watch::panel.done+t;screen(f);}
 fakeMs=restore;fflush(f);
}
static void start(){
 packets.clear();Watch::open();Dex::wlStart(fakeMs);Watch::press(0,fakeMs);
 advance(900);assert(Watch::panel.page==Watch::MATCH&&Dex::walkPanel.stage==Dex::WL_CODE);
 assert(airWalk.code==Dex::airWalk.code);
}
static void pairUI(){click();Watch::press(0,fakeMs);advance(800);}
static void stop(){
 Watch::close();Dex::wlStop();packets.clear();assert(!radios&&!loops&&!airs);
}
int main(){
 using namespace FieldWalk;
 FILE *out=fopen("walk.rgb","wb");assert(out);
 Counter c;assert(!c.delta(65532,100));assert(c.delta(4,4100)==8);assert(!c.delta(0,5000));
 assert(!c.delta(60123,5600));assert(c.delta(60127,7500)==4);
 sample(imu,true);open();
 failInit=true;Dex::wlStart(fakeMs);press(0,fakeMs);assert(!radios&&!loops&&!airs);stop();failInit=false;
 start();advance(46000);assert(!radios&&!loops&&!airs);stop();
 start();screen(out);pairUI();assert(panel.page==CHOOSE);screen(out);press(0,fakeMs);advance(600);screen(out);
 assert(Dex::walkPanel.stage==Dex::WL_ASK&&!Dex::state.id);
 click();assert(panel.page==RESULT&&data.owner.id==123&&Dex::state.id==123);screen(out);recordFlight(FLY_OUT);
 advance(2600);assert(panel.page==OPTIONS&&panel.screenOff&&!panel.owns);
 FILE *modes=fopen("sleep.rgb","wb");assert(modes);screen(modes);
 press(1,fakeMs);screen(modes);press(0,fakeMs);assert(!data.sleepSteps());
 stop();data={};loaded=false;open();assert(!data.sleepSteps());
 standby(imu,true);assert(!imu.enabled);fakeMs+=60000;imu.steps=65;
 standby(imu,false);assert(imu.enabled&&!data.total);
 press(-1,fakeMs);assert(panel.page==OPTIONS&&!panel.screenOff);
 press(1,fakeMs);press(0,fakeMs);checkpoint(imu);data={};loaded=false;open();
 assert(data.sleepSteps()&&wlHasXP(&data.partner));screen(modes);
 {auto keep=data;FILE *frames=fopen("xp.rgb","wb");assert(frames);
  data.partner.species=80;strcpy(data.partner.name,"SLOWBRO");
  data.total=74;screen(frames);data.total=75;screen(frames);
  data.total=100000;screen(frames);data.partner.tag=0;assert(!wlHasXP(&data.partner));data.total=175;screen(frames);
  fclose(frames);data=keep;
 }fclose(modes);
 standby(imu,true);assert(imu.enabled);fakeMs+=50000;imu.steps+=50;
 standby(imu,false);assert(data.total==50);
 stop();
 fakeMs+=80000;imu.steps+=100;beforeReset(imu);imu.steps=0;sample(imu,true);assert(data.total==150);
 fakeMs+=18000;imu.steps=25;sample(imu,true);assert(data.total==175);
 data.partner.tag=0;assert(store(data));auto beforeRefresh=data;
 start();pairUI();assert(wlHasXP(&data.partner)&&data.total==beforeRefresh.total&&data.matches(beforeRefresh.owner)&&!data.pending.to&&!Dex::steps);
 stop();open();assert(data.away()&&data.total==175);stop();
 start();pairUI();press(1,fakeMs);advance(500);assert(panel.item.id==456);screen(out);
 press(0,fakeMs);advance(450);screen(out);assert(Dex::walkPanel.stage==Dex::WL_ASK&&Dex::steps==0);
 Dex::right=true;fakeMs+=100;Dex::wlFrame(fakeMs);Dex::right=false; // DEX commit, ACK lost
 assert(Dex::steps==175&&Dex::state.id==456&&data.owner.id==123&&!Dex::walkPanel.received);stop();
 data={};loaded=false;open();assert(data.pending.to==456);
 start();pairUI();assert(panel.page==OPTIONS&&data.owner.id==456&&data.total==0&&Dex::steps==175);stop();
 fakeMs+=5000;imu.steps+=8;sample(imu,true);start();pairUI();assert(panel.item.id==456);
 press(0,fakeMs);advance(400);Dex::failCommit=true;click();assert(Dex::steps==175&&Dex::state.id==456&&data.total==8);stop();
 Dex::failCommit=false;start();pairUI();assert(panel.item.id==456);press(0,fakeMs);advance(400);click();
 assert(Dex::steps==183&&data.owner.id==456&&data.owner.credited==8);stop();
 assert(!Dex::away&&!data.away()&&data.sleepSteps());
 data={};loaded=false;open();assert(!data.away());
 standby(imu,true);assert(imu.enabled);fakeMs+=30000;imu.steps+=33;standby(imu,false);
 assert(data.total==8);
 Dex::wlPreferred=123;start();pairUI();assert(panel.item.id==123&&!Dex::wlPreferred);
 press(0,fakeMs);advance(400);click();assert(Dex::away&&Dex::state.id==123);stop();
 start();pairUI();press(0,fakeMs);advance(400);assert(Dex::walkPanel.returning);
 click();assert(!Dex::away&&Dex::steps==183);recordFlight(FLY_IN);stop();
 start();pairUI();press(0,fakeMs);advance(400);click();assert(Dex::away);stop();
 start();pairUI();press(1,fakeMs);advance(500);press(0,fakeMs);advance(450);click();recordFlight(FLY_SWAP);advance(5100);assert(panel.page==OPTIONS&&panel.screenOff);stop();
 Dex::wlStart(fakeMs);advance(200);click();assert(Dex::walkPanel.stage==Dex::WL_RECALL&&Dex::away&&!radios);
 click();assert(!Dex::away&&Dex::walkPanel.stage==Dex::WL_HOME_OK);stop();
 WlBinding next{};uint32_t delta;
 assert(wlPlan(WlBinding{456,2,8},{456,456,2,7},&next,&delta)==WL_BAD);
 assert(wlPlan(WlBinding{456,2,8},{456,456,2,8},&next,&delta)==WL_REPEAT&&!delta);
 assert(wlPlan(WlBinding{456,2,8},{123,123,1,400},&next,&delta)==WL_BAD);
 assert(wlPlan(WlBinding{456,2,8},{456,0,2,400},&next,&delta)==WL_BAD);
 fclose(out);delete wlQueue;delete Dex::wlQueue;
 printf("PASS 6 UI frames, P-256/GCM handshake via simulated ESP-NOW, UI gates, counter wrap/reset, radio cleanup, timeout, ACK loss + power cycle, atomic failure, owner switch, replay. Message=%zu packet=%zu\n",sizeof(WlMsg),sizeof(WlPacket));
}
