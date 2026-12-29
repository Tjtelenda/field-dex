#pragma once
// One family, one XP rate. Dipplin's outlier in the source table would
// otherwise take levels away on evolution from Applin, then give them back.
static int lifeUnit(const Individual *p){
 int unit=lifeTable[p->species==1011?840:p->species][5]/4;
 return unit>0?unit:25;
}
static int lifeLevel(const Individual *p){
 return capi(1+(int)(p->xp/(unsigned)lifeUnit(p)),1,100);
}
static int wellness(const Individual *p,int need){
 int minutes=lifeTable[p->species][need+2];
 return minutes?capi(100-needAge(p,need)*100/minutes,0,100):100;
}
// Keep bit 0 (shiny) and upper bits untouched. These milestones travel with
// this individual through evolution and storage, not with its species or seat.
enum { RAISE_LEVEL=30, RAISE_BOND=160, RAISE_WELLNESS=75, RAISED_BIT=2, CARE_BASE=4 };
static bool raised(const Individual *p){return p&&p->species&&(p->flags&RAISED_BIT);}
static inline int lifeProgress(const Individual *p){
 int unit=lifeUnit(p);
 return raised(p)||lifeLevel(p)==100?unit:(int)(p->xp%(unsigned)unit);
}
static inline int lifeNext(const Individual *p){return lifeUnit(p)-lifeProgress(p);}
static int raisedCount(void){
 int total=0;for(int i=1;i<=colony.used;i++)total+=raised(&colony.member[i]);
 return total;
}
static bool raisedSpecies(int id){
 for(int i=1;i<=colony.used;i++)if(colony.member[i].species==id&&raised(&colony.member[i]))return true;
 return false;
}
static bool fullyEvolved(const Individual *p){
 return p&&p->species&&p->species<=1025&&!growTo[p->species][0];
}
static inline int careCount(const Individual *p){
 int total=0;for(int a=0;a<3;a++)total+=!!(p->flags&(CARE_BASE<<a));
 return total;
}
// Called after settling the active clock and before refilling the need.
// Repeated button presses on a full meter cannot manufacture bond or stamps.
static bool creditCare(Individual *p,int a){
 unsigned duration=lifeTable[p->species][2+a];
 if(!duration||4u*p->age[a]<duration)return false;
 p->flags|=CARE_BASE<<a;return true;
}
static void checkRaised(Individual *p){
 if(((p->flags&224)==64)||raised(p)||!fullyEvolved(p)||p==&colony.egg||!p->serial||wlAway(p)||storedInPC(p))return;
 if(lifeLevel(p)<RAISE_LEVEL)return;
 p->flags|=RAISED_BIT;pending=true;
}
// Existing XP (including old totals beyond the current cap) never shrinks.
static unsigned awardXP(Individual *p,unsigned amount){
 if(!amount||!p||!p->serial||!p->species||p==&colony.egg||raised(p)||wlAway(p)||storedInPC(p))return 0;
 unsigned cap=(fullyEvolved(p)&&!((p->flags&224)==64)?RAISE_LEVEL-1:99)*lifeUnit(p);
 unsigned credit=p->xp>=cap?0:cap-p->xp;
 if(credit>amount)credit=amount;
 if(credit){p->xp+=credit;pending=true;}
 checkRaised(p);return credit;
}
static unsigned bondXP(const Individual *p){
 return (p->bond>=96)+(p->bond>=RAISE_BOND);
}
