#define main other_main
#include "research_test.c"
#undef main
static void runPaths(void){
 for(int diff=0;diff<4;diff++){
  assert(outdoorOpen(RUN,diff));
  progress.tier[RUN]=diff;
  if(diff<3)assert(!outdoorOpen(RUN,diff+1));
  int goal=outdoorTimeGoal(diff);assert((goal==(int[]){60,120,180,300}[diff]));
  campAt(RUN);liveStart();tr.runTicks=25*goal-1;finishTrip(false);
  if(diff<3)assert(!outdoorOpen(RUN,diff+1));
  campAt(RUN);liveStart();tr.ox[0]=82;tr.tick=33;if(diff==3){tr.kindRun[0]=4;tr.oy[0]=28;}capture();
  int mask=0;
  for(int i=0;i<80000;i++){
   for(int j=0;j<5;j++){
    if(tr.ox[j]>=34&&tr.ox[j]<34+tr.speed*5&&!tr.height)leap();
    mask|=1<<tr.kindRun[j];
   }
   researchTick();
   if(tr.scene!=LIVE){fprintf(stderr,"collision tier %d at %d after %d\n",diff,i,tr.meters);abort();}
   if(!(i%130))researchDraw();
  }
  if(diff==3)assert(mask==31);
  for(int i=0;i<500&&tr.scene==LIVE;i++)researchTick();
  assert(tr.scene==REPORT&&tr.passed&&progress.seconds[diff]>=goal);
  int n=outdoorQuota(RUN,diff);assert((n==(int[]){3,5,8,12}[diff]));
  for(int c=1;c<n;c++){
   assert(!outdoorMastered(RUN));if(diff<3)assert(!outdoorOpen(RUN,diff+1));
   assert(progress.clears[RUN][diff]==c);
   campAt(RUN);liveStart();tr.runTicks=goal*25;finishTrip(false);assert(tr.passed);
  }
  assert(progress.clears[RUN][diff]==n);if(diff==3)assert(outdoorMastered(RUN));
 }
}
static void castAll(void){
 assert(!pierCount(8));
 for(int z=0;z<8;z++){
  assert(outdoorOpen(FISH,z));
  progress.tier[FISH]=z;
  campAt(FISH);liveStart();tr.age=23;tr.tick=33;capture();
  int n=0;
  assert(outdoorQuota(FISH,z)==3*(z+1));
  assert((pierGoal[z+1]==(int[]){3,7,12,17,22,28,34,42}[z]));
  for(int k=z+1;k<9;k++)assert(!outdoorOpen(FISH,k));
  while(pierCount(z)<6||progress.clears[FISH][z]<outdoorQuota(FISH,z)){
   assert(++n<200);
   campAt(FISH);liveStart();int id=tr.catchId;
   assert(tr.region==z);
   if(id>=48){assert(id==48+z);continue;}
   assert(id/6==z&&id%6<3+pierCount(z));
   int before=pierCount(8);
   bool fresh=recordFish(id);
   assert(pierCount(8)==before+fresh);
   finishTrip(true);
   assert(outdoorOpen(FISH,z+1)==(pierGoal[z+1]<=pierCount(8)&&progress.clears[FISH][z]>=outdoorQuota(FISH,z)));
   for(int k=z+2;k<9;k++)assert(!outdoorOpen(FISH,k));
   assert(!outdoorMastered(FISH));
  }
 }
 assert(pierCount(8)==48&&outdoorOpen(FISH,8));
 progress.tier[FISH]=8;
 int ids[56]={0};
 for(int j=0;j<25000;j++){
  campAt(FISH);liveStart();
  ids[tr.catchId]++;
  if(!j){tr.age=24;capture();}
  recordFish(tr.catchId);
  if(j<36){
   assert(!outdoorMastered(FISH));finishTrip(true);
   assert(outdoorMastered(FISH)==(j==35));
  }
 }
 for(int i=0;i<56;i++)assert(ids[i]);
 assert(pierCount(8)==56);
 campAt(FISH);goBrief();tr.choosing=true;tr.choice=8;capture();tr.choosing=false;
 while(tr.sel!=4)inputResearch(false);
 inputResearch(true);assert(tr.records);capture();
 inputResearch(false);capture();
 for(int i=0;i<8;i++){
  assert(tr.cursor==i+1);inputResearch(true);
  for(int j=0;j<7;j++){
   assert(tr.stage==i+1&&tr.cursor==j);
   if(i==0&&j==0)capture();
   researchDraw();inputResearch(false);
  }
  inputResearch(true);assert(!tr.stage&&tr.cursor==i+1);inputResearch(false);
 }
 assert(tr.cursor==9);inputResearch(true);capture();
 assert(tr.stage==9);
 int actual=0,expected=0;
 for(int i=0;i<18;i++){actual|=1<<tr.cursor;researchDraw();inputResearch(false);}
 for(int j=0;j<56;j++){
  const uint8_t *r=record(shoalDex[j]);expected|=1<<r[3];if(r[4]<18)expected|=1<<r[4];
 }
 assert(expected==actual);
 inputResearch(true);assert(tr.cursor==9);
 inputResearch(false);inputResearch(true);assert(!tr.records);
 inputResearch(true);assert(tr.records);researchBack();assert(!tr.records&&tr.scene==BRIEF);
}
static void safariPaths(void){
 for(int tier=0;tier<4;tier++){
  assert(outdoorOpen(SAFARI,tier));progress.tier[SAFARI]=tier;
  assert((outdoorQuota(SAFARI,tier)==(int[]){8,16,28,45}[tier]));
  for(int j=0;j<outdoorQuota(SAFARI,tier);j++){
   assert(!outdoorMastered(SAFARI));
   if(tier<3)assert(!outdoorOpen(SAFARI,tier+1));
   campAt(SAFARI);liveStart();assert(tr.steps==16-2*tier);
   while(!tr.stage){
    tr.dir=tr.tx>tr.x?1:tr.tx<tr.x?3:tr.ty>tr.y?2:0;
    inputResearch(true);assert(tr.scene==LIVE);
   }
   while(abs(safariSweep()-48)>3)researchTick();
   if(!j)capture();
   inputResearch(true);assert(tr.good);
  }
 }
}
int main(){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();shots=fopen("private/outdoors.raw","wb");assert(shots);
 campAt(RUN);tr.tick=54;capture();goBrief();capture();
 runPaths();castAll();safariPaths();
 assert(outdoorMastered(SAFARI)&&outdoorMastered(RUN)&&outdoorMastered(FISH));
 assert(progress.clears[FISH][8]==36);
 assert(journalAppend());League copy=progress;memset(&progress,0,sizeof progress);assert(journalRead());
 assert(!memcmp(&progress,&copy,sizeof copy));assert(pierCount(8)==56);
 fclose(shots);
 // Verify that a full trophy case can't bypass an earlier prerequisite.
 for(int m=0;m<6;m++)if(m==RUN||m==FISH||m==SAFARI){
  progress.clears[m][0]=0;
  assert(!outdoorMastered(m));assert(!outdoorOpen(m,3));progress=copy;
 }
 // The first and last pier must each demand both requirements. 
 catchReset();memset(book.net,0,6);
 for(int i=0;i<=42;i++){
  for(int k=1;k<=8;k++)assert(outdoorOpen(FISH,k)==(i>=pierGoal[k]));
  if(i<42)book.net[i/8]|=1u<<(i%8);
 }
 assert(outdoorMastered(FISH));
 shots=fopen("private/outdoor-gates.raw","wb");assert(shots);
 for(int j=0;j<3;j++){
  int m=(int[]){RUN,FISH,SAFARI}[j];progress=copy;
  if(m==FISH){memset(book.net,0,6);book.net[0]=1;}
  progress.clears[m][0]=1;
  campAt(m);goBrief();tr.choosing=true;tr.choice=0;capture();tr.choice=1;capture();
  if(m==FISH)memset(book.net,255,6);progress=copy;tr.choice=outdoorChoiceCount(m)-1;progress.clears[m][tr.choice]--;capture();progress=copy;capture();
 }
 fclose(shots);puts("PASS 320k runner ticks, 4 routes, 8 piers + Great Lake, 56 species and type records, 4 Safari levels, persistence");
}
