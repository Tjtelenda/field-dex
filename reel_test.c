// Offline gameplay tests. Exercise the same 40ms input/tick functions used by AIPI.
#include <assert.h>
#include <stdlib.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
#include "main/expedition.h"
static uint8_t data[ARCHIVE_SIZE];
static void cast(int z){
 book.biome=progress.tier[FISH]=z;campAt(FISH);liveStart();
 assert(tr.scene==LIVE&&tr.catchId>=0&&tr.catchId<FISH_COUNT);
 assert(tr.fightPower>=1&&tr.fightPower<=5&&tr.fightStyle>=0&&tr.fightStyle<=3);
 assert(tr.catchId<FISH_REGULAR?tr.catchId/6==z:tr.catchId-FISH_REGULAR==z);
 assert(fishMM&&fishGrams&&tr.catchSize);
}
static void bite(void){
 while(!tr.stage)researchTick();
 assert(tr.stage==1&&tr.timer>=16);inputResearch(false);assert(tr.stage==2);
}
static void failures(void){
 cast(0);inputResearch(false);assert(!tr.good&&tr.scene==REPORT);
 cast(0);while(tr.scene==LIVE)researchTick();assert(!tr.good&&!strcmp(tr.title,"MISSED BITE"));
 cast(0);bite();while(tr.scene==LIVE)researchTick();assert(!tr.good&&!strcmp(tr.title,"SLACK LINE"));
 cast(0);bite();while(tr.scene==LIVE){inputResearch(false);researchTick();}assert(!tr.good&&!strcmp(tr.title,"LINE SNAPPED"));
 cast(0);bite();tr.timer=1;researchTick();assert(!tr.good&&!strcmp(tr.title,"GOT AWAY"));
 assert(!book.wins[FISH]&&!tally(book.net,6)&&!catchDirty());
}
static void odds(void){
 int count[2]={0},tries=96000;
 for(int n=0;n<2;n++){
  memset(book.net,n?255:0,sizeof book.net);
  for(int k=0;k<tries;k++){cast(k%8);count[n]+=tr.catchId>=FISH_REGULAR;}
 }
 assert(count[0]>840&&count[0]<1160&&count[1]>2700&&count[1]<3300);
 printf("Seeded rare rolls: %d/%d before, %d/%d after local completion\n",count[0],tries,count[1],tries);
 memset(book.net,0,sizeof book.net);
}
static void wins(void){
 int hits[FISH_COUNT]={0},phaseMask=0,styles=0,total=0,cleans=0;
 for(int j=0;j<6400;j++){
  cast(j%8);bite();
  int id=tr.catchId;
  if(!j){
   int left=tr.timer;researchBack();
   for(int i=0;i<50;i++)researchTick();
   assert(tr.timer==left&&tr.scene==PAUSE);inputResearch(true);
  }
  for(int tick=0;tr.scene==LIVE;tick++){
   assert(tick<500&&tr.pullLow>0&&tr.pullHigh<100&&tr.pullLow<tr.pullHigh&&tr.fightTicks>0);
   phaseMask|=1<<tr.fightPhase;styles|=1<<tr.fightStyle;
   if(tick%5==0&&tr.fightPhase!=REEL_BURST&&tr.tension<tr.pullLow+9)inputResearch(false);
   researchTick();
  }
  assert(tr.good&&tr.progress==tr.goal&&tr.fightClean>0&&tr.fightClean<=100);
  total+=tr.fightTime;cleans+=tr.fightClean;
  assert(tr.newFind==!hits[id]);hits[id]++;
  assert(catchBest(shoalDex[id]).mm>=fishMM&&catchBest(shoalDex[id]).grams>=fishGrams);
  assert(!tr.sel);inputResearch(true);assert(tr.sel==1&&tr.scene==REPORT);
  if(!j){inputResearch(true);assert(tr.scene==REPORT&&tr.endPage==RESULT_CARD);for(int p=0;p<10&&tr.scene==REPORT;p++)inputResearch(true);assert(tr.scene==CAMP);}
 }
 for(int i=0;i<FISH_COUNT;i++)assert(hits[i]);
 assert(phaseMask==15&&styles==15&&tally(book.net,6)==48);
 printf("All %d species, 6400 catches with 200 ms response checks, mean %d ticks, %d%% in zone\n",FISH_COUNT,total/6400,cleans/6400);
 campAt(ATLAS);goBrief();tr.sel=2;
 for(int k=0;k<FISH_COUNT+1;k++){assert(tr.stage==k);inputResearch(false);}
 assert(!tr.stage);
}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 rom=data;researchInit(384211);failures();odds();wins();return 0;
}
