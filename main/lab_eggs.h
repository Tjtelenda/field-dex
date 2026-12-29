#pragma once
// The chosen egg remains in colony.egg and book.heat for existing journals
// and Walk Sync. Its matching inventory entry holds only the boost bit.
static Individual *labEgg(int slot){
 return slot==eggStore.active?&colony.egg:&eggStore.egg[slot];
}
static int labHeat(int slot){return slot==eggStore.active?book.heat:eggStore.heat[slot];}
static int labShell(int slot){return slot==eggStore.active?book.egg:eggStore.shell[slot];}
// Keep the existing species ordering, stretched to a 6–18 hour passive window.
static int labNeed(int id){return capi(216+incubationMinutes(id)*12/5,360,1080);}
static int eggNeed(void){return labNeed(colony.egg.species?colony.egg.species:eggSpecies(book.hatches));}
static int labCount(void){
 int n=0;for(int i=0;i<8;i++)n+=labEgg(i)->serial!=0;
 return n;
}
static int labShellRoll(void){
 int k=dice(100);return 1+dice(16)+16*(k<53?0:k<84?1:k<97?2:3);
}
static void labInitialize(bool migrating){
 nextIdentity();
 if(!eggStore.nextSerial){
  int prior=incubationMinutes(colony.egg.species);
  book.heat=capi((int)book.heat*eggNeed()/prior,0,eggNeed());
  eggStore.active=0;eggStore.uses=3;
  eggStore.ordinal=book.hatches+1;
  eggStore.nextSerial=colony.egg.serial+1;
  // Preserve an already linked egg without charging an incubator use.
  if(colony.walking==lifeID(&colony.egg))eggStore.boost[0]=2;
  if(migrating)pending=true;
 }
}
static int incubatorRate(void){return progress.prestige>=2?4:3;}
static bool eggBoosted(void){return eggStore.boost[eggStore.active]!=0;}
static bool eggCanWalk(void){return eggBoosted()&&book.heat<eggNeed();}
static bool labEquip(void){
 if(!eggStore.uses||eggBoosted()||wlAway(&colony.egg)||book.heat>=eggNeed())return false;
 eggStore.boost[eggStore.active]=1;eggStore.uses--;pending=true;return true;
}
static void warm(int amount){
 if(book.egg)book.heat=capi(book.heat+amount,0,eggNeed());
}
static void labPassive(int minutes){
 for(int i=0;i<8;i++){
  Individual *p=labEgg(i);if(!p->serial)continue;
  int amount=minutes*(eggStore.boost[i]==1?incubatorRate():1);
  if(i==eggStore.active)warm(amount+(wlAway(p)?minutes:0));
  else eggStore.heat[i]=capi(eggStore.heat[i]+amount,0,labNeed(p->species));
 }
}
static bool labActivate(int slot){
 if((unsigned)slot>=8||!labEgg(slot)->serial||wlAway(&colony.egg))return false;
 int old=eggStore.active;
 if(old==slot)return true;
 eggStore.egg[old]=colony.egg;eggStore.heat[old]=book.heat;eggStore.shell[old]=book.egg;
 colony.egg=eggStore.egg[slot];book.heat=eggStore.heat[slot];book.egg=eggStore.shell[slot];
 eggStore.egg[slot]=(Individual){0};eggStore.heat[slot]=eggStore.shell[slot]=0;
 eggStore.active=slot;pending=true;return true;
}
static void labGenerate(int i){
 Individual egg=makeLife(eggSpecies(eggStore.ordinal++),eggStore.nextSerial++);
 if(i==eggStore.active){colony.egg=egg;book.egg=labShellRoll();book.heat=0;}
 else{eggStore.egg[i]=egg;eggStore.shell[i]=labShellRoll();eggStore.heat[i]=0;}
 eggStore.boost[i]=0;pending=true;
}
static bool labFindEgg(void){
 if(colony.used+labCount()+unclaimedGuests()>=MAX_PARTNERS)return false;
 for(int i=0;i<8;i++)if(!labEgg(i)->serial){labGenerate(i);return true;}
 return false;
}
static void labAfterHatch(void){
 int old=eggStore.active;
 colony.egg=(Individual){0};book.egg=book.heat=0;eggStore.boost[old]=0;
 for(int i=1;i<8;i++){
  int slot=(i+old)%8;
  if(labEgg(slot)->serial){labActivate(slot);return;}
 }
 labGenerate(old);
}
// A generation position is earned once the corresponding egg is no longer
// waiting in the tray. Later evolutions never hide an earned hatch entry.
static bool labDiscovered(unsigned ordinal){
 if(ordinal<442&&(extras.trail.log.discovered[ordinal/8]&(1u<<(ordinal%8))))return true;
 if(!eggStore.nextSerial)return ordinal<book.hatches;
 if(ordinal>=eggStore.ordinal)return false;
 for(int k=0;k<8;k++)if(labEgg(k)->serial==ordinal+1)return false;
 return true;
}
static void labAward(int activity){
 // Separate stable roll: a reload of the same award cannot reroll the prize.
 unsigned roll=birthMix(book.seed^birthMix(book.wins[activity]+1)^((activity+1)*0x9e3779b9u))%1000;
 if(roll<25&&eggStore.uses<=6){
  eggStore.uses+=3;tr.labPrize=2;pending=true;
 }else if(roll>=25&&roll<105&&labFindEgg())tr.labPrize=1;
}
