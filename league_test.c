#define main ignore_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
static void scoreAll(void){
 memset(book.net,255,6);
 for(int k=0;k<8;k++)for(int m=0;m<6;m++){
  int start=book.missions;
  int top=leagueChoices(m)-1;
  for(int id=0;id<=top;id++){
   if(schoolGame(m))progress.studied[studyLane(m)][id]=studyQuota(id);
   if(progress.clears[m][id]<masteryQuota(m,id))progress.clears[m][id]=masteryQuota(m,id);
   if(m==RUN)progress.seconds[id]=outdoorTimeGoal(id);
  }
  progress.tier[m]=k==7?top:2;
  int n;
  for(n=0;progress.board[m]==k&&n<250;n++){
   campAt(m);tr.scene=LIVE;leagueBegin(m);
   tr.comboBest=10;tr.progress=schoolGame(m)?schoolSize(progress.tier[m]):10;
   tr.quizDone=schoolGame(m);tr.score=4000;tr.runTicks=outdoorTimeGoal(3)*25;
   tr.fightClean=90;fishGrams=5200;fishMM=3000;tr.steps=8;tr.bonusTime=1;tr.meters=1600;
   finishTrip(true);badges();
   assert(tr.scene==REPORT&&tr.passed);
   if(m==FISH){inputResearch(true);assert(tr.sel==1);}
   inputResearch(true);assert(tr.endPage==RESULT_CARD);
   int previous=0,count=0,award=0,completed=tr.contract;
   while(tr.scene==REPORT){
    assert(tr.endPage>previous&&++count<=10);previous=tr.endPage;researchDraw();
    if(tr.endPage==JOB_CLEAR)award++;
    inputResearch(true);
   }
   assert(award==completed);
   assert(tr.scene==CAMP);
  }
  assert(book.missions==start+1&&leagueBadges()==k+(m==5));
  assert(progress.board[m]==k+1&&!progress.tally[m]);
  assert(journalAppend()&&journalRead()&&progress.board[m]==k+1);
 }
}
static void selectorTests(void){
 initTest();
 for(int m=0;m<6;m++){
  campAt(m);goBrief();
  for(int j=0;j<4&&tr.sel!=3;j++)inputResearch(false);
  assert(tr.sel==3);inputResearch(true);assert(tr.choosing);
  for(int i=0;i<leagueChoices(m);i++){assert(tr.choice==i);researchDraw();inputResearch(false);}
  inputResearch(false);inputResearch(true);assert(!tr.choosing&&!progress.tier[m]);
  inputResearch(true);assert(tr.choosing);researchBack();assert(tr.scene==BRIEF&&!tr.choosing);
  inputResearch(true);inputResearch(true);assert(!tr.sel&&!tr.choosing);
  if(m==FISH){
   inputResearch(false);inputResearch(false);assert(tr.sel==4);inputResearch(true);
   assert(tr.records);researchDraw();researchBack();assert(!tr.records&&tr.scene==BRIEF);
  }
 }
 for(int m=0;m<6;m++)if(schoolGame(m)){
  for(int k=0;k<5;k++){
   assert(leagueOpen(m,k));progress.tier[m]=k;
   // A flawless short set cannot clear a difficulty.
   progress.studied[studyLane(m)][k]=studyQuota(k)-10;
   assert(!examReady(m,k));campAt(m);goBrief();inputResearch(true);assert(tr.practice);
   for(int j=0;j<10;j++){
    tr.sel=tr.answer;inputResearch(true);assert(tr.scene==REPORT);
    if(j!=9)inputResearch(true);
   }
   assert(tr.quizDone&&!progress.clears[m][k]&&examReady(m,k));
   inputResearch(true);assert(tr.endPage==RESULT_CARD);researchDraw();
   while(tr.scene==REPORT)inputResearch(true);
   for(int reps=0;reps<2;reps++){
    campAt(m);goBrief();inputResearch(true);
    for(int j=0;j<schoolSize(k);j++){
     tr.sel=(tr.answer+(j>=passScore(k)-1+reps))%3;inputResearch(true);assert(tr.scene==REPORT);
     if(j!=schoolSize(k)-1)inputResearch(true);
    }
    assert(tr.quizDone&&tr.passed==(reps>0));
    assert(progress.clears[m][k]==reps);
    inputResearch(reps%2);assert(tr.endPage==RESULT_CARD);
    while(tr.scene==REPORT)inputResearch(true);
    assert(tr.scene==CAMP);assert(openCount(m)==capi(k+1+(reps==1),1,5));
   }
  }
 }
}
static void studySweep(void){
 initTest();
 int answers=0,exam=0;
 for(int k=0;k<5;k++)for(int m=0;m<6;m++)if(schoolGame(m)){
  progress.tier[m]=k;assert(!examReady(m,k)&&leagueOpen(m,k));
  for(int set=0;set<studyQuota(k)/10;set++){
   campAt(m);goBrief();inputResearch(true);assert(tr.practice&&examLength()==10);
   for(int i=0;i<10;i++){
    tr.sel=(tr.answer+(i==1))%3;inputResearch(true);answers++;
    assert(studiedNow(m,k)==10*set+i+1);
    if(i<9)inputResearch(true);
   }
   assert(!progress.clears[m][k]&&tr.quizDone);
   if(set%4==0)assert(journalAppend()&&journalRead());
  }
  assert(examReady(m,k));campAt(m);goBrief();inputResearch(true);assert(!tr.practice);
  for(int i=0;i<schoolSize(k);i++){
   tr.sel=tr.answer;inputResearch(true);exam++;
   if(i+1<schoolSize(k))inputResearch(true);
  }
  assert(tr.quizDone&&tr.passed&&progress.clears[m][k]==1);
 }
 assert(answers==1620&&exam==720);
 printf("Full study sweep %d practice answers and %d exam questions, all fifteen levels\n",answers,exam);
}
static void crownTests(void){
 for(int m=0;m<6;m++){
  initTest();int top=leagueChoices(m)-1;
  progress.board[m]=7;
  if(schoolGame(m))progress.studied[studyLane(m)][top]=studyQuota(top);
  memset(book.net,255,6);
  for(int i=0;i<top;i++){
   progress.clears[m][i]=masteryQuota(m,i);
   if(m==RUN)progress.seconds[i]=outdoorTimeGoal(i);
  }
  assert(openCount(m)==top+1&&!leagueMastered(m));
  if(schoolGame(m)){
   progress.tier[m]=top;campAt(m);leagueBegin(m);tr.practice=true;
   tr.progress=10;tr.comboBest=10;tr.score=250;
   assert(taskGain((Task){TOTAL,10},m,true)==10&&taskGain((Task){STREAK,10},m,true)==10);
   assert(!taskGain((Task){ACCURATE,1},m,true)&&!taskGain((Task){MASTER,1},m,true)&&!taskGain((Task){PASS,1},m,true));
   leagueEnd(m,true);assert(!progress.tally[m]&&!leagueMastered(m));
  }
  for(int i=0;i<masteryQuota(m,top);i++){
   progress.tier[m]=top;campAt(m);leagueBegin(m);
   if(m==RUN)tr.runTicks=outdoorTimeGoal(top)*25;
   leagueEnd(m,true);assert((progress.board[m]==8)==(i+1==masteryQuota(m,top)));
  }
  assert(leagueMastered(m));progress.board[m]=7;progress.prestige=1;
  progress.tier[m]=top-1;campAt(m);leagueBegin(m);
  if(m==RUN)tr.runTicks=outdoorTimeGoal(top-1)*25;
  leagueEnd(m,true);assert(progress.board[m]==7&&!progress.tally[m]);
  progress.tier[m]=top;campAt(m);leagueBegin(m);leagueEnd(m,false);assert(!progress.tally[m]);
  for(int i=1;i<=1;i++){
   campAt(m);leagueBegin(m);if(m==RUN)tr.runTicks=outdoorTimeGoal(top)*25;
   leagueEnd(m,true);assert(progress.board[m]==8);
  }
 }
}
static void snapshots(void){
 initTest();
 book.charge[0]=1;book.missions=13;
 assert(journalAppend());
 // Simulate legacy profile with untouched bytes following the bookmark block.
 memset(lifeFlash+profileSlot*CSTRIDE+LEAGUE_START,255,sizeof(LeagueSave));
 assert(journalRead());researchInit(1122);
 int m=(book.missions*5+book.seed)%6;
 assert(progress.tally[m]==1&&nextTask(m).target==taskDeck[m][0].target+2);
 assert(journalAppend()&&journalRead()&&progress.tally[m]==1);
 int slot=profileSlot;
 assert(journalAppend()&&slot==profileSlot);
 progress.rounds[1]=789;assert(journalAppend()&&slot!=profileSlot);
 assert(journalRead()&&progress.rounds[1]==789);
 lifeFlash[profileSlot*CSTRIDE+LEAGUE_START+10]^=8;
 assert(journalRead()&&progress.rounds[1]==0&&progress.tally[m]==1);
 for(int j=1;j<=2;j++){
  progress.rounds[1]=2000;fault=j;assert(!journalAppend());fault=0;
  assert(journalRead()&&progress.rounds[1]==0);
 }
}
static void showcase(void){
 initTest();shots=fopen("private/league.raw","wb");assert(shots);
 campAt(PROF);goBrief();tr.sel=3;capture();inputResearch(true);inputResearch(false);capture();
 researchBack();tr.sel=0;progress.studied[studyLane(PROF)][0]=studyQuota(0);
 inputResearch(true);
 for(int i=0;i<schoolSize(0);i++){tr.sel=(tr.answer+(i==5))%3;inputResearch(true);if(i<schoolSize(0)-1)inputResearch(true);}
 badges();inputResearch(true);capture();inputResearch(true);capture();inputResearch(true);capture();
 campAt(QUEST);goBrief();capture();tr.sel=3;progress.board[3]=3;progress.tally[3]=1;capture();
 for(int m=0;m<6;m++)progress.board[m]=4;
 page=CARD;cardPage=1;cardDraw=trainerCard;dexPress(false,1);assert(cardPage==16);render(2,NULL);
 fwrite(display,1,sizeof display,shots);dexPress(false,1);assert(cardPage==1);
 for(int m=0;m<6;m++)progress.board[m]=8;
 tr.sel=6;capture();inputResearch(true);capture();
 campAt(FISH);goBrief();tr.sel=3;inputResearch(true);capture();
 campAt(RUN);goBrief();tr.sel=3;inputResearch(true);capture();
 campAt(QUEST);goBrief();tr.sel=PROF;progress.board[PROF]=7;
 for(int j=0;j<4;j++)progress.clears[PROF][j]=1;
 capture();tr.sel=FISH;progress.board[FISH]=7;capture();
 campAt(PROF);progress.tier[PROF]=4;goBrief();tr.sel=3;inputResearch(true);capture();
 tr.choosing=false;tr.scene=REPORT;tr.endPage=RESULT_CARD;progress.studied[studyLane(PROF)][4]=200;tr.progress=80;tr.score=1120;tr.comboBest=13;capture();
 fclose(shots);
}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 selectorTests();studySweep();crownTests();snapshots();initTest();scoreAll();
 campAt(QUEST);goBrief();tr.sel=6;inputResearch(true);assert(tr.stage);inputResearch(false);assert(leagueBadges()==8);
 League l=progress;Book b=book;eggStore.uses=3;inputResearch(true);inputResearch(true);
 assert(eggStore.uses==6&&!studiedNow(PROF,0));
 assert(progress.prestige==1&&!leagueBadges()&&!memcmp(&book,&b,sizeof b)&&!memcmp(progress.clears,l.clears,sizeof l.clears));
 assert(nextTask(RUN).target>taskDeck[RUN][0].target);scoreAll();assert(book.missions==96);
 for(int season=2;season<=5;season++){
  campAt(QUEST);goBrief();tr.sel=6;inputResearch(true);inputResearch(true);
  assert(progress.prestige==season&&!leagueBadges()&&journalAppend()&&journalRead());
  if(season<5)scoreAll();
  assert(book.missions==48*(season<5?season+1:5));
 }
 showcase();puts("PASS 240 contracts, 40 badges across five seasons, prestige, tiers, results, selector, torn save rollback and legacy quota");
}
