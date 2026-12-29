#pragma once
// Id = (save seed, birth serial). 0 denotes no selection. Location is separate.
typedef struct {
 uint64_t steps;
 uint32_t serial,xp,born;
 uint16_t species,age[3];
 uint8_t bond,flags;
 uint16_t games;
} Individual;
enum { MAX_PARTNERS=960 };
typedef struct {
 uint64_t walking;
 uint32_t trip,credited,careAt;
 uint16_t home[8][3],selected,last,used;
 uint16_t reserved;
 Individual egg,member[MAX_PARTNERS+1];
} Colony;
_Static_assert(sizeof(Colony)<=32736,"companion snapshot");
#ifdef ESP_PLATFORM
static Colony *colonyMemory;
#define colony (*colonyMemory)
#else
static Colony colony;
#endif
static bool walkRequested;
static uint32_t birthMix(uint32_t x){
 x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);
}
static uint64_t lifeID(const Individual *p){return p->serial?((uint64_t)book.seed<<32)|p->serial:0;}
static Individual *atHome(int z,int k){return &colony.member[colony.home[z][k]];}
#include "walk_state.h"
// Colony membership is by slot. Two identical species are not interchangeable.
// An egg, an unused slot or a caller's scratch copy is not a stored resident.
static bool storedInPC(const Individual *p){
 if(!p||!p->serial||!p->species)return false;
 uintptr_t d=(uintptr_t)p-(uintptr_t)colony.member;
 if(!d||d%sizeof *p||d/sizeof *p>colony.used)return false;
 for(int z=0;z<8;z++)for(int k=0;k<3;k++)
  if(colony.home[z][k]==d/sizeof *p)return false;
 return true;
}
static const char *memberName(int slot){
 const char *name=nickname(slot);return *name?name:species_name(colony.member[slot].species);
}
static Individual *partner(void){Individual *p=&colony.member[colony.selected];return (wlAway(p)||storedInPC(p))?&colony.member[0]:p;}
static int partnerSpecies(void){return partner()->species;}
static bool partnerShiny(void){return (partner()->flags&1)!=0;}
static bool hatchedShiny(void){return (colony.member[colony.last].flags&1)!=0;}
// Age from the clock stored in the small log. Idle minutes do not rewrite a resident block.
static int needAge(const Individual *p,int k){
 uint32_t elapsed=(wlAway(p)||storedInPC(p))?0:book.tides-colony.careAt;
 return elapsed>65535?65535:capi(p->age[k]+(int)elapsed,0,65535);
}
static void settleCare(void){
 if(colony.careAt==book.tides)return;
 for(int z=0;z<8;z++)for(int k=0;k<3;k++)if(colony.home[z][k]){
  Individual *p=atHome(z,k);if(wlAway(p))continue;
  for(int j=0;j<3;j++)p->age[j]=needAge(p,j);
 }
 colony.careAt=book.tides;
}
#include "life_tables.h"
#include "raised.h"
#include "social.h"
#include "trail_badges.h"
static int partnerBonus(void){
 Individual *p=partner();if(!p->species)return 0;
 int b=p->bond/32;for(int k=0;k<3;k++)b+=needAge(p,k)<90;
 return b;
}
static void partnerReward(int mode,int xp){
 Individual *p=partner();if(!p->species||mode<0||mode>5||xp<1)return;
 socialGame(p,mode);trailGame(colony.selected,mode);
 if(p->games<65535)p->games++;
 awardXP(p,(unsigned)xp+bondXP(p));
 if(p->bond<255)p->bond++;
 settleCare();creditCare(p,1);p->age[1]=0;checkRaised(p);pending=true;
}
static void cyclePartner(void){
 int start=0;
 for(int i=0;i<24;i++)if(colony.selected&&colony.home[i/3][i%3]==colony.selected)start=i+1;
 for(int i=start;i<start+24;i++){
  int a=i%24;uint16_t choice=colony.home[a/3][a%3];
  if(choice&&!wlAwaySlot(a/3,a%3)){colony.selected=choice;pending=true;return;}
 }
}
static int incubationMinutes(int id){return lifeTable[id][0]?lifeTable[id][0]:90;}
static Individual makeLife(int species,uint32_t serial){
 uint32_t roll=birthMix(book.seed^birthMix(serial));
 return (Individual){.serial=serial,.species=species,.born=book.tides,.bond=lifeTable[species][1],.flags=(roll%128u==0)};
}
static void nextIdentity(void){
 if(!colony.egg.serial)colony.egg=makeLife(eggSpecies(book.hatches),book.hatches+1);
}
static bool seatMember(int z,int index){
 if(z<0||z>7||index<=0||index>colony.used||homeIndex[z][2])return false;
 if(((colony.member[index].flags&224)==32||(colony.member[index].flags&224)==96)||!storedInPC(&colony.member[index])||wlAway(&colony.member[index]))return false;
 int id=colony.member[index].species,code=residentIndex(id);
 if(!code||nativeArea[id]!=z)return false;
 settleCare();
 for(int k=2;k;k--){
  homeIndex[z][k]=homeIndex[z][k-1];attention[z][k]=attention[z][k-1];
  colony.home[z][k]=colony.home[z][k-1];
 }
 homeIndex[z][0]=code;attention[z][0]=0;colony.home[z][0]=index;
 checkRaised(&colony.member[index]);return true;
}
static inline bool hatchResident(int id){
 nextIdentity();
 if(wlAway(&colony.egg)||colony.egg.species!=id||!residentIndex(id)||homeIndex[nativeArea[id]][2]||colony.used>=MAX_PARTNERS)return false;
 int slot=++colony.used;
 colony.member[slot]=colony.egg;colony.member[slot].born=book.tides;
 colony.last=slot;colony.egg=(Individual){0};
 if(!colony.selected)colony.selected=slot;
 return seatMember(nativeArea[id],slot);
}
static void decorBond(Individual *p,int z,int events);
static void partnerTime(int minutes){
 if(minutes<=0)return;
 if(book.tides-colony.careAt>65535)settleCare();
 // One point at each hourly milestone if all needs still meet 50%.
 // Count boundaries only until the earliest need drops below half. This
 // produces the same result for one long sleep and many short clock ticks.
 for(int z=0;z<8;z++)for(int k=0;k<3;k++)if(colony.home[z][k]){
  Individual *p=atHome(z,k);if(wlAway(p)||raised(p))continue;
  unsigned phase=(book.tides-p->born)%60;
  if(phase+(unsigned)minutes<60)continue;
  int good=minutes;
  for(int j=0;j<3;j++){
   int left=lifeTable[p->species][j+2]/2-needAge(p,j);
   if(left<good)good=left;
  }
  if(good>0){int hours=(phase+good)/60;awardXP(p,hours);decorBond(p,z,hours);}
 }
}
static void carePartner(int z,int k,int a){
 if((unsigned)z>=8||(unsigned)k>=3||(unsigned)a>=3)return;
 Individual *p=atHome(z,k);if(!p->species||wlAway(p))return;
 settleCare();
 socialCare(z,k,a);
 if(creditCare(p,a)){
  awardXP(p,6+bondXP(p));
  p->bond=capi(p->bond+4,0,255);decorBond(p,z,1);
 }
 p->age[a]=0;checkRaised(p);pending=true;
}
#include "shiny.h"
