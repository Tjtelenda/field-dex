#pragma once
#include "league_emblems.h"
static void briefLevel(int m){
 int color=tr.sel==3?SUN:DIM;
 rect(4,19,120,11,color);
 int k=progress.tier[m],ink=tr.sel==3?BG:IVORY,q=masteryQuota(m,k);
 if(schoolGame(m))pr(21,ink,"%s / %d Q",leagueName(m,k),((tr.sel==4)==examReady(m,k))?10:schoolSize(k));
 else pr(21,ink,"%s %d/%d",leagueName(m,k),capi(progress.clears[m][k],0,q),q);
}
static void levelDraw(void){
 int m=tr.mode,i=tr.choice,n=leagueChoices(m);bool open=leagueOpen(m,i);
 header(m==FISH?"CHOOSE PIER":m==RUN?"CHOOSE PATH":"CHOOSE LEVEL");
 for(int j=0;j<n;j++){
  int w=117/n,x=64-w*n/2+j*w;
  rect(x,20,w-2,4,j==i?SUN:leagueOpen(m,j)?TEAL:DIM);
 }
 pr(31,SUN,"%d / %d  %s",i+1,n,leagueName(m,i));
 pr(44,open?TEAL:RED,"%s",open?(progress.tier[m]==i?"SELECTED":"AVAILABLE"):"LOCKED");
 rect(5,57,118,1,DIM);
 if(schoolGame(m)){
  int k=open?i:openCount(m)-1;
  if(!open)pr(62,SUN,"FIRST PASS %s",leagueName(m,k));
  else pr(62,IVORY,"%s",examReady(m,k)?"EXAM READY":"STUDY TO UNLOCK");
  pr(74,TEAL,"STUDY %u / %d",studiedNow(m,k),studyQuota(k));
  pr(86,IVORY,"EXAM PASS %d / %d",passScore(k),schoolSize(k));
  if(open&&progress.clears[m][k])pr(100,SUN,"%s",k==4?"MASTERED":"NEXT LEVEL OPEN");
  else pr(100,SUN,"ONE SITTING");
 }else outdoorLevels(m,i,open);
 keysBar("Next",open?"Pick":"Back");
}
static void medalRail(int top){
 int n=leagueBadges();
 for(int i=0;i<8;i++)leagueEmblem(4+15*i,top,i,progress.prestige||i<n);
}
static void leagueCard(void){
 int n=leagueBadges();
 header("LEAGUE BADGES");
 pr(21,IVORY,"PRESTIGE %u",progress.prestige);
 medalRail(34);
 for(int i=0;i<8;i++)rect(4+15*i,51,14,2,i<n?SUN:DIM);
 pr(59,TEAL,"%d / 8 THIS SEASON",n);
 if(n==8)pr(73,SUN,"LEAGUE CHAMPION");
 else pr(73,SUN,"NEXT / %s",emblemNames[n]);
 if(n==8){
  pr(89,IVORY,"48 JOBS COMPLETED");
  pr(101,TEAL,"%s",tr.mode==QUEST&&tr.scene==BRIEF?"L FOR GAME RANKS":"SEE CONTRACTS");
 }else{
  int needed=0;for(int i=0;i<6;i++)needed+=progress.board[i]==n;
  pr(89,IVORY,"%d GAME%s LEFT",needed,needed==1?"":"S");
  pr(101,TEAL,"%s",tr.mode==QUEST&&tr.scene==BRIEF?"L FOR GAME RANKS":"SEE CONTRACTS");
 }
}
static const char *taskLabel(int m,int stage){
 const char *const names[]={"","TOTAL SCORE","CLEARS","METERS","SECONDS","1 KM MARKS","SUM OF TOP STREAKS","90 PCT EXAMS","ACE+ PASSES","TIMED ANSWERS","MASS IN GRAMS","LENGTH IN MM","70 PCT CLEAN CATCH","SPARE STEPS","PERFECT SHOTS","LEVEL 2+ CLEARS","CROWN TEST"};
 int k=taskDeck[m][stage].kind;
 if(k==TOTAL)return schoolGame(m)?"CORRECT ANSWERS":job[m];
 if(k==PASS&&schoolGame(m))return "PASS EXAMS";
 if(k==LEVEL)return m==FISH?"PIER 2+ CATCHES":m==SAFARI?"LEVEL 2+ SHOTS":m==RUN?"PATH 2+ CLEARS":"RANGER+ PASSES";
 return names[k];
}
static const char *jobUnit(int m,int stage){
 static const char *const units[]={"","POINTS","CLEARS","METERS","SECONDS","KM","STREAKS","90 PCT","ACE+","TIMED","GRAMS","MM","CLEAN","STEPS","PERFECT","TIER 2+"};
 int kind=taskDeck[m][stage].kind;
 if(kind==TOTAL)return schoolGame(m)?"RIGHT":m==RUN?"DODGED":m==FISH?"CATCHES":"PHOTOS";
 if(kind==PASS&&schoolGame(m))return "PASSES";
 return units[kind];
}
static void crownLines(int m,int y){
 int goal=leagueChoices(m)-1,i=openCount(m)-1;
 int qty=masteryQuota(m,goal),wins=capi(progress.clears[m][goal],0,qty);
 pr(y,IVORY,"%s",leagueName(m,goal));
 if(i<goal)pr(y+12,SUN,"NEXT %s",leagueName(m,i));
 else if(schoolGame(m)&&!examReady(m,goal))pr(y+12,SUN,"STUDY %u / %d",studiedNow(m,goal),studyQuota(goal));
 else if(schoolGame(m))pr(y+12,SUN,"PASS %d / %d",passScore(goal),schoolSize(goal));
 else if(m==RUN)pr(y+12,SUN,"%d SEC EACH",outdoorTimeGoal(goal));
 else pr(y+12,SUN,"%s",m==FISH?"LAND CATCHES":"TAKE PHOTOS");
 pr(y+24,leagueMastered(m)?TEAL:IVORY,"CAREER %d/%d",wins,qty);
 pr(y+36,TEAL,"THIS JOB %u/%u",progress.tally[m],nextTask(m).target);
}
#include "game_rank_view.h"
static void boardDraw(void){
 int m=tr.sel;
 if(m>=RANK_FIRST){rankDraw();return;}
 if(tr.stage==5){globalPrizeDraw();return;}
 if(tr.stage){
  header("PRESTIGE?");
  medalRail(24);
  pr(42,SUN,"RESET 48 CONTRACTS");
  pr(53,IVORY,"RESET STUDY COUNTS");
  pr(64,TEAL,"KEEP TEAM / UNLOCKS");
  pr(75,IVORY,"%s",!progress.prestige?"+ STONE CASE":progress.prestige==1?"+ FAST INCUBATOR":progress.prestige==2?"MEW / RANK 4 ALL":progress.prestige==4?"ARCEUS / RANK 5 ALL":"+6 RARE CANDY");
  pr(86,IVORY,"+3 USES / EXCESS 50C");
  pr(102,SUN,"PRESTIGE %u TO %u",progress.prestige,progress.prestige+1);
  keysBar("Cancel","Reset");return;
 }
 if(m==6){
  leagueCard();keysBar("Ranks",leagueBadges()==8&&progress.prestige<255?"Prestige":"Prizes");return;
 }
 header("CONTRACTS");
 int stage=progress.board[m];
 for(int i=0;i<6;i++)rect(5+20*i,18,17,3,i==m?SUN:progress.board[i]==8?TEAL:DIM);
 pr(26,SUN,"%s",sign[m]);
 if(stage==8){
  medalRail(40);pr(63,TEAL,"8 JOBS COMPLETED");pr(80,IVORY,"FINISH OTHER GAMES");pr(98,SUN,"PRESTIGE %u",progress.prestige);
 }else if(stage==7){
  leagueEmblem(7,38,7,true);
  pr(41,TEAL,"8 / 8  CROWN");
  crownLines(m,57);
 }else{
  Task task=nextTask(m);
  leagueEmblem(7,38,stage,true);
  pr(41,TEAL,"%d / 8  %s",stage+1,emblemNames[stage]);
  pr(58,IVORY,"%s",taskLabel(m,stage));
  gauge(10,71,108,progress.tally[m],task.target,TEAL);
  pr(81,SUN,"%u / %u",progress.tally[m],task.target);
  pr(99,IVORY,"+%d C / +%d XP",taskCoins(stage),taskXP(stage));
 }
 keysBar("Next","Play");
}
// Each card answers one question. Rank gifts must be claimed separately.
// Contract and badge payouts are already credited to the trainer.
static void resultDraw(void){
 int page=tr.endPage,m=tr.mode,k=progress.tier[m];
 if(page==RESULT_CARD){
  prizeSky(tr.practice?"PRACTICE":sign[m],m);
  if(m==PROF)campOak(24,56);else redSprite(redWalk2,15,11);
  char line[24];
  if(schoolGame(m))snprintf(line,sizeof line,"%d/%d",tr.progress,examLength());
  else if(m==RUN)snprintf(line,sizeof line,"%d S",tr.runTicks/25);
  else snprintf(line,sizeof line,"%s",tr.passed?m==FISH?"LANDED":"PHOTO":m==FISH?"ESCAPED":"MISSED");
  int z=strlen(line)>7?1:2;
  rect(42,18,85,22,PAPER_INK);
  text(84-(int)strlen(line)*3*z,z==1?25:22,line,z,tr.passed||tr.practice?SUN:IVORY);
  prizePaper(43,tr.passed||tr.practice?0x97f3:0xfe73);
  if(schoolGame(m))pr(47,PAPER_INK,"%s / %s",leagueName(m,k),tr.practice?"CORRECT":tr.passed?"PASSED":"TRY AGAIN");
  else pr(47,PAPER_INK,"%s",leagueName(m,k));
  if(tr.passed&&!(schoolGame(m)&&tr.practice)&&tr.score<100000)
   pr(61,PAPER_INK,"%d PTS / %d STAMPS",tr.score,extras.trade.stamps);
  else pr(61,PAPER_INK,"SCORE %d",tr.score);
  if(schoolGame(m))pr(73,PAPER_INK,"BEST STREAK %d",tr.comboBest);
  else if(m==RUN)pr(73,PAPER_INK,"BEST %u GOAL %d",progress.seconds[k],outdoorTimeGoal(k));
  else pr(73,PAPER_INK,"%u/%d %s",progress.clears[m][k],outdoorQuota(m,k),m==FISH?"AT PIER":"PHOTOS");
  rect(9,83,110,1,0xc611);
  if(tr.practice){
   if(examReady(m,k))pr(88,PAPER_SEA,"EXAM OPEN %d/%d",passScore(k),schoolSize(k));
   else pr(88,PAPER_SEA,"FOR EXAM %u/%d",studiedNow(m,k),studyQuota(k));
  }else if(schoolGame(m))pr(88,PAPER_SEA,"PASS MARK %d/%d",examTarget(),examLength());
  else if(m==FISH&&k<8)pr(88,PAPER_SEA,"%d/%d SPECIES",pierCount(8),pierGoal[k+1]);
  else if(m==RUN)pr(88,PAPER_SEA,"%s",outdoorHint(m,k));
  else pr(88,PAPER_SEA,"%s",leagueMastered(m)?"MASTERED":leagueOpen(m,k+1)?"NEXT LEVEL OPEN":"KEEP GOING");
  int j=progress.board[m];
  if(j==7)pr(101,PAPER_RED,"%s",schoolGame(m)?"PASS MIXED EXAM":"CROWN / FINAL LEVEL");
  else if(j<7){
   char jobLine[28];
   int width=snprintf(jobLine,sizeof jobLine,"%s %u/%u",jobUnit(m,j),progress.tally[m],nextTask(m).target);
   pr(101,PAPER_RED,"%s%s",width>15?"":"JOB ",jobLine);
  }
  else pr(101,PAPER_RED,"ALL JOBS COMPLETE");
 }else{
  prizeSky(page==JOB_CLEAR?"CONTRACT CLEAR":page==GYM?"BADGE EARNED":page==RANK_EARNED?"PRIZE READY":page==MASTERY?"MASTERY":page==OPEN_LEVEL?"NEW CHALLENGE":page==HONOR?"NEW MEDAL":page==RANK_UP?"TRAINER RANK":page==TOUR_UP?"GRAND TOUR":"AREA OPEN",m);
  int stage=progress.board[m]?progress.board[m]-1:0;
  int icon=page==GYM?capi(leagueBadges()-1,0,7):page==JOB_CLEAR?stage:m;
  prizeSeal(icon,page==JOB_CLEAR&&!stage?m+1:0);
  prizePaper(48,SUN);
  switch(page){
  case JOB_CLEAR:
   pr(52,PAPER_INK,"%s",taskLabel(m,stage));
   pr(66,PAPER_SEA,"+%d COINS +%d XP",taskCoins(stage),taskXP(stage));
   pr(78,PAPER_INK,"%s",stage%2?"+2 FRUIT / +1 CANDY":"+2 SAFARI FRUIT");
   if(!stage){
    pr(90,PAPER_RED,"%s",decorBasicName(m+1));pr(101,PAPER_INK,"SAFARI ZONE > DECOR");
   }else{
    pr(90,PAPER_RED,"%d/8 JOBS DONE",stage+1);
    pr(101,PAPER_INK,"%s",stage%2?"CANDY > CARE MENU":"FRUIT > FEED");
   }break;
  case GYM:
   pr(52,PAPER_INK,"%s BADGE",emblemNames[icon]);pr(68,PAPER_SEA,"+100 COINS / +100 XP");
   pr(82,PAPER_INK,"JOB %d IN ALL GAMES",icon+1);pr(98,PAPER_RED,"%s",icon==7?"PRESTIGE AVAILABLE":"8 BADGES TO PRESTIGE");break;
  case RANK_EARNED:
   pr(52,PAPER_INK,"%s",gameRewardName(m,gameRank(m)+1));
   pr(67,PAPER_SEA,"GAME RANK %d",gameRank(m)+1);
   pr(80,PAPER_INK,"CONTRACTS > RANKS");pr(92,PAPER_RED,"%s",sign[m]);pr(102,PAPER_INK,"OPEN THEN CLAIM");break;
  case MASTERY:pr(52,PAPER_INK,"%s",sign[m]);pr(71,PAPER_SEA,"%s",leagueName(m,k));pr(94,PAPER_RED,"ALL LEVELS CLEARED");break;
  case OPEN_LEVEL:pr(52,PAPER_INK,"%s",leagueName(m,tr.oldCounts));pr(70,PAPER_SEA,"%s",sign[m]);pr(86,PAPER_INK,"CHOOSE BEFORE PLAY");pr(100,PAPER_RED,"%s",m==FISH?"PIER MENU":"LEVEL MENU");break;
  case HONOR:
   pr(52,PAPER_INK,"+10 COINS EACH");
   for(int i=0;i<4&&newMedal(i)>=0;i++)pr(67+i*11,PAPER_SEA,"%s",awards[newMedal(i)]);
   break;
  case RANK_UP:pr(52,PAPER_INK,"%s",grade[capi((rankNo()-1)/4,0,7)]);pr(70,PAPER_RED,"RANK %d",rankNo());pr(92,PAPER_SEA,"%u XP TO NEXT",120-book.xp%120);break;
  case TOUR_UP:pr(52,PAPER_INK,"%s",tr.prize?"TOUR COMPLETE":"LEG COMPLETE");pr(69,PAPER_SEA,"%s",tr.prize?"+85 COINS / +120 XP":"+15 COINS / +20 XP");pr(84,PAPER_INK,"%s",tr.prize?"+6 FRUIT / NEXT":"NEXT GAME");pr(98,PAPER_RED,"%s",sign[tourMode()]);break;
  case ZONE_UP:pr(52,PAPER_INK,"%s",zone[openZones()-1]);pr(72,PAPER_SEA,"%d AREAS OPEN",openZones());pr(94,PAPER_INK,"PICK AREA IN SAFARI");break;
  }
 }
 keysBar("Camp",resultNext(page)?"Next":"Done");
}
