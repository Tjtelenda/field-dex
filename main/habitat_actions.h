#pragma once
// An encounter is an invitation, not an idle reward. All five signs recur,
// one per area per rotation. The claim follows the save across resets.
enum { SIGN_RUSTLE,SIGN_TRACKS,SIGN_GLINT,SIGN_GUEST,SIGN_SHADE };
static int habitatEvent(int z){
 unsigned turn=book.tides/12;
 if((unsigned)z>=8||book.tides%12<5||book.tides%12>7||palGet(PAL_END)==turn+1)return 0;
 if(((turn*5+turn/8+book.seed)&7)!=(unsigned)z)return 0;
 return 1+(turn/8+z+(book.seed>>8))%5;
}
static int palVisitor(int z){
 int start=birthMix(book.seed^(book.tides/12))%988;
 int fallback=guestOf(z);
 for(int i=0;i<988;i++){
  int id=residents[1+(start+i)%988];
  if(nativeArea[id]!=z||relicSpecies(id))continue;
  fallback=id;
  bool seen=false;for(int k=0;k<3;k++)if(resident(z,k)==id)seen=true;
  if(!seen)return id;
 }
 return fallback;
}
static void exploreSign(void){
 int sign=habitatEvent(garden.z);if(!sign)return;
 garden.depth=ENCOUNTER;garden.branch=sign-1;garden.tour=false;
 garden.turn=book.tides/12+1;garden.find=palVisitor(garden.z);garden.status=0;
}
static void explorePress(bool yes){
 int z=garden.z,sign=garden.branch;
 if(!yes||garden.status){garden.depth=VISIT;garden.focus=0;return;}
 // A sign already under examination can be resolved after its window closes.
 if(storageFault||!garden.turn||palGet(PAL_END)>=garden.turn){garden.status=-1;return;}
 if(sign==SIGN_GUEST||sign==SIGN_SHADE){
  int slot=recruitResident(garden.find);
  if(!slot){garden.status=-2;return;}
  garden.status=storedInPC(&colony.member[slot])?3:2;
  markSpecies(garden.find);
 }else{
  int coins=sign==SIGN_TRACKS?15:30;
  for(int k=0;k<3;k++)if(colony.home[z][k]&&!wlAwaySlot(z,k)&&natureOf(atHome(z,k))==PAL_CURIOUS){coins+=5;break;}
  if(sign==SIGN_RUSTLE&&book.berry<=96){book.berry+=3;garden.status=4;}
  else{
   if(book.coins>UINT32_MAX-(unsigned)coins){garden.status=-3;return;}
   book.coins+=coins;garden.status=1;garden.find=coins;
  }
 }
 palPut(PAL_END,garden.turn);pending=true;
}
// Five personal discoveries. A ripe berry can be seasoned in the kitchen.
// No new currency and no social points for an already full meter.
static void palPress(bool yes){
 int z=garden.z,k=garden.focus,index=colony.home[z][k];
 if(!index||wlAwaySlot(z,k)){garden.depth=VISIT;return;}
 Individual *p=atHome(z,k);
 if(garden.depth==TASTING){
  if(!yes){garden.flavor=(garden.flavor+1)%6;return;}
  if(garden.flavor==5){garden.depth=PERSONALITY;return;}
  if(!book.berry||storageFault)return;
  bool full=4u*needAge(p,0)<lifeTable[p->species][2];
  bool favorite=garden.flavor==palFood(p);
  if(favorite)palLearn(index,PAL_FOOD);
  if(favorite&&!full)palBond(p,natureOf(p)==PAL_HUNGRY?3:2);
  if(desire(z,k)==0)attention[z][k]=0;
  bool wasRaised=raised(p);
  --book.berry;carePartner(z,k,0);
  if(!wasRaised&&raised(p)){garden.depth=GRADUATE;gardenCall(k,false);return;}
  garden.status=favorite?1:2;garden.flash=55;
  garden.depth=PERSONALITY;garden.branch=0;gardenCall(k,false);return;
 }
 if(!yes){garden.branch=(garden.branch+1)%3;return;}
 if(garden.branch==0){
  garden.depth=TASTING;garden.flavor=palSeen(index,PAL_FOOD)?palFood(p):0;
 }else{garden.depth=CARE;garden.action=9;}
}
