#pragma once
#include "walk_state.h"
#include "trail_rewards.h"
static bool wlRecall(void);
#ifdef ESP_PLATFORM
#include "../walklink/link.h"
#else
#include "../walklink/model.h"
#endif
static unsigned wlRoster(WlEntry out[25]){
 nextIdentity();
 unsigned n=0;
 for(int i=-1;i<24;i++){
  Individual *p=i<0?&colony.egg:atHome(i/3,i%3);
  if(!p->serial||(i<0&&!eggCanWalk()&&!wlAway(p)))continue;
  out[n]=(WlEntry){.id=lifeID(p),.species=i<0?0:p->species,.egg=i<0,.shiny=i>=0&&(p->flags&1)};
  if(i>=0&&lifeUnit(p)<=255){
   WlEntry *e=out+n;
   e->tag=0xd7;e->level=lifeLevel(p);e->unit=lifeUnit(p);
   e->progress=p->xp%e->unit;e->carry=p->steps%100;
   e->cap=raised(p)?e->level:fullyEvolved(p)?RAISE_LEVEL:100;
   if(e->level>e->cap)e->cap=e->level;
  }
  const char *label=i<0?"Egg":nickname(colony.home[i/3][i%3]);
  snprintf(out[n].name,sizeof out[n].name,"%.13s",*label?label:species_name(p->species));n++;
 }
 return n;
}
static WlBinding wlCurrent(void){
 return (WlBinding){colony.walking,colony.trip,colony.credited};
}
static bool wlCommit(WlBinding next,uint64_t oldId,uint32_t delta){
 if(storageFault||oldId!=colony.walking||!next.id||!next.trip)return false;
 if(next.id==oldId){
  if(next.trip!=colony.trip||next.credited<colony.credited||next.credited-colony.credited!=delta)return false;
 }else if(next.trip!=colony.trip+1||next.credited||(!oldId&&delta))return false;
 bool found=lifeID(&colony.egg)==next.id&&(eggCanWalk()||wlAway(&colony.egg));
 Individual *old=oldId&&oldId==lifeID(&colony.egg)?&colony.egg:NULL;
 for(int j=0;j<8;j++)if(oldId&&!wlTraining()&&lifeID(&eggStore.egg[j])==oldId)old=&eggStore.egg[j];
 for(int j=0;j<24;j++)if(lifeID(atHome(j/3,j%3))==next.id)found=true;
 for(int j=1;j<=colony.used;j++)if(oldId&&lifeID(&colony.member[j])==oldId)old=&colony.member[j];
 if(!found||(oldId&&!old))return false;
 // The watch still counts while home. Advance its high-water mark but never award these steps.
 bool training=wlTraining(),returning=training&&next.id==oldId;
 int slot=training&&old&&old!=&colony.egg?(int)(old-colony.member):0;
 int activeRoute=trailCurrent();
 TrailUndo undo;trailRemember(&undo,slot);
 if(!wlTraining())delta=0;
 if(old&&UINT64_MAX-old->steps<delta)return false;
 unsigned minutes=tripMinutes(),bonus=tripXP();tripSet(0);
 settleCare();uint16_t flags=colony.reserved;
 if(returning)colony.reserved|=WL_HOME;else colony.reserved&=~WL_HOME;
 WlBinding previous=wlCurrent();uint16_t heat=book.heat;
 Individual backup={0};
 if(old){
  backup=*old;
  uint64_t start=old->steps;old->steps+=delta;
  if(old==&colony.egg){
   unsigned cap=eggNeed()/3;
   uint64_t a=start/100,b=old->steps/100;
   warm((int)(b>cap?cap:b)-(int)(a>cap?cap:a));
  }
 }
 colony.walking=next.id;colony.trip=next.trip;colony.credited=next.credited;
 // Reconcile only a resident's accepted delta on return or swap. Egg
 // heat, ignored home steps and replayed packets never generate XP.
 if(old&&old!=&colony.egg&&(bonus||delta))awardXP(old,bonus+(unsigned)(old->steps/100-backup.steps/100));
 if(training&&old)trailAward(activeRoute,slot,&backup,delta,old->xp-backup.xp,book.heat>=heat?book.heat-heat:0);
 extras.trail.log.active=!returning;
 if(!returning){extras.trail.log.trip=next.trip;extras.trail.log.route=trailChoice<ROUTES?trailChoice:0;}
 if(journalAppend()){pending=false;return true;}
 trailUndo(&undo);
 colony.walking=previous.id;colony.trip=previous.trip;colony.credited=previous.credited;
 colony.reserved=flags;tripSet(minutes);
 if(old)*old=backup;
 book.heat=heat;storageFault=true;return false;
}

// Emergency recall preserves the binding for a safe future resync.
static bool wlRecall(void){
 if(storageFault||!wlTraining())return false;
 unsigned minutes=tripMinutes(),bonus=tripXP();
 Individual *old=NULL,backup={0};
 if(bonus)for(int i=1;i<=colony.used;i++)if(wlAway(&colony.member[i])){old=&colony.member[i];break;}
 settleCare();colony.reserved|=WL_HOME;tripSet(0);
 unsigned active=extras.trail.log.active;extras.trail.log.active=0;
 if(old){backup=*old;awardXP(old,bonus);}
 if(journalAppend()){pending=false;return true;}
 if(old)*old=backup;
 extras.trail.log.active=active;tripSet(minutes);colony.reserved&=~WL_HOME;storageFault=true;return false;
}
