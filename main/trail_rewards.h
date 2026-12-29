#pragma once
// Route assignment and advancement live only on the Dex. No additional
// packets, radio time or watch wakeups are required. Old trips use route 0.
#define WL_EXPEDITIONS 1
enum { ROUTES=6,TRAIL_REPORT=6,TRAIL_EXIT=7 };
static uint8_t trailChoice;

static const char *const trailName[]={"Woodland Trail","Coastal Walk","Mountain Pass","Ancient Ruins","Victory Road","Secret Island"};
static const char *const trailGift[]={"Fruit basket","Pearl + water egg","Evolution ore","Relic fragment","Rare Candy","Island guest"};
static const uint8_t trailScene[]={0,1,3,5,6,7};
static const uint8_t trailTypes[6][2]={{4,11},{2,14},{12,8},{13,10},{6,1},{9,15}};
static int trailCurrent(void){
 return extras.trail.log.active&&extras.trail.log.route<ROUTES&&extras.trail.log.trip==colony.trip?
        extras.trail.log.route:0;
}
static bool trailMatch(int route,int species){
 if(!species||species>1025)return false;
 const uint8_t *r=record(species);
 for(int k=3;k<=4;k++)for(int a=0;a<2;a++)if(r[k]==trailTypes[route][a])return true;
 return false;
}
// Only one inventory egg per credited trip. Extra milestones pay coins.
// Bonus eggs have their own serial range and never advance the lab shuffle.
static bool trailWaterEgg(uint32_t seed){
 if(!roomForGuest()||labCount()>=8||extras.trail.log.eggsIssued>=MAX_PARTNERS)return false;
 int pos=0;while(pos<8&&labEgg(pos)->serial)pos++;
 if(pos>=8||pos==eggStore.active)return false;
 for(int j=0;j<442;j++){
  int id=nurseryPool[(seed%442+j)%442];
  const uint8_t *r=record(id);
  if((r[3]!=2&&r[4]!=2)||!residentIndex(id)||relicSpecies(id))continue;
  eggStore.egg[pos]=makeLife(id,TRAIL_SPECIAL|++extras.trail.log.eggsIssued);
  eggStore.heat[pos]=0;eggStore.shell[pos]=17+seed%16;eggStore.boost[pos]=0;
  return true;
 }
 return false;
}
static int trailGuest(uint32_t seed){
 // Prefer a species the player has not collected yet. Deposit into PC so a
 // welcome never moves a seated resident or changes a concurrent walk.
 static const uint16_t island[]={131,133,142,147,246,349,371,374,443,447,570,636,704,782,885,996};
 if(!roomForGuest())return 0;
 int pick=0;
 for(int k=0;k<16;k++){
  int id=island[(seed+k)%16];if(!residentIndex(id)||relicSpecies(id)||nativeArea[id]>=8)continue;
  bool seen=false;for(int i=1;i<=colony.used;i++)if(colony.member[i].species==id){seen=true;break;}
  pick=id;if(!seen)break;
 }
 if(!pick)return 0;
 int slot=++colony.used;
 colony.member[slot]=makeLife(pick,0x80000000u|(unsigned)slot);return pick;
}
static void trailAward(int route,int slot,const Individual *before,unsigned delta,unsigned xp,unsigned heat){
 typeof(extras.trail.log) *log=&extras.trail.log;

 Individual *p=slot?&colony.member[slot]:&colony.egg;
 TrailReport *r=&log->report;
 *r=(TrailReport){.route=route,.species=p->species,.partnerSerial=p->serial,.steps=delta,.xp=xp,.heat=heat,.shiny=(uint8_t)(p->flags&1),.eggTrip=!slot};
 unsigned prior=slot?ribbonMask(slot):0;
 // p already has the additional steps. Rebuild just the one changed bit.
 if(before->steps<100000)prior&=~1u;
 uint64_t steps=(uint64_t)delta+log->meters[route];
 unsigned clears=steps/trailGoal[route];
 log->meters[route]=steps%trailGoal[route];
 if(clears){
  // Long walks can complete several circuits, but never farm unlimited items
  // by replaying or by failing an acknowledgement. Extra laps pay coins.
  r->clears=clears>255?255:clears;
  log->visits[route]=capi(log->visits[route]+clears,0,65535);
  unsigned coins=10*clears;
  unsigned roll=birthMix(book.seed^p->serial^birthMix(log->visits[route])^colony.trip);
  if(slot){
   extras.trail.badge[slot].routes|=1u<<route;
   r->perks=trailMatch(route,p->species)+adventurous(p);
   r->bond=capi(2+2*r->perks,0,255-p->bond);p->bond+=r->bond;
   coins+=r->perks*15;
  }
  switch(route){
  case 0:{
   unsigned n=3+r->perks;
   r->berry=capi((int)n,0,book.berry<99?99-book.berry:0);book.berry+=r->berry;coins+=10*(n-r->berry);
   break;
  }
  case 1:
   coins+=30; // pearl sold automatically
   if(trailWaterEgg(roll))r->egg=1;else coins+=50;
   break;
  case 2:
   if(log->stones<99){log->stones++;r->ore=1;}else coins+=50;
   break;
  case 3:
   r->shards=++log->fragments;
   if(log->fragments>=3){
    log->fragments=0;
    if(eggStore.uses<9){eggStore.uses++;r->uses=1;}else coins+=50;
   }
   break;
  case 4:
   r->candy=capi(99-progress.candy,0,2);progress.candy+=r->candy;coins+=50*(2-r->candy);
   break;
  case 5:
   r->guest=trailGuest(roll);
   if(!r->guest)coins+=500;
   break;
  }
  r->coins=coins>UINT32_MAX-book.coins?UINT32_MAX-book.coins:coins;book.coins+=r->coins;
 }
 if(slot)r->ribbons=ribbonMask(slot)&~prior;
}
// Bounded rollback for all optional reward writes. Never copy a whole roster
// onto the MCU stack. The only new member, if any, goes to the next PC slot.
typedef struct {
 typeof(extras.trail.log) log;
 TrailBadges badge;
 uint16_t slot,used,berry;
 uint8_t candy;
 uint32_t coins;
 EggStore eggs;
 Individual guest;
} TrailUndo;
static void trailRemember(TrailUndo *u,int slot){
 u->slot=slot;u->used=colony.used;u->log=extras.trail.log;u->badge=extras.trail.badge[slot];
 u->berry=book.berry;u->coins=book.coins;u->candy=progress.candy;u->eggs=eggStore;
 if(colony.used<MAX_PARTNERS)u->guest=colony.member[colony.used+1];
}
static void trailUndo(const TrailUndo *u){
 extras.trail.log=u->log;extras.trail.badge[u->slot]=u->badge;
 book.berry=u->berry;book.coins=u->coins;progress.candy=u->candy;eggStore=u->eggs;
 if(colony.used!=u->used&&u->used<MAX_PARTNERS)colony.member[u->used+1]=u->guest;
 colony.used=u->used;
}
