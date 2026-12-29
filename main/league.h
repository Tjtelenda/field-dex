#pragma once
static bool schoolGame(int m){return m==PROF||m==DETECT||m==BLITZ;}
static int schoolQuota(int tier){
 (void)tier;return 1; // One complete passing exam. Partial sets never open a tier.
}
static int leagueChoices(int m){return schoolGame(m)?5:outdoorChoiceCount(m);}
static const char *leagueName(int m,int i){
 static const char *const levels[]={"Scout","Ranger","Ace","Master","Mixed"};
 return schoolGame(m)?levels[i]:outdoorLabel(m,i);
}
static bool leagueOpen(int m,int i){
 if(!schoolGame(m))return outdoorOpen(m,i);
 if(i<0||i>=5)return false;
 for(int j=0;j<i;j++)if(progress.clears[m][j]<schoolQuota(j))return false;
 return true;
}
static int openCount(int m){
 int i=0;while(i<leagueChoices(m)&&leagueOpen(m,i))i++;return i;
}
static bool leagueMastered(int m){
 if(!schoolGame(m))return outdoorMastered(m);
 return leagueOpen(m,4)&&progress.clears[m][4]>=schoolQuota(4);
}
static int masteryQuota(int m,int i){
 return schoolGame(m)?schoolQuota(i):outdoorQuota(m,i);
}
#include "game_ranks.h"
static int leagueBadges(void){
 int n=8;for(int m=0;m<6;m++)if(progress.board[m]<n)n=progress.board[m];
 return n;
}
// Six simultaneous boards. Every eighth stop is an advanced challenge.
// A completed run can pay exactly one job on its own board.
enum {TOTAL,POINTS,PASS,DISTANCE,SURVIVE,RECRUIT,STREAK,ACCURATE,MASTER,
      MANUAL,WEIGHT,LENGTH,FOCUS,FEET,PERFECT,LEVEL,CROWN_TASK};
typedef struct {uint8_t kind;uint16_t target;} Task;
static const Task taskDeck[6][8]={
 {{TOTAL,8},{DISTANCE,2400},{SURVIVE,480},{PASS,5},{POINTS,9000},{RECRUIT,8},{LEVEL,10},{CROWN_TASK,1}},
 {{TOTAL,3},{STREAK,24},{PASS,2},{POINTS,1800},{ACCURATE,2},{LEVEL,3},{MASTER,3},{CROWN_TASK,1}},
 {{TOTAL,4},{POINTS,1100},{PASS,2},{MANUAL,60},{STREAK,36},{LEVEL,3},{ACCURATE,2},{CROWN_TASK,1}},
 {{TOTAL,2},{LENGTH,14000},{WEIGHT,29000},{FOCUS,10},{POINTS,960},{LEVEL,25},{TOTAL,36},{CROWN_TASK,1}},
 {{TOTAL,1},{FEET,90},{POINTS,1200},{PERFECT,4},{TOTAL,12},{LEVEL,18},{PERFECT,9},{CROWN_TASK,1}},
 {{TOTAL,3},{PASS,2},{STREAK,32},{POINTS,2000},{LEVEL,2},{ACCURATE,2},{MASTER,3},{CROWN_TASK,1}}
};
static Task nextTask(int m){
 Task t=taskDeck[m][capi(progress.board[m],0,7)];
 if(t.kind==CROWN_TASK){
  return t; // One fresh success each season, even after prestige.
 }
 // Preserve the quota and partial credit of the old single active contract.
 if(!progress.board[m]&&(progress.flags&15)==m+1)t.target+=progress.flags>>4;
 if(progress.prestige){
  unsigned target=t.target+((unsigned)t.target*capi(progress.prestige,1,6)+4)/5;
  t.target=target>65535?65535:target;
 }
 return t;
}
static int taskGain(Task t,int m,bool pass){
 // Practice can help general score, timed-answer and streak contracts,
 // but passing and accuracy goals require the complete paper.
 if(schoolGame(m)&&tr.practice&&t.kind!=TOTAL&&t.kind!=POINTS&&t.kind!=STREAK&&t.kind!=MANUAL)return 0;
 switch(t.kind){
 case CROWN_TASK:return pass&&progress.tier[m]==leagueChoices(m)-1;
 case TOTAL:return m==RUN||schoolGame(m)?tr.progress:pass;
 case POINTS:return tr.score;
 case PASS:return pass;
 case DISTANCE:return tr.meters;
 case SURVIVE:return tr.runTicks/25;
 // Crossing a kilometre always counts, even if a full PC prevents recruiting.
 case RECRUIT:return tr.meters/1000;
 case STREAK:return tr.comboBest;
 case ACCURATE:return tr.progress*10>=9*schoolSize(progress.tier[m]);
 case MASTER:return pass&&progress.tier[m]>=2;
 case MANUAL:return !book.blitzFree?tr.progress:0;
 case WEIGHT:return pass?capi(fishGrams,0,65535):0;
 case LENGTH:return pass?capi(fishMM,0,65535):0;
 case FOCUS:return pass&&tr.fightClean>=70;
 case FEET:return pass?tr.steps:0;
 case PERFECT:return pass&&tr.bonusTime;
 case LEVEL:return pass&&progress.tier[m]>=1;
 default:return 0;
 }
}
static int taskCoins(int stage){return 25+stage*5+progress.prestige*2;}
static int taskXP(int stage){return 35+stage*5+progress.prestige*3;}
static void boardStart(void){
 if(book.charge[0]&&!progress.flags){
  int m=(book.missions*5+book.seed)%6;
  progress.flags=(m+1)|((book.missions/6)%4<<4);progress.tally[m]=book.charge[0];
  pending=true;
 }
}
static void leagueBegin(int m){

 tr.wasMastered=leagueMastered(m);tr.oldRank=rankNo();tr.oldZone=openZones();tr.oldBadge=leagueBadges();
 tr.oldTour=book.tourLeg;tr.oldMissions=book.missions;tr.oldCounts=openCount(m);
 tr.oldMedals=(unsigned)book.badges[0]|(unsigned)book.badges[1]<<8|(unsigned)book.badges[2]<<16;
}
static void tradeWin(int m){
 if((unsigned)m>=6)return;
 __typeof__(extras.trade)*w=&extras.trade;
 if(w->stamps<999)w->stamps++;
 if(w->wins[m]<25)w->wins[m]++;
 if(++w->tick>=4){w->tick=0;if(w->gift[m]<99)w->gift[m]++;}
 for(int i=0;i<6;i++)if(w->wins[i]<5)return;
 if(w->gift[6]<99){w->gift[6]++;for(int i=0;i<6;i++)w->wins[i]-=5;}
}
static void leagueEnd(int m,bool won){
 int level=progress.tier[m];
 if(m==RUN){
  int sec=tr.runTicks/25;
  if(sec>progress.seconds[level])progress.seconds[level]=capi(sec,0,65535);
  won=sec>=outdoorTimeGoal(level);
 }
 tr.passed=won;
 if(won&&!(schoolGame(m)&&tr.practice))tradeWin(m);
 if(progress.rounds[m]!=UINT32_MAX)progress.rounds[m]++;
 if(won&&!(schoolGame(m)&&tr.practice)&&progress.clears[m][level]<65535)progress.clears[m][level]++;
 gameChallenge(m,won);
 int stage=progress.board[m];
 if(stage<8){
  Task t=nextTask(m);
  int gain=taskGain(t,m,won);
  progress.tally[m]=capi(progress.tally[m],0,t.target);
  progress.tally[m]+=capi(gain,0,t.target-progress.tally[m]);
  // Only a successful run in the top tier can finish Crown, even when
  // old save data already covers the lifetime mastery requirement.
  if(progress.tally[m]>=t.target&&(stage<7||(gain&&leagueMastered(m)))){
   if((progress.flags&15)==m+1){progress.flags=0;book.charge[0]=0;}
   progress.tally[m]=0;progress.board[m]++;
   contractPrize(m,stage+1);book.missions++;book.coins+=taskCoins(stage);book.xp+=taskXP(stage);
   book.berry=capi(book.berry+2,0,99);tr.contract=true;
   if(leagueBadges()>tr.oldBadge){book.coins+=100;book.xp+=100;}
  }
 }
 pending=true;
}
static void boardInput(bool confirm){
 if(tr.sel>=RANK_FIRST){rankInput(confirm);return;}
 if(tr.stage==5){
  if(confirm)tr.stage=0;
  else tr.choice=tr.choice%5+1;
  return;
 }
 if(tr.stage){
  if(confirm&&leagueBadges()==8&&progress.prestige<255){
   trailPrestige();progress.prestige++;prestigeReward();if(progress.prestige>=4)addCandy(6);memset(progress.tally,0,sizeof progress.tally);
   memset(progress.board,0,sizeof progress.board);
   pending=true;tr.sel=0;
  }
  tr.stage=0;
 }else if(!confirm)tr.sel++;
 else if(tr.sel<6){tr.mode=tr.sel;goBrief();}
 else if(leagueBadges()==8&&progress.prestige<255)tr.stage=1;
 else{tr.stage=5;tr.choice=capi(progress.prestige+1,1,5);}
}
static int newMedal(int offset){
 for(int i=0;i<24;i++)if((book.badges[i/8]>>(i%8)&1)&&!(tr.oldMedals&(1u<<i))&&!offset--)return i;
 return -1;
}
enum {RESULT_CARD=1,JOB_CLEAR,GYM,MASTERY,RANK_EARNED,OPEN_LEVEL,HONOR,RANK_UP,TOUR_UP,ZONE_UP,ENDCARDS};
static int resultNext(int page){
 while(++page<ENDCARDS){
  switch(page){
  case RESULT_CARD:return page;
  case JOB_CLEAR:if(tr.contract)return page;break;
  case GYM:if(leagueBadges()>tr.oldBadge)return page;break;
  case MASTERY:if(!tr.wasMastered&&leagueMastered(tr.mode))return page;break;
  case RANK_EARNED:if(tr.prizeReady)return page;break;
  case OPEN_LEVEL:if(openCount(tr.mode)>tr.oldCounts)return page;break;
  case HONOR:if(newMedal(0)>=0)return page;break;
  case RANK_UP:if(rankNo()>tr.oldRank)return page;break;
  case TOUR_UP:if(book.tourLeg!=(unsigned)tr.oldTour)return page;break;
  case ZONE_UP:if(openZones()>tr.oldZone)return page;break;
  }
 }
 return 0;
}
