#pragma once
// Field Research: no device calls. Every timed challenge runs on fixed 40ms steps.
#include <stdarg.h>
enum {RUN,DETECT,BLITZ,FISH,SAFARI,PROF,EGG,GARDEN,ATLAS,QUEST,TOOLS,TOUR,WALK,RETURN,LEGENDS,STATIONS};
#include "camp_nav.h"
enum {CAMP,BRIEF,LIVE,REPORT,PAUSE};
static const char *const sign[]={"Skyline Run","Field Detective","Type Blitz","Tide Line","Safari Trails","Professor","Hatch Lab","Safari Zone","Field Journal","Contracts","Workshop","Grand Tour","Walk Sync",
#ifdef MAC_FIELD
"Back to top"
#else
"Return to Dex"
#endif
,"Legends"
};
static const char *const zone[]={"Fern Hollow","Coral Sound","Amber Mesa","Frost Peak","Neon Harbor","Moon Fen","Ruby Caldera","Star Garden"};
static const char *const job[]={"Clear obstacles","Solve cases","Win type rounds","Land a catch","Take trail photos","Pass questions"};
static const char *const grade[]={"Scout","Tracker","Ranger","Explorer","Keeper","Curator","Naturalist","Trailblazer"};
typedef struct {
 uint32_t xp,coins,seed,score[6],wins[6],missions,journeys,hatches,tides;
 uint32_t tourLeg,bestChain,perfectShots,highFlights;
 uint16_t tourProgress,completed[8],unique[8];
 uint16_t egg,heat,berry,water;
 uint8_t dex[257],species[8],garden[8],tools[4],biome,filter,blitzFree,season;
 uint8_t net[6],badges[4],pet[8],rare[8],charge[3],pad[2];
} Book;
static Book book;
typedef struct {
 uint16_t clears[6][9],seconds[9];
 uint8_t tier[6],prestige;
 uint8_t flags;
 uint16_t board[6],tally[6];
 uint32_t rounds[6];
 uint16_t studied[3][5];
 uint16_t v1pad,track[6];uint8_t ranks[6],decor[8],candy,reserved;
} League;
static League progress;
static bool pending,storageFault;
typedef struct {
 int mode,scene,sel,tick,age,frame,acc,scroll,score,combo,lives,goal,target,answer,options[3],kind,clock,limit,stage,progress;
 int clueKind,cryId,region,toVisit,regionBanner,regionRemaining,catchSize,courseOffset;
 int height,vy,jumps,shield,inv,buff,chain,coins,comboBest,meters,speed,level;
 int ox[5],oy[5],shape[5],cursor,fish,hook,tension,wind,timer,catchId,rarity;
 int x,y,tx,ty,steps,dir,snap,track,phase,round,previous[10],seen,history;
 int pullLow,pullHigh,fightPhase,fightTicks,fightNext,fightPower,fightClean,fightStyle,fightTime,fightZone;
 int labPrize;
 int runTicks,choice,endPage,oldRank,oldTour,oldMissions,oldZone,oldCounts;
 unsigned oldMedals;
 uint32_t quizSeed;uint16_t quizUsed[100];uint8_t quizOrder[10],quizTiers[10],quizExtra,quizMix,quizBase;bool quizRight;
 bool prizeReady,practice,quizDone,records,choosing,wasMastered,passed;
 int note,station,oldBadge,filterPos,pauseSel;
 int preview,recruits,guest,visitBanner;bool picking,reserve;
 int kindRun[5],bonus[5],burst,recordHeight,altitude,bonusTime,flareX,flareY;
 bool stamp,medal,prize,rarely;
 bool good,record,newFind,hatched,contract;
 char title[24],detail[24],hint[24];
} Trip;
static Trip tr;
static uint32_t rndState;
static int dice(int bound){
 rndState^=rndState<<13;rndState^=rndState>>17;rndState^=rndState<<5;
 return bound>0?(int)(rndState%(uint32_t)bound):0;
}
static int capi(int a,int lo,int hi){return a<lo?lo:a>hi?hi:a;}
static int waveTri(int a,int n){int m=a%(2*n);return m>n?2*n-m:m;}
static int marks(int id){return (book.dex[(id-1)/4]>>(((id-1)%4)*2))&3;}
static int indexed(int level){int n=0;for(int id=1;id<=1025;id++)n+=marks(id)>=level;return n;}
static int tally(const uint8_t *bits,int bytes){
 int n=0;for(int j=0;j<bytes;j++)for(int b=0;b<8;b++)n+=(bits[j]>>b)&1;return n;
}
static int rankNo(void){return 1+book.xp/120;}
static int openZones(void){return capi(1+book.xp/220,1,8);}
static int tourMode(void){
 return (book.tourLeg%6*5+book.tourLeg/6+2)%6;
}
static int tourTarget(void){
 static const int quota[]={12,5,6,3,3,5};
 int k=tourMode(),lap=book.tourLeg/6;
 return quota[k]+(lap%8)*(k==RUN?3:1);
}
static int fruitRate(void){
 int steps=0;for(int i=0;i<8;i++)steps+=book.garden[i];
 return 10-steps/5;
}
#include "nursery.h"
#include "walk_state.h"
#include "game_rules.h"
#include "fish_records.h"
#include "outdoors.h"
static void goBrief(void);
static void campAt(int mode);
#include "school_rules.h"
#include "study.h"
#include "prizes.h"
#include "league.h"
#include "lab_eggs.h"
static void (*hatchNaming)(int);
static void researchInit(uint32_t seed){
 rndState=seed?seed:923741;
 bool migrating=book.seed!=0;
 if(!book.seed){book.seed=rndState;book.berry=3;book.egg=labShellRoll();}
 boardStart();labInitialize(migrating);tr=(Trip){.mode=GARDEN};
}
// No penalties, no calendar clock or server. Ten light-sleep minutes per harvest.
static void idleGrowth(uint32_t seconds){
 if(seconds>86400)seconds=86400;
 if(!seconds)return;
 uint32_t total=book.water+seconds;
 int units=total/60;book.water=total%60;
 if(!units)return;
 book.berry=capi(book.berry+(book.tides%fruitRate()+units)/fruitRate(),0,99);
 int ticks=((book.tides%15)+units)/15;
 for(int z=0;z<8;z++)for(int k=0;k<3;k++)if(homeIndex[z][k]&&!wlAwaySlot(z,k))attention[z][k]=capi(attention[z][k]+ticks,0,15);
 if(wlTraining()&&!wlAway(&colony.egg))tripSet(tripMinutes()+units);
 socialTime(units);partnerTime(units);
 book.tides+=units;labPassive(units);pending=true;
}
static void markSpecies(int id){
 if(id<1||id>1025)return;
 int m=marks(id);
 tr.newFind=m==0;
 if(m<3)book.dex[(id-1)/4]+=(1u<<(((id-1)%4)*2));
}
static void rewards(int activity,int xp,int count,int id){
 int old=book.xp/220;
 book.xp+=xp;book.coins+=xp/3+1;if(!wlAway(&colony.egg))warm(1+xp/2);
 if(id)markSpecies(id);
 if(activity>=0&&activity<6){
  if(count>0){partnerReward(activity,xp);labAward(activity);}
  if(activity==tourMode()&&count>0){
   book.tourProgress+=count;
   if(book.tourProgress>=tourTarget()){
    tr.stamp=true;book.tourProgress=0;book.tourLeg++;
    book.coins+=15;book.xp+=20;
    if(book.tourLeg%6==0){
     tr.prize=true;book.journeys++;book.coins+=70;book.xp+=100;
     book.berry=capi(book.berry+6,0,99);
     book.season=(book.season+1)%8;
    }
   }
  }
  book.wins[activity]+=count;

 }
 if(old<7&&book.xp/220>old)tr.note=1;
 pending=true;
}
static void campAt(int mode){
 tr=(Trip){.mode=mode,.scene=CAMP};
}
static void habitatAt(int z);
#include "garden_controls.h"
#include "lab_controls.h"
static void goBrief(void){
 int m=tr.mode;campAt(m);tr.scene=BRIEF;if(m<6&&!leagueOpen(m,progress.tier[m]))progress.tier[m]=0;if(m==GARDEN)enterGarden();else if(m==EGG)labOpen();
}
static void caption(const char *a,const char *b,const char *c){
 snprintf(tr.title,sizeof tr.title,"%.20s",a);
 snprintf(tr.detail,sizeof tr.detail,"%.20s",b);
 snprintf(tr.hint,sizeof tr.hint,"%.20s",c);
}
static void finishTrip(bool ok){
 tr.good=ok;tr.scene=REPORT;tr.age=0;
 if(tr.mode<6&&(!schoolGame(tr.mode)||tr.quizDone))leagueEnd(tr.mode,ok);
 if(tr.mode==FISH)tr.sel=0;
 if(tr.mode<6&&tr.score>(int)book.score[tr.mode]){book.score[tr.mode]=tr.score;tr.record=true;pending=true;}
}
static int zoneOf(int id){
 const uint8_t *r=record(id);
 const int home[]={0,6,1,4,0,3,2,5,2,3,7,0,2,5,6,5,4,7};
 return home[r[3]];
}
#include "runner_team.h"
static int pickSubject(int biome){
 int best=1,min=1000;
 for(int i=0;i<70;i++){
  int id=1+dice(1025);
  if(biome>=0&&zoneOf(id)!=biome)continue;
  if(biome<0&&book.filter&&chart(id)[18]!=book.filter)continue;
  int penalty=marks(id)*3+dice(5);
  for(int k=0;k<10;k++)if(tr.previous[k]==id)penalty+=100;
  if(penalty<min){best=id;min=penalty;}
 }
 if(min==1000)for(int i=1;i<=1025;i++)if(biome>=0?zoneOf(i)==biome:(!book.filter||chart(i)[18]==book.filter))return i;
 return best;
}
static int otherFamily(int id){
 const uint8_t *c=chart(id);
 for(int j=0;j<c[19]&&j<10;j++){int k=word(c+20+j*2);if(k>0&&k<=1025&&k!=id)return k;}
 return 0;
}
#include "school.h"
static void nextObstacle(int i,int x){
 tr.ox[i]=x;
 int kind=dice(10);
 tr.shape[i]=kind<5?0:kind<8?1:2;
 tr.oy[i]=tr.shape[i]==0?14:tr.shape[i]==1?23:10;
 tr.kindRun[i]=0;tr.bonus[i]=0;
 int pattern=dice(10),route=progress.tier[RUN];
 if(tr.meters>=500&&pattern<2){tr.kindRun[i]=1;tr.oy[i]=32;}
 if(tr.meters>=1000&&pattern>=2&&pattern<5){tr.kindRun[i]=2;tr.oy[i]=14;}
 if(tr.meters>=1800&&pattern>=5&&pattern<7){tr.kindRun[i]=3;tr.oy[i]=25;}
 // Aerial gusts, storm sentries and oscillating meteor pillars. Never
 // conceal a jump behind a second hazard, even at full speed.
 if(route>=1&&pattern==8){tr.kindRun[i]=2;tr.oy[i]=14;}
 if(route>=2&&pattern==7){tr.kindRun[i]=3;tr.oy[i]=22;}
 if(route>=3&&pattern==9){tr.kindRun[i]=4;tr.oy[i]=28;tr.shape[i]=1;}
 if(pattern==9)tr.bonus[i]=1;
}
static void runnerStart(void){
 int route=progress.tier[RUN];
 tr.target=partnerSpecies();tr.region=route?(book.biome+route*2+1)%8:book.biome;tr.toVisit=255&~(1<<tr.region);
 tr.regionRemaining=500+dice(251);tr.regionBanner=38;
 tr.shield=book.tools[0]?1:0;tr.lives=1;tr.coins=0;tr.speed=2+route;
 int pos=135;for(int i=0;i<5;i++){nextObstacle(i,pos);pos+=103+(route==3?12:0)+dice(54-route*9);}
 tr.shape[0]=tr.kindRun[0]=0;tr.oy[0]=14;
}
static void leap(void){
 if(tr.jumps>=2)return;
 tr.jumps++;tr.vy=tr.jumps==1?10:9;
}
static void runnerTick(void){
 int route=progress.tier[RUN];
 if(tr.runTicks<65535*25)tr.runTicks++;
 tr.speed=route==3?5:capi(2+route+tr.meters/650,2,4);
 int priorKm=tr.meters/1000;
 if(tr.meters<2000000000)tr.meters+=tr.speed;
 if(tr.visitBanner)tr.visitBanner--;
 if(tr.meters/1000!=priorKm)runCheckpoint();
 tr.courseOffset=(tr.courseOffset+tr.speed)%1000000;
 if(tr.regionBanner)tr.regionBanner--;
 tr.regionRemaining-=tr.speed;
 if(tr.regionRemaining<=0)nextRegion();
 tr.height+=tr.vy;
 if(tr.height>70){tr.height=70;tr.vy=0;}
 tr.vy--;
 if(tr.height<=0){tr.height=0;tr.vy=0;tr.jumps=0;}
 if(tr.burst)tr.burst--;
 if(tr.bonusTime)tr.bonusTime--;
 if(tr.inv)tr.inv--;
 if(tr.buff)tr.buff--;
 for(int i=0;i<5;i++){
  int old=tr.ox[i],x=old-tr.speed;tr.ox[i]=x;
  if(x< -32){
   int far=0;for(int j=0;j<5;j++)if(tr.ox[j]>far)far=tr.ox[j];
   nextObstacle(i,far+(route==3?115:100)+dice(68-route*14));continue;
  }
  if(tr.shape[i]<0)continue;
  int w=tr.shape[i]%3==2&&tr.kindRun[i]!=1&&tr.kindRun[i]!=3?23:12;
  int h=tr.oy[i];
  if(tr.kindRun[i]==3)h+=waveTri(tr.tick+i*3,10);
  if(x<34&&x+w>(w==23?27:23)&&tr.height<h&&!tr.inv){
   if(tr.shield){tr.shield--;tr.inv=23;tr.chain=0;tr.shape[i]=-1;continue;}
   runPoints();
   book.coins+=tr.coins;book.berry=capi(book.berry+capi(tr.coins/5,0,6),0,99);
   rewards(RUN,2+capi(tr.progress,0,30)+route*2,tr.progress,0);
   finishTrip(false);return;
  }
  int aim=tr.kindRun[i]==2?71:h+15;
  if(tr.shape[i]<3&&abs(x-28)<=8+book.tools[1]*2&&abs(tr.height-aim)<=(tr.kindRun[i]==2?10:17)+book.tools[1]*2){
   tr.burst=9;tr.flareX=x;tr.flareY=95-aim;
   if(tr.kindRun[i]==2){tr.coins+=4;book.highFlights++;tr.bonusTime=25;}
   if(tr.bonus[i]){tr.shield=1;tr.bonusTime=25;}
   tr.coins+=tr.buff?2:1;tr.chain++;if(tr.chain%5==0)tr.buff=135;
   if(tr.chain%12==0)tr.shield=1;
   if((uint32_t)tr.chain>book.bestChain)book.bestChain=tr.chain;
   tr.shape[i]+=3;
  }
  if(old>=23-w&&x<23-w){tr.progress++;if(tr.shape[i]<3)tr.chain=0;}
 }
 runPoints();
}
#include "reel.h"
static int safariWindow(void){return 10+book.tools[3]*2-progress.tier[SAFARI];}
static int safariSweep(void){return waveTri(tr.age*(3+progress.tier[SAFARI]),96);}
static void photoStart(void){
 int grade=progress.tier[SAFARI];
 tr.lives=grade==3?1:grade?2:3;
 tr.steps=16+book.tools[3]*2-2*grade;tr.x=tr.y=3;tr.dir=0;
 tr.tx=dice(7);tr.ty=dice(7);if(tr.tx==3&&tr.ty==3)tr.ty=0;
 tr.target=pickSubject(book.biome);tr.stage=0;tr.progress=0;
 tr.cursor=dice(49);if(tr.cursor==24||tr.cursor==tr.ty*7+tr.tx)tr.cursor=-1;
 tr.rarely=dice(16-4*grade)==0;
}
static void liveStart(void){
 int m=tr.mode;
 bool practice=tr.scene==PAUSE&&tr.practice;
 if(tr.scene==BRIEF&&schoolGame(m))practice=tr.sel==4||!examReady(m,progress.tier[m]);
 campAt(m);tr.scene=LIVE;tr.lives=3;tr.practice=practice;
 if(m<6)leagueBegin(m);
 if(m==RUN)runnerStart();
 else if(m==FISH)fishingStart();
 else if(m==SAFARI)photoStart();
 else if(m<6)quizNext();
}
static int distanceToTrail(void){return abs(tr.tx-tr.x)+abs(tr.ty-tr.y);}
static void safariAction(bool confirm){
 static const int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
 if(tr.stage){
  if(abs(safariSweep()-48)<=safariWindow()){
   bool perfect=abs(safariSweep()-48)<=3;
   if(perfect){tr.bonusTime=1;book.perfectShots++;book.coins+=5;}
   tr.score=teamScore(tr.steps*5+15+progress.tier[SAFARI]*20+(perfect?25:0)+tr.coins+(tr.rarely?60:0));
   if(tr.rarely&&book.rare[book.biome]<255)book.rare[book.biome]++;
   book.coins+=tr.coins+(tr.rarely?15:0);rewards(SAFARI,15+3*progress.tier[SAFARI],1,tr.target);finishTrip(true);
  }else if(--tr.lives<=0){caption("MISSED SHOT","Align the scanner","Then press right");finishTrip(false);}
  return;
 }
 if(!confirm){tr.dir=(tr.dir+1)%4;return;}
 int x=tr.x+dx[tr.dir],y=tr.y+dy[tr.dir];
 if(x<0||x>6||y<0||y>6)return;
 tr.x=x;tr.y=y;tr.steps--;
 if(tr.cursor==y*7+x){tr.cursor=-1;tr.steps+=3;tr.coins+=3;}
 if(!distanceToTrail()){tr.stage=1;tr.age=0;}
 else if(!tr.steps){caption("OUT OF STEPS","Follow the range","Lower is closer");finishTrip(false);}
}
static const char *const toolNames[]={"Impact guard","Pickup magnet","Rod reflex","Trail boots"};
static const char *const awards[]={"First flight","Long haul","Trail ace","Sleuth","Case closed","Quick study","Type master","First catch","Full net","Scout","Field lens","Professor","Mentor","Shell crack","Whole flock","Green thumb","All terrain","Archivist","Curator","All names","First contract","Guild star","Builder","Crown"};
static int badgeSum(void){
 int n=0;for(int i=0;i<24;i++)if(book.badges[i/8]&(1<<(i%8)))n++;return n;
}
static void badges(void){
 int before=badgeSum();
 int gardens=0,gear=0;for(int i=0;i<8;i++)gardens+=book.garden[i];
 for(int i=0;i<4;i++)gear+=book.tools[i];
 int ids=indexed(1);
 bool test[]={book.wins[0]>0,book.score[0]>=1000,book.wins[0]>=500,book.wins[1]>=10,book.wins[1]>=250,book.wins[2]>=10,book.wins[2]>=300,book.wins[3]>0,tally(book.net,6)==48,book.wins[4]>0,book.wins[4]>=100,book.wins[5]>=10,book.wins[5]>=250,book.hatches>0,tally(book.species,8)==64,gardens>=5,openZones()==8,ids>=50,ids>=500,ids==1025,book.missions>0,book.missions>=100,gear>=10,gardens>=40};
 for(int i=0;i<24;i++)if(test[i])book.badges[i/8]|=1<<(i%8);
 if(badgeSum()>before){tr.medal=true;book.coins+=10*(badgeSum()-before);}
}
static void habitatAt(int z){
 int cost=10*(1+book.garden[z]);
 if(book.garden[z]<5&&book.coins>=(unsigned)cost){
  book.coins-=cost;book.garden[z]++;rewards(-1,9,0,0);tr.note=4;
 }else if(book.garden[z]>=5){
  if(wlAway(&colony.egg)){tr.note=8;return;}
  if(book.berry){book.berry--;warm(20);tr.note=2;pending=true;}else tr.note=3;
 }else tr.note=5;
}
static void shop(void){
 int k=tr.sel,price=30*(book.tools[k]+1);
 if(book.tools[k]>=(k?3:1)){tr.note=6;return;}
 if(book.coins<(unsigned)price){tr.note=5;return;}
 book.coins-=price;book.tools[k]++;pending=true;tr.note=4;
}
static void inputResearch(bool confirm){
 if(tr.mode==EGG&&tr.scene==BRIEF){labInput(confirm);return;}
 if(tr.scene!=LIVE&&tr.scene!=PAUSE)tr.age=0;
 tr.note=0;
 if(tr.scene==PAUSE){
  if(!confirm)tr.pauseSel=(tr.pauseSel+1)%3;
  else if(tr.pauseSel==0){tr.scene=LIVE;if(tr.mode==DETECT&&tr.clueKind==EAR_TEST&&!quiet)tr.cryId=tr.target;}
  else if(tr.pauseSel==1)liveStart();
  else campAt(tr.mode);
  return;
 }
 if(tr.scene==CAMP){
  if(confirm&&tr.mode==WALK){walkRequested=true;return;}
  if(confirm)goBrief();else campAt(campNext(tr.mode,false));
  return;
 }
 if(tr.scene==REPORT){
  if(!confirm&&!(tr.quizDone&&!tr.endPage)){campAt(tr.mode);return;}
  if(tr.mode==EGG){goBrief();return;}
  if(tr.mode==FISH&&tr.good&&!tr.sel){tr.sel=1;return;}
  if(schoolGame(tr.mode)&&!tr.quizDone){quizNext();return;}
  tr.endPage=resultNext(tr.endPage);
  if(!tr.endPage)campAt(tr.mode);
  return;
 }
 if(tr.scene==BRIEF){
  if(tr.mode==TOUR){
   if(confirm){tr.mode=tourMode();goBrief();}
   else tr.sel=(tr.sel+1)%3;
  }
  else if(tr.mode==GARDEN){
   gardenPress(confirm);
  }else if(tr.mode==ATLAS){
   if(confirm){tr.sel=(tr.sel+1)%7;tr.stage=0;}
   else tr.stage=(tr.stage+1)%(tr.sel==1?24:tr.sel==2?FISH_COUNT+1:tr.sel==3?442:tr.sel==4?8:tr.sel==5?6:tr.sel==6?1025:1);
  }else if(tr.mode==QUEST){
   boardInput(confirm);
  }else if(tr.mode==TOOLS){
   if(confirm)shop();else tr.sel=(tr.sel+1)%4;
  }else if(tr.mode<6){
   if(tr.records)fishRecordsInput(confirm);
   else if(confirm&&!tr.picking&&!tr.choosing&&(!tr.sel||(schoolGame(tr.mode)&&tr.sel==4&&examReady(tr.mode,progress.tier[tr.mode]))))liveStart();
   else teamInput(confirm);
  }
  return;
 }
 if(tr.mode==RUN)leap();
 else if(tr.mode==FISH)castAction();
 else if(tr.mode==SAFARI)safariAction(confirm);
 else if(confirm)quizAnswer(false);
 else tr.sel=(tr.sel+1)%3;
}
static void researchBack(void){
 if(tr.scene==BRIEF&&tr.choosing){tr.choosing=false;return;}
 if(tr.scene==BRIEF&&tr.records){tr.records=false;tr.stage=tr.cursor=0;return;}
 if(tr.mode==EGG&&tr.scene==BRIEF){labBack();return;}
 if(tr.scene==BRIEF&&tr.picking){tr.picking=false;tr.sel=0;return;}
 if(tr.mode==GARDEN&&tr.scene==BRIEF){returnGarden();return;}
 if(tr.scene==LIVE){tr.cryId=0;tr.scene=PAUSE;tr.pauseSel=0;}
 else campAt(tr.mode);
}
static void researchTick(void){
 if(tr.scene==PAUSE)return;
 if(tr.mode==GARDEN&&tr.scene==BRIEF)gardenTick();
 tr.tick=(tr.tick+1)%1000000;tr.age=(tr.age+1)%1000000;
 if(tr.scene!=LIVE)return;
 if(tr.mode==RUN)runnerTick();
 else if(tr.mode==FISH)fishingTick();
 else if(tr.mode==BLITZ&&!book.blitzFree&&--tr.clock<=0)quizAnswer(true);
 else if(tr.mode==DETECT&&tr.clueKind==EAR_TEST&&!quiet&&tr.age>0&&tr.age%125==0)tr.cryId=tr.target;
}
