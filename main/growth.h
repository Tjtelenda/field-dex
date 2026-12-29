#pragma once
typedef struct {uint16_t level,bond,steps,phase,price,games;const char *item;} Rule;
#include "growth_data.h"
// Every mapped evolution item ending in " stone" belongs to the same
// permanent case. Each discipline also grants early access at rank one.
static bool stoneRule(Rule r){
 if(!r.item)return false;
 size_t n=strlen(r.item);
 return n>6&&!strcmp(r.item+n-6," stone");
}
static int stoneTrack(Rule r){
 static const char *const items[]={"thunder stone","sun stone","dusk stone","moon stone","fire stone","dawn stone","water stone","ice stone","leaf stone","oval stone","shiny stone"};
 if(r.item)for(int j=0;j<11;j++)if(!strcmp(items[j],r.item))return j/2;
 return -1;
}
static bool stoneAccess(Rule r){return progress.prestige||gameRank(stoneTrack(r));}
static int evolutionPrice(Rule r){
 if(stoneRule(r))return 0;
 return extras.trail.log.stones?capi(r.price-50,0,r.price):r.price;
}
static int evolveLevel(Rule r){return r.level<5?5:r.level;}
static bool canAdvance(const Individual *p,int id,char reason[24]){
 if(!p->species||id<1||id>1025||!residentIndex(id))return false;
 if((p->flags&224)==64){strcpy(reason,"EVOLVE IN GAME");return false;}
 if(wlAway(p)){strcpy(reason,"WALK ACTIVE");return false;}
 if(storedInPC(p)){strcpy(reason,"RECALL FROM PC");return false;}
 bool path=false;for(int i=0;i<8;i++)if(growTo[p->species][i]==id)path=true;
 if(!path)return false;
 Rule r=growthRule[id];
 unsigned age=book.tides-p->born;
 int z=nativeArea[id];
 unsigned time=book.tides%240;
 if(z!=nativeArea[p->species]&&homeIndex[z][2])snprintf(reason,24,"%s FULL",gardenName[z]);
 else if(age<30)snprintf(reason,24,"%u MIN TO GROW",30-age);
 else if(wellness(p,0)<25)strcpy(reason,"FEED FIRST");
 else if(wellness(p,1)<25)strcpy(reason,"PLAY FIRST");
 else if(wellness(p,2)<25)strcpy(reason,"REST FIRST");
 else if(lifeLevel(p)<evolveLevel(r))snprintf(reason,24,"LEVEL %d / %d",(uint16_t)lifeLevel(p),evolveLevel(r));
 else if(p->bond<r.bond)snprintf(reason,24,"BOND %d / %d",p->bond,r.bond);
 else if(p->games<r.games)snprintf(reason,24,"ROUNDS %d / %d",p->games,r.games);
 else if(p->steps<r.steps&&p->games<10)strcpy(reason,"1K STEPS OR 10 GAMES");
 else if(r.phase==1&&(time/30)%2)strcpy(reason,"WAIT FOR DAY");
 else if(r.phase==2&&!((time/30)%2))strcpy(reason,"WAIT FOR NIGHT");
 else if(r.phase==3&&time<210)strcpy(reason,"WAIT FOR FULL MOON");
 else if(stoneRule(r)&&!stoneAccess(r))strcpy(reason,"NEED STONE CASE");
 else if(book.coins<(unsigned)evolutionPrice(r))snprintf(reason,24,"NEED %d COINS",evolutionPrice(r));
 else {strcpy(reason,"READY");return true;}
 return false;
}
static void offstage(int z,int k){
 settleCare();
 for(int i=k;i<2;i++){
  colony.home[z][i]=colony.home[z][i+1];homeIndex[z][i]=homeIndex[z][i+1];attention[z][i]=attention[z][i+1];
 }
 colony.home[z][2]=0;homeIndex[z][2]=0;attention[z][2]=0;
}
static bool advanceResident(int z,int k,int species){
 if((unsigned)z>=8||(unsigned)k>=3||wlAwaySlot(z,k))return false;
 char why[24];Individual *p=atHome(z,k);
 if(!canAdvance(p,species,why))return false;
 int target=nativeArea[species],index=colony.home[z][k];
 p->species=species;p->born=book.tides;
 if(target==z)homeIndex[z][k]=residentIndex(species);
 else{offstage(z,k);seatMember(target,index);}
 checkRaised(p);Rule fee=growthRule[species];book.coins-=evolutionPrice(fee);
 if(fee.price&&!stoneRule(fee)&&extras.trail.log.stones)extras.trail.log.stones--;
 pending=true;return true;
}
