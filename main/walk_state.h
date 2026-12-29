#pragma once
#include "egg_store.h"
// Keep the slot, birth serial and trip ledger even when training is suspended.
// Old journals have reserved=0 and an active binding, so continue that trip.
enum { WL_HOME=1 };
static uint64_t wlPreferred;
static inline bool wlTraining(void){return colony.walking&&!(colony.reserved&WL_HOME);}
static inline bool wlAway(const Individual *p){return wlTraining()&&lifeID(p)==colony.walking;}
static inline bool wlAwaySlot(int z,int k){
 return (unsigned)z<8&&(unsigned)k<3&&wlAway(atHome(z,k));
}
// Previously zeroed Book padding. Keep fractional minutes in the small
// journal until a transaction settles the trip. Never rewrite the roster per tick.
static unsigned tripMinutes(void){return (unsigned)book.pad[0]+256u*book.pad[1];}
static void tripSet(unsigned mins){
 if(mins>65535)mins=65535;
 book.pad[0]=mins&255;book.pad[1]=mins>>8;
}
static unsigned tripXP(void){return wlTraining()&&!wlAway(&colony.egg)?tripMinutes()/40:0;}
static inline bool wlTrain(int z,int k){
 if((unsigned)z>=8||(unsigned)k>=3)return false;
 Individual *p=atHome(z,k);
 if(!p->serial||!p->species||wlAway(p))return false;
 wlPreferred=lifeID(p);walkRequested=true;return true;
}
