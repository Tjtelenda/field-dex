#pragma once
// No current-game shortcut. Credit goes to the actual partner of each
// successful play and follows it through evolution, deposits and withdrawals.
static int trailHatched(void){
 return book.hatches>=extras.trail.log.bonusHatched?book.hatches-extras.trail.log.bonusHatched:0;
}
static void trailGame(int slot,int mode){
 if(slot<1||slot>colony.used||(unsigned)mode>=6)return;
 TrailBadges *b=&extras.trail.badge[slot];
 b->games|=1u<<mode;b->season|=1u<<mode;
 if(mode==FISH&&b->fish<50)b->fish++;
 pending=true;
}
static void trailPrestige(void){
 for(int i=1;i<=colony.used;i++){
  TrailBadges *b=&extras.trail.badge[i];
  if(b->season==TRAIL_MASK)b->games|=TRAIL_CHAMPION;
  b->season=0;
 }
 pending=true;
}
static const char *const ribbonName[]={"Trailblazer","Best Pals","Angler","Champion","Explorer","Companion"};
static unsigned ribbonMask(int slot){
 const Individual *p=&colony.member[slot];
 const TrailBadges *b=&extras.trail.badge[slot];
 return (p->steps>=100000)|((p->bond==255)<<1)|((b->fish>=50)<<2)|
        (!!(b->games&TRAIL_CHAMPION)<<3)|((b->routes==TRAIL_MASK)<<4)|(((b->games&TRAIL_MASK)==TRAIL_MASK)<<5);
}
static int ribbonCount(unsigned m){return __builtin_popcount(m&TRAIL_MASK);}
// A bonus egg must never consume the ordinary 442-species shuffle position.
static void trailEggHatched(const Individual *p){
 if((p->serial&0xffff0000u)!=TRAIL_SPECIAL)return;
 extras.trail.log.bonusHatched++;
 for(unsigned i=0;i<442;i++)if(eggSpecies(i)==p->species){
  extras.trail.log.discovered[i/8]|=1u<<(i%8);break;
 }
}
static const uint16_t trailGoal[]={2000,4000,6000,10000,20000,50000};
// Validate without consulting Book, which has not been restored at this point.
static bool trailValid(void){
 const typeof(extras.trail.log) *l=&extras.trail.log;
 const TrailReport *r=&l->report;
 if(l->active>1||l->route>=6||(l->active&&(!wlTraining()||l->trip!=colony.trip))||
    l->fragments>2||l->stones>99||l->bonusHatched>l->eggsIssued||l->eggsIssued>MAX_PARTNERS||
    r->route>=6||r->ribbons>63||r->eggTrip>1||r->shiny>1||r->perks>2||
    (r->partnerSerial&&(r->species>1025||!residentIndex(r->species)))||
    (r->guest&&(r->guest>1025||!residentIndex(r->guest))))return false;
 for(int i=0;i<6;i++)if(l->meters[i]>=trailGoal[i])return false;
 uint8_t used[121]={0};unsigned hatched=0,total=0;
 for(int i=-8;i<=(int)colony.used;i++){
  const TrailBadges *b=&extras.trail.badge[i<1?0:i];
  if(b->routes>63||b->games>127||b->fish>50||b->season>63)return false;
  const Individual *p=i<0?&eggStore.egg[i+8]:i==0?&colony.egg:&colony.member[i];
  if((p->serial&0xe0000000u)!=TRAIL_SPECIAL)continue;
  unsigned n=p->serial^TRAIL_SPECIAL;
  if(!n||n>l->eggsIssued||used[n/8]&(1u<<(n%8)))return false;
  used[n/8]|=1u<<(n%8);total++;
  if(i>0){hatched++;continue;}
  if(!p->species||p->species>1025)return false;
  const uint8_t *row=record(p->species);
  if(row[3]!=2&&row[4]!=2)return false;
  int j=0;while(j<442&&nurseryPool[j]!=p->species)j++;
  if(j==442)return false;
 }
 return hatched==l->bonusHatched&&total==l->eggsIssued;
}
