#define main baseline_main
#include "../research_test.c"
#undef main
#include "../main/walk_adapter.h"
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();warm(2000);campAt(EGG);goBrief();hatch();labContinue();assert(colony.used==1);
 Individual *p=partner();int z=nativeArea[p->species];
 assert(!wlTrain(-1,0)&&!wlTrain(8,0)&&!wlTrain(z,3)&&!wlTrain(z,1));
 assert(wlTrain(z,0)&&wlPreferred==lifeID(p)&&walkRequested);
 uint64_t id=lifeID(p);uint16_t slot=colony.selected;
 assert(wlCommit((WlBinding){id,1,0},0,0)&&journalRead()&&wlAwaySlot(z,0));
 assert(!partnerSpecies()&&!wlTrain(z,0));
 uint32_t xp=p->xp;int age=p->age[0];partnerReward(1,40);cyclePartner();
 book.tides+=100;settleCare();assert(p->xp==xp&&p->age[0]==age&&slot==colony.selected);
 lifeFault=1;assert(!wlRecall()&&wlTraining());lifeFault=0;storageFault=false;
 assert(wlRecall()&&!wlTraining()&&journalRead()&&p==partner());
 assert(wlCommit((WlBinding){id,1,300},id,300)&&wlTraining()&&!p->steps);
 lifeFault=1;assert(!wlCommit((WlBinding){id,1,800},id,500)&&!p->steps&&p->xp==xp&&wlTraining());lifeFault=0;storageFault=false;
 assert(wlCommit((WlBinding){id,1,800},id,500)&&!wlTraining()&&p->steps==500);
 assert(journalRead()&&slot==colony.selected&&p->steps==500&&p->xp==xp+5);
 assert(wlCommit((WlBinding){id,1,800},id,0)&&wlTraining());
 nextIdentity();assert(labEquip());uint64_t egg=lifeID(&colony.egg);
 assert(wlCommit((WlBinding){egg,2,0},id,70)&&wlAway(&colony.egg)&&p->steps==570&&p->xp==xp+5);
 assert(!hatchResident(colony.egg.species));
 assert(wlCommit((WlBinding){egg,2,200},egg,200)&&!wlAway(&colony.egg)&&colony.egg.steps==200&&!colony.egg.xp);
 puts("PASS train, game/age guards, recall rollback, journal, ignored home steps, retrain, swap and hatch guard");
}
