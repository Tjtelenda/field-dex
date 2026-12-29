#define main baseline_main
#include "../research_test.c"
#undef main
#include "../main/walk_adapter.h"
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();assert(arrive(nativeArea[25],25));colony.selected=1;
 Individual *p=partner();uint64_t id=lifeID(p);
 assert(wlCommit((WlBinding){id,1,0},0,0));
 idleGrowth(39*60);assert(!tripXP());idleGrowth(60);assert(tripXP()==1);
 idleGrowth(440*60);assert(tripXP()==12&&!p->xp);
 assert(journalAppend()&&journalRead()&&tripXP()==12);
 lifeFault=1;assert(!wlCommit((WlBinding){id,1,6030},id,6030)&&tripXP()==12&&!p->xp&&!p->steps);lifeFault=0;storageFault=false;
 assert(wlCommit((WlBinding){id,1,6030},id,6030)&&p->xp==72&&!wlTraining()&&!tripMinutes());
 assert(journalRead()&&p->xp==72);
 WlEntry items[25];int n=wlRoster(items),seen=0;
 for(int i=0;i<n;i++)if(items[i].id==id){
  assert(wlHasXP(&items[i])&&items[i].level==lifeLevel(p)&&items[i].unit==lifeUnit(p)&&items[i].progress==72%lifeUnit(p)&&items[i].carry==30);
  seen++;
 }
 assert(seen==1);
 assert(wlCommit((WlBinding){id,1,6030},id,0));idleGrowth(80*60);
 lifeFault=1;assert(!wlRecall()&&wlTraining()&&tripXP()==2&&p->xp==72);lifeFault=0;storageFault=false;
 assert(wlRecall()&&p->xp==74&&journalRead()&&!tripXP());
 assert(wlCommit((WlBinding){id,1,6030},id,0));idleGrowth(40*60);
 book.heat=0;nextIdentity();assert(labEquip());uint64_t egg=lifeID(&colony.egg);
 assert(wlCommit((WlBinding){egg,2,0},id,0)&&p->xp==75);
 idleGrowth(60*10);assert(book.heat==40&&!tripXP());
 assert(wlCommit((WlBinding){egg,2,300},egg,300)&&book.heat==43&&!tripXP());
 idleGrowth(60);assert(book.heat==46);
 puts("PASS 8h travel with steps, zero steps, save failure, reload, recall, swap, incubator boost and return");
}
