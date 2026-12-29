#define main baseline
#include "research_test.c"
#undef main
static void unlock(int m){
 int top=leagueChoices(m)-1;
 memset(book.net,255,6);book.xp=2000;
 for(int k=0;k<=top;k++){
  progress.clears[m][k]=masteryQuota(m,k);
  if(schoolGame(m))progress.studied[studyLane(m)][k]=studyQuota(k);
  if(m==RUN)progress.seconds[k]=outdoorTimeGoal(k);
 }
 assert(leagueMastered(m)&&awardReady(m));
}
static void claim(int m,int rank){
 assert(gameRank(m)==rank-1&&awardReady(m));
 campAt(QUEST);goBrief();for(int i=0;i<RANK_FIRST+m;i++)inputResearch(false);
 assert(tr.sel==RANK_FIRST+m);
 inputResearch(true);assert(tr.stage==RANK_PREVIEW&&tr.choice==rank);
 storageFault=true;inputResearch(true);
 assert(tr.stage==RANK_BLOCKED&&gameRank(m)==rank-1);storageFault=false;inputResearch(true);inputResearch(true);
 // Never grant arbitrary previews, and never grant twice.
 inputResearch(false);inputResearch(true);assert(!tr.stage&&gameRank(m)==rank-1);
 inputResearch(true);inputResearch(true);assert(tr.stage==RANK_GRANTED&&gameRank(m)==rank);
 inputResearch(true);assert(!tr.stage&&gameRank(m)==rank);
 assert(!progress.track[m]&&!grantGameRank(m,rank));
 assert(journalAppend()&&journalRead()&&gameRank(m)==rank);
}
static void rankRuns(void){
 for(int m=0;m<6;m++){
  assert(!awardReady(m));
  unlock(m);claim(m,1);
  for(int r=2;r<=5;r++){
   int turns=0;
   while(!awardReady(m)){
    assert(turns<60);
    int k=0;
    switch(m){
    case RUN:k=r==2?turns%4:r-2;break;
    case FISH:k=r==2||r==4?turns%8:8;break;
    case SAFARI:k=r==3?turns%4:r==2?1:r==4?2:3;book.biome=turns%8;break;
    case DETECT:k=r==3?turns%5:r==2?2:4;break;
    case PROF:k=r==4?turns%5:r==2?3:4;break;
    case BLITZ:k=r==4?turns%5:r==2?2:4;break;
    }
    progress.tier[m]=k;
    campAt(m);goBrief();inputResearch(true);assert(tr.scene==LIVE&&!tr.practice);
    if(m==RUN){
     int duration=k==3?365:k==2?215:outdoorTimeGoal(k)+3;
     for(int t=0;t<duration*25;t++){
      for(int j=0;j<5;j++)if(tr.ox[j]>=34&&tr.ox[j]<34+tr.speed*5&&!tr.height)leap();
      researchTick();assert(tr.scene==LIVE);
     }
     for(int tick=0;tick<500&&tr.scene==LIVE;tick++)researchTick();
    }else if(m==FISH){
     while(!tr.stage)researchTick();inputResearch(false);
     for(int t=0;t<1800&&tr.scene==LIVE;t++){
      if(t%4==0&&tr.fightPhase!=REEL_BURST&&tr.tension<tr.pullLow+9)inputResearch(false);
      researchTick();
     }
    }else if(m==SAFARI){
     while(!tr.stage){
      tr.dir=tr.tx>tr.x?1:tr.tx<tr.x?3:tr.ty>tr.y?2:0;
      inputResearch(true);assert(tr.scene==LIVE);
     }
     while(abs(safariSweep()-48)>3)researchTick();
     inputResearch(true);
    }else{
     for(int i=0;i<schoolSize(k);i++){
      tr.sel=tr.answer;inputResearch(true);assert(tr.scene==REPORT);
      if(!tr.quizDone)inputResearch(true);
     }
    }
    assert(tr.scene==REPORT);turns++;
   }
   assert(tr.prizeReady);
   printf("Game %d rank %d playable in %d rounds\n",m,r,turns);fflush(stdout);claim(m,r);
  }
  assert(!awardReady(m));
 }
}
static void rankPreview(void){
 initTest();campAt(QUEST);goBrief();
 for(int i=0;i<6;i++)inputResearch(false);
 inputResearch(true);assert(tr.stage==5);
 for(int i=0;i<5;i++){if(i==0||i==2||i==4)capture();inputResearch(false);}
 inputResearch(true);assert(!tr.stage);
 inputResearch(false);assert(tr.sel==7);capture();inputResearch(true);
 for(int i=1;i<=5;i++){assert(tr.choice==i);capture();inputResearch(false);}
 inputResearch(true);assert(!gameRank(RUN));
 unlock(RUN);inputResearch(true);capture();inputResearch(true);capture();inputResearch(true);
 for(int i=0;i<3;i++)inputResearch(false);
 inputResearch(true);inputResearch(false);inputResearch(false);capture();
 inputResearch(true);inputResearch(false);inputResearch(false);inputResearch(true);for(int i=0;i<4;i++)inputResearch(false);capture();
 inputResearch(true);inputResearch(false);assert(tr.sel==13);capture();
 inputResearch(false);assert(tr.sel==14);capture();inputResearch(false);assert(!tr.sel);
 for(int m=0;m<6;m++)progress.ranks[m]=5;
 progress.prestige=5;tr.sel=14;capture();
}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();assert(researchFrame(simtime));campAt(QUEST);goBrief();
 press(true,480);assert(tr.sel==6);press(true,410);assert(tr.sel==7);
 press(true,700);assert(tr.sel==13);press(true,550);assert(!tr.sel);
 press(true,75);assert(tr.sel==1);press(true,1150);assert(tr.scene==CAMP);
 initTest();progress.ranks[BLITZ]=1;progress.tier[BLITZ]=2;
 book.blitzFree=true;gameChallenge(BLITZ,true);assert(!progress.track[BLITZ]);
 book.blitzFree=false;tr.practice=true;gameChallenge(BLITZ,true);assert(!progress.track[BLITZ]);
 tr.practice=false;gameChallenge(BLITZ,true);assert(progress.track[BLITZ]==1);
 progress.ranks[FISH]=2;progress.tier[FISH]=8;tr.fightClean=69;gameChallenge(FISH,true);
 assert(!progress.track[FISH]);tr.fightClean=70;gameChallenge(FISH,true);assert(progress.track[FISH]==1);
 progress.ranks[RUN]=1;progress.tier[RUN]=0;gameChallenge(RUN,true);gameChallenge(RUN,true);
 assert(rankValue(RUN,2)==1);memset(progress.board,8,sizeof progress.board);
 campAt(QUEST);goBrief();tr.sel=6;inputResearch(true);inputResearch(true);
 assert(progress.prestige==1&&journalAppend()&&journalRead()&&rankValue(RUN,2)==1);
 initTest();rankRuns();
 for(int m=0;m<6;m++){
  progress.prestige=5;progress.ranks[m]=3;assert(!legendaryDecorUnlocked(19));
  progress.ranks[m]=4;assert(legendaryDecorUnlocked(19)&&!legendaryDecorUnlocked(20));
  progress.ranks[m]=5;
 }
 for(int n=0;n<=5;n++){
  progress.prestige=n;
  assert(legendaryDecorUnlocked(19)==(n>=3)&&legendaryDecorUnlocked(20)==(n==5));
 }
 shots=fopen("private/ranks.raw","wb");assert(shots);rankPreview();fclose(shots);
 puts("PASS 30 claims, save reload, six games playable, 5 global previews, locked and repeat rejection");
}
