#define main combined_main
#include "research_test.c"
#undef main
#include "main/walk_adapter.h"
static int apply(WlOffer o){
 WlBinding next;uint32_t delta;
 int rc=wlPlan(wlCurrent(),o,&next,&delta);
 if(rc==WL_UPDATE&&!wlCommit(next,o.id,delta))return WL_BAD;
 return rc;
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();WlEntry roster[25];assert(!wlRoster(roster)&&labEquip());
 assert(wlRoster(roster)==1&&roster[0].egg&&!roster[0].species);
 uint64_t id=roster[0].id;
 WlOffer start={0,id,0,0};
 assert(apply(start)==WL_UPDATE&&apply(start)==WL_REPEAT);
 assert(journalRead()&&colony.walking==id);
 WlOffer first={id,id,1,450};assert(apply(first)==WL_UPDATE&&book.heat==4);
 assert(apply(first)==WL_REPEAT&&book.heat==4);
 assert(apply((WlOffer){id,id,1,400})==WL_BAD);
 assert(apply((WlOffer){id,9876543,1,500})==WL_BAD&&book.heat==4);
 warm(2000);campAt(EGG);goBrief();hatch();labContinue();assert(colony.used==1);
 assert(lifeID(partner())==id&&partner()->steps==450&&book.heat<eggNeed());
 assert(labEquip());assert(wlRoster(roster)==2&&roster[0].id!=id&&roster[1].id==id);
 uint64_t next=roster[0].id;
 int heat=book.heat;assert(apply((WlOffer){id,next,1,700})==WL_UPDATE&&partner()->steps==450&&book.heat==heat);
 assert(journalRead()&&partner()->steps==450&&colony.walking==next);
 int loc=lastColony;idleGrowth(3540);assert(journalAppend()&&lastColony==loc);idleGrowth(60);assert(journalAppend()&&partner()->xp==1);
 assert(journalRead()&&needAge(partner(),0)==60);
 int b=partnerBonus();unsigned expected=21+bondXP(partner());partnerReward(0,20);assert(partner()->xp==expected&&partnerBonus()>=b);
 int z=nativeArea[partnerSpecies()];campAt(GARDEN);goBrief();garden.z=z;
 garden.depth=SEND;garden.action=1;gardenPress(true);assert(!partnerSpecies()&&reserveIndex(z,0)==1);
 garden.depth=RECALL;gardenPress(true);assert(atHome(z,0)->xp==expected&&lifeID(atHome(z,0))==id);
 garden.depth=CARE;garden.action=4;gardenPress(true);assert(lifeID(partner())==id);
 for(int i=0;i<50;i++){expected+=3+bondXP(partner());partnerReward(2,3);assert(journalAppend()&&journalRead());}
 assert(partner()->xp==expected);
 for(lifeFault=1;lifeFault<=2;lifeFault++){
  uint64_t old=colony.egg.steps;
  assert(apply((WlOffer){next,next,2,1000})==WL_BAD&&colony.egg.steps==old);
  assert(journalRead()&&colony.egg.steps==old);storageFault=false;
 }
 lifeFault=0;assert(apply((WlOffer){next,next,2,1000})==WL_UPDATE);
 lifeFlash[lastColony*CSTRIDE+128]^=1;assert(journalRead()&&!colony.egg.steps&&partner()->xp==expected);
 initTest();lifeFlash[1024]=0x42;assert(!journalAppend()&&lifeFlash[1024]==0x42);
 int shiny=0;
 for(int j=1;j<=128000;j++){Individual p=makeLife(25,j);shiny+=p.flags;assert(p.flags==makeLife(25,j).flags);}
 assert(shiny>850&&shiny<1150);
 printf("Transfer/hatch identity, replay, reserve, XP, 50 snapshots, fault recovery and %d shiny rolls in 128000 passed\n",shiny);
}
