#define main baseline_main
#include "../research_test.c"
#undef main
#include "../main/walk_adapter.h"
// Exercise the actual walk screens and packet handlers. Only radio I/O is stubbed.
#define WL_LOCAL_TEST
enum {WL_GET=1,WL_PAGE,WL_OFFER,WL_REVIEW,WL_DONE,WL_REFUSE,WL_RECEIVED};
typedef struct { WlOffer offer;WlEntry item;WlBinding binding;uint8_t action,page,count;} WlMsg;
static struct {bool air,keyed,confirmed;uint32_t code;} airWalk;
static int lastAction;
static void wlSend(WlMsg *m){lastAction=m->action;}
static bool wlPoll(uint32_t ms,WlMsg *m){return false;}
static void wlRadioOff(void){memset(&airWalk,0,sizeof airWalk);}
static bool wlRadioOn(int role,uint32_t ms){assert(!airWalk.air);airWalk.air=true;return true;}
#include "aipi.h"
static FILE *pics;
static void snap(void){if(pics)assert(fwrite(display,1,sizeof display,pics)==sizeof display);}
static uint32_t t0=1000;
static bool tap(bool right){
 leftHeld=rightHeld=false;assert(wlFrame(t0+=120));
 leftHeld=!right;rightHeld=right;
 bool stay=wlFrame(t0+=110);
 leftHeld=rightHeld=false;return stay;
}
static void depart(int route){
 assert(!wlTraining());trailChoice=route;
 assert(wlCommit(wlCurrent(),colony.walking,0)&&wlTraining()&&trailCurrent()==route);
}
static void trailBank(unsigned delta){
 WlBinding target=wlCurrent();target.credited+=delta;
 assert(wlCommit(target,target.id,delta)&&!wlTraining()&&trailValid());
 assert(journalRead()&&trailValid()&&!wlTraining()&&extras.trail.log.report.steps==delta);
}
int main(int argc,char **argv){
 if(argc==2){pics=fopen(argv[1],"wb");assert(pics);}
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();assert(arrive(nativeArea[25],25));colony.selected=1;
 Individual *p=partner();uint64_t id=lifeID(p);
 wlPreferred=id;assert(wlStart(t0)&&wlFrame(t0+=120));
 for(int k=0;k<6;k++){
  assert(walkPanel.stage==WL_ROUTES&&trailChoice==k&&!airWalk.air);snap();assert(tap(false));
 }
 assert(trailChoice==TRAIL_EXIT&&!tap(true)&&!airWalk.air);
 assert(wlStart(t0)&&!wlFrame(t0+=60001)&&!airWalk.air);
 assert(wlCommit((WlBinding){id,1,0},0,0));
 // A pre-expedition active binding has no route marker.
 memset(&extras.trail,0,sizeof extras.trail);
 assert(journalAppend()&&journalRead()&&wlTraining()&&trailCurrent()==0);
 trailBank(1999);assert(extras.trail.log.meters[0]==1999&&!extras.trail.log.report.clears);
 depart(0);
 assert(wlStart(t0)&&tap(true)&&airWalk.air);
 airWalk.keyed=true;assert(tap(true)&&airWalk.confirmed);
 WlMsg offer={.action=WL_OFFER,.offer={id,id,1,2000}};
 wlPacket(&offer,t0);assert(lastAction==WL_REVIEW&&tap(true)&&lastAction==WL_DONE);
 unsigned coins=book.coins;wlPacket(&offer,t0);
 assert(lastAction==WL_DONE&&coins==book.coins&&extras.trail.log.visits[0]==1);
 assert(tap(true)&&airWalk.air&&walkPanel.stage==WL_SAVED);
 wlPacket(&(WlMsg){.action=WL_RECEIVED},t0);
 assert(!airWalk.air&&wlFrame(t0+=100)&&wlFrame(t0+=5000)&&walkPanel.stage==WL_REPORT);
 snap();assert(tap(false)&&walkPanel.reportPage);snap();assert(!tap(true));
 assert(wlStart(t0));for(int k=0;k<6;k++)assert(tap(false));
 assert(trailChoice==TRAIL_REPORT&&tap(true)&&walkPanel.stage==WL_REPORT&&!airWalk.air&&!tap(true));
 depart(1);
 uint16_t ordinary=eggStore.ordinal;
 WlBinding b=wlCurrent();b.credited+=4000;
 lifeFault=7;assert(!wlCommit(b,id,4000));lifeFault=0;storageFault=false;
 assert(!extras.trail.log.eggsIssued&&wlTraining()&&book.coins==coins&&p->steps==2000);
 assert(journalRead()&&wlTraining()&&trailCurrent()==1);
 trailBank(4000);assert(extras.trail.log.report.egg&&eggStore.ordinal==ordinary);
 int ix=0;while(ix<8&&(labEgg(ix)->serial&0xffff0000u)!=TRAIL_SPECIAL)ix++;
 assert(ix<8&&labActivate(ix)&&trailValid());
 int eggid=colony.egg.species;book.heat=eggNeed();hatch();
 assert(pendingHatch&&trailHatched()==0&&extras.trail.log.bonusHatched==1&&trailValid());
 for(int i=0;i<442;i++)if(eggSpecies(i)==eggid)assert(labDiscovered(i));
 labReturn();assert(journalAppend()&&journalRead()&&trailValid());
 depart(2);trailBank(6000);assert(extras.trail.log.stones==1);
 int uses=eggStore.uses;
 for(int k=0;k<3;k++){depart(3);trailBank(10000);}
 assert(!extras.trail.log.fragments&&eggStore.uses==uses+1);
 int candy=progress.candy;depart(4);trailBank(20000);assert(progress.candy==candy+2);
 depart(5);trailBank(49999);assert(extras.trail.log.meters[5]==49999);
 depart(5);b=wlCurrent();b.credited++;
 unsigned used=colony.used;
 lifeFault=7;assert(!wlCommit(b,id,1));lifeFault=0;storageFault=false;
 assert(used==colony.used&&extras.trail.log.meters[5]==49999&&wlTraining());
 trailBank(1);assert(colony.used==used+1&&storedInPC(&colony.member[colony.used]));
 assert((ribbonMask(1)&17)==17&&extras.trail.log.report.guest);
 walkPanel.reportPage=1;trailReportDraw(33);snap();
 for(int i=0;i<6;i++)partnerReward(i,1);
 for(int i=0;i<49;i++)partnerReward(FISH,1);
 p->bond=255;assert(ribbonMask(1)==55);
 memset(progress.board,8,sizeof progress.board);tr.sel=6;tr.stage=1;boardInput(true);assert(ribbonMask(1)==63);
 inspectDraw(1,inspectPages(p)-2);snap();
 assert(journalAppend()&&journalRead()&&ribbonMask(1)==63&&ribbonMask(2)==0);
 depart(4);assert(wlRecall()&&!extras.trail.log.active);
 unsigned visits=extras.trail.log.visits[4];b=wlCurrent();b.credited+=20000;trailChoice=2;
 assert(wlCommit(b,id,20000)&&wlTraining()&&extras.trail.log.visits[4]==visits);
 nextIdentity();assert(labEquip());uint64_t egg=lifeID(&colony.egg);
 trailChoice=1;assert(wlCommit((WlBinding){egg,2,0},id,6000)&&trailCurrent()==1&&extras.trail.log.stones==2);
 trailBank(4000);assert(extras.trail.log.report.eggTrip&&extras.trail.log.report.heat==40);
 extras.trail.log.report.route=6;assert(!trailValid());extras.trail.log.report.route=1;
 extras.trail.log.eggsIssued=0;assert(!trailValid());
 assert(journalRead()&&trailValid());
 while(labCount()<8)assert(labFindEgg());
 assert(!trailWaterEgg(42));assert(trailValid());
 int water=0;for(int i=0;i<8;i++)if((labEgg(i)->serial&0xffff0000u)==TRAIL_SPECIAL)water=i;
 uint16_t valid=labEgg(water)->species;labEgg(water)->species=25;
 assert(!trailValid());labEgg(water)->species=valid;assert(trailValid());
 assert(evolutionPrice((Rule){.price=125})==75);
 assert(!evolutionPrice((Rule){.price=125,.item="leaf stone"}));
 if(pics)fclose(pics);
 printf("PASS %zu-byte trail data, six routes, radio-off selection, ACK replay, report, egg, PC, faults, ribbons, swaps and legacy binding\n",sizeof(TrailData));
}
