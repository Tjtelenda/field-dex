#pragma once
// Each rank is a different challenge. Only the next unclaimed goal earns
// credit. The low bits record distinct routes / papers / locations on tours.
typedef struct {
 const char *line,*detail;
 uint16_t goal;
 uint8_t byPlace;
} RankTask;
static const RankTask ranks[6][5]={
 {
  {"MASTER SKYLINE","ALL 4 PATHS",4,0},
  {"CLEAR ALL PATHS","ONE OF EACH",4,1},
  {"WIND PASS OR HIGHER","COINS FROM CLEARS",180,0},
  {"STORM TRAIL","3 CLEARS OF 210 SEC",3,0},
  {"METEOR ROAD","BEST TIME IN SEC",360,0}
 },{
  {"MASTER DETECTIVE","PASS EVERY EXAM",5,0},
  {"ACE OR HIGHER","BEST PASS STREAK",16,0},
  {"PASS EVERY EXAM","ONE OF EACH",5,1},
  {"MIXED EXAMS","2 AT 90 OR BETTER",2,0},
  {"MIXED EXAM","BEST CORRECT OF 100",95,0}
 },{
  {"MASTER TYPE BLITZ","PASS EVERY EXAM",5,0},
  {"TIMED ACE OR HIGHER","EXAM PASSES",2,0},
  {"TIMED PASS","BEST STREAK IN EXAM",18,0},
  {"TIMED EXAMS","PASS EACH LEVEL",5,1},
  {"TIMED MIXED EXAM","BEST CORRECT OF 100",92,0}
 },{
  {"MASTER TIDE LINE","ALL 9 PIERS",9,0},
  {"LOCAL CATCHES","EACH OF 8 PIERS",8,1},
  {"GREAT LAKE","70 PCT CLEAN OR UP",12,0},
  {"LOCAL TOUR","80 PCT AT ALL 8",8,1},
  {"GREAT LAKE","90 PCT CLEAN OR UP",6,0}
 },{
  {"MASTER SAFARI","ALL 4 LEVELS",4,0},
  {"TWILIGHT OR HIGHER","SAVE 6 STEPS EACH",6,0},
  {"PERFECT SHOTS","ONE AT EACH LEVEL",4,1},
  {"NIGHT WATCH OR UP","PERFECT / 5 STEPS",5,0},
  {"WILD CHASE","PERFECT IN 8 AREAS",8,1}
 },{
  {"MASTER PROFESSOR","PASS EVERY EXAM",5,0},
  {"MASTER EXAM","56 OR MORE CORRECT",2,0},
  {"MIXED EXAM PASS","BEST STREAK",25,0},
  {"90 PCT EXAMS","ONE AT EACH LEVEL",5,1},
  {"MIXED EXAM","BEST CORRECT OF 100",97,0}
 }
};
static int careerCount(int m){
 int top=leagueChoices(m)-1;
 return leagueMastered(m)?top+1:openCount(m)-1;
}
static int rankValue(int m,int rank){
 const RankTask *t=&ranks[m][rank-1];
 if(gameRank(m)>=rank)return t->goal;
 if(gameRank(m)+1!=rank)return 0;
 if(rank==1)return careerCount(m);
 int score=progress.track[m];
 if(!t->byPlace)return capi(score,0,t->goal);
 int count=0;
 for(int i=0;i<t->goal;i++)count+=(score>>i)&1;
 return count;
}
static bool awardReady(int m){
 int rank=gameRank(m)+1;
 return rank<=gameRankMax()&&rankValue(m,rank)==ranks[m][rank-1].goal;
}
static void gameChallenge(int m,bool won){
 int rank=gameRank(m)+1;
 if(rank==1){
  tr.prizeReady=!tr.wasMastered&&leagueMastered(m);return;
 }
 if(rank>gameRankMax()||!won||tr.practice||awardReady(m))return;
 int k=progress.tier[m],value=progress.track[m],place=k;
 int add=0,best=0;
 switch(m){
 case RUN:
  if(rank==2)add=1;
  if(rank==3&&k>=1)add=tr.coins;
  if(rank==4&&k==2&&tr.runTicks>=210*25)add=1;
  if(rank==5&&k==3)best=tr.runTicks/25;
  break;
 case DETECT:
  if(rank==2&&k>=2)best=tr.comboBest;
  if(rank==3)add=1;
  if(rank==4&&k==4&&tr.progress>=90)add=1;
  if(rank==5&&k==4)best=tr.progress;
  break;
 case BLITZ:
  if(book.blitzFree)return;
  if(rank==2&&k>=2)add=1;
  if(rank==3)best=tr.comboBest;
  if(rank==4)add=1;
  if(rank==5&&k==4)best=tr.progress;
  break;
 case FISH:
  if(rank==2&&k<8)add=1;
  if(rank==3&&k==8&&tr.fightClean>=70)add=1;
  if(rank==4&&k<8&&tr.fightClean>=80)add=1;
  if(rank==5&&k==8&&tr.fightClean>=90)add=1;
  break;
 case SAFARI:
  if(rank==2&&k>=1&&tr.steps>=6)add=1;
  if(rank==3&&tr.bonusTime)add=1;
  if(rank==4&&k>=2&&tr.bonusTime&&tr.steps>=5)add=1;
  if(rank==5&&k==3&&tr.bonusTime){add=1;place=book.biome;}
  break;
 case PROF:
  if(rank==2&&k==3&&tr.progress>=56)add=1;
  if(rank==3&&k==4)best=tr.comboBest;
  if(rank==4&&tr.progress*10>=9*schoolSize(k))add=1;
  if(rank==5&&k==4)best=tr.progress;
  break;
 }
 const RankTask *t=&ranks[m][rank-1];
 if(t->byPlace){
  if(add&&place>=0&&place<t->goal)value|=1<<place;
 }else{
  if(best>value)value=best;
  value+=capi(add,0,t->goal);value=capi(value,0,t->goal);
 }
 progress.track[m]=value;tr.prizeReady=awardReady(m);
}
enum {RANK_FIRST=7,RANK_LAST=12,LEGEND_FIRST=13,BOARD_PAGES=15};
enum {RANK_PREVIEW=2,RANK_GRANTED=3,RANK_BLOCKED=4};
static void rankInput(bool confirm){
 int m=tr.sel-RANK_FIRST;
 if(tr.stage==RANK_GRANTED||tr.stage==RANK_BLOCKED){
  tr.stage=0;return;
 }
 if(!tr.stage){
  if(!confirm)tr.sel=(tr.sel+1)%BOARD_PAGES;
  else if(tr.sel>=LEGEND_FIRST)campAt(QUEST);
  else{tr.choice=capi(gameRank(m)+1,1,gameRankMax());tr.stage=RANK_PREVIEW;}
  return;
 }
 if(!confirm){tr.choice=tr.choice%gameRankMax()+1;return;}
 if(tr.choice!=gameRank(m)+1||!awardReady(m)){tr.stage=0;return;}
 if(storageFault||!grantGameRank(m,tr.choice)){tr.stage=RANK_BLOCKED;return;}
 progress.track[m]=0;pending=true;tr.stage=RANK_GRANTED;
}
