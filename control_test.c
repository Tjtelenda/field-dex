// Independent host tests. Reuse the board fakes, never open a serial port or write snapshots.
#define main unused_research_test
#include "research_test.c"
#undef main
static void tapL(void){dexPress(true,1);}
static void tapR(void){dexPress(false,1);}
static void doubleR(void){dexPress(false,2);}
static void tripleR(void){dexPress(false,3);}
static void dexControls(void){
 openIndex();for(int i=0;i<homePos(1);i++)tapL();tapR();assert(page==15);
 openIndex();tapR();assert(page==0);
 enter(1025);tapL();assert(number==1);doubleR();assert(page==7&&choice==16);doubleR();assert(page==0);choice=7;page=7;tapR();assert(number==1025);
 for(int j=0;j<5;j++){assert(page==j);tapR();}assert(page==0);
 for(int k=0;k<20;k++){
  enter(25);tripleR();for(int j=0;j<20&&choice!=k;j++)tapL();assert(choice==k);
  render(0,NULL);tapR();
  int expected[]={0,1,0,5,0,0,0,0,0,6,0,8,9,SETTINGS,11,13,NAME_ENTRY,0,HOME,15};
  assert(page==expected[k]);standby=false;
 }
 quiet=false;
 digitsStart();tapR();tapR();tapL();tapL();tapR();for(int j=0;j<5;j++)tapL();tapR();
 assert(number==25&&page==0);
 optionIndex=0;optionCount=2;optionsId[0]=1;optionsId[1]=25;page=14;tapL();tapR();assert(number==25);
 for(int gameNo=1;gameNo<=53;gameNo++)for(int source=11;source<=12;source++){
  game=gameNo;page=source;step=3;locationIndex=0;tapR();assert(page==13);
  tapL();tripleR();assert(page==source&&game==gameNo&&step==3);
  tapR();tapR();assert(page==source&&game==gameNo&&step==3);
  tapR();doubleR();assert(page==source&&game==gameNo);tapR();tapL();tapR();assert(page==source&&game==gameNo%53+1&&step==0&&locationIndex==0);
  render(0,NULL);doubleR();assert(page==0);
 }
 puts("Controls: 20 actions, all 53 game picker routes and catches, cancel and wrap passed");
}
static void buttonSample(bool l,bool r,unsigned delta){
 leftHeld=l;rightHeld=r;simtime+=delta;assert(researchFrame(simtime));
}
static void physicalControls(void){
 initTest();runningGame=false;simtime=UINT32_MAX-1100;
 buttonSample(0,0,0);assert(tr.scene==CAMP);
 buttonSample(1,1,0);buttonSample(0,1,60);buttonSample(0,0,60);assert(tr.mode==GARDEN);
 buttonSample(0,1,10);buttonSample(1,1,50);buttonSample(1,0,60);buttonSample(0,0,60);assert(tr.mode==GARDEN&&tr.scene==CAMP);
 buttonSample(0,1,10);buttonSample(0,0,339);assert(tr.scene==BRIEF);
 press(true,1150);assert(tr.scene==CAMP);
 buttonSample(0,1,10);buttonSample(0,0,340);assert(tr.mode==GARDEN&&tr.scene==BRIEF);press(true,1150);
 for(int k=0;k<STATIONS;k++){campAt(k);press(true,70);assert(tr.mode==campNext(k,false));campAt(k);press(true,520);assert(tr.mode==campNext(k,true));}
 campAt(WALK);walkRequested=false;press(false,60);assert(walkRequested);walkRequested=false;
 campAt(GARDEN);press(false,50);garden.clock=299;int z=garden.z;
 press(false,80);assert(!garden.tour&&garden.z==z&&garden.depth==VISIT);
 press(true,1150);assert(garden.depth==BROWSE);
 press(false,1150);assert(tr.scene==CAMP);
 for(int l=0;l<2;l++){
  campAt(SAFARI);goBrief();liveStart();tr.stage=1;tr.lives=1;tr.age=16;
  buttonSample(l,!l,10);assert(tr.scene==REPORT);
  buttonSample(l,!l,1200);buttonSample(0,0,20);assert(tr.scene==REPORT);
  press(true,55);assert(tr.scene==CAMP);
 }
 assert(arrive(nativeArea[25],25));
 for(int m=RUN;m<=PROF;m++){
  colony.selected=0;campAt(m);press(false,50);press(true,50);
  assert(tr.scene==BRIEF&&tr.sel==1);
  press(false,50);assert(tr.picking&&tr.preview==1&&!colony.selected);
  press(true,1150);assert(tr.scene==BRIEF&&!tr.picking&&!colony.selected);
  press(true,50);press(false,50);press(false,50);
  assert(partnerSpecies()==25&&!tr.picking&&tr.sel==0);
  press(false,50);assert(tr.scene==LIVE);
 }
 puts("Controls: six partner menus, cancel, pick and play passed");
 campAt(RETURN);buttonSample(0,1,20);rightHeld=false;simtime+=50;assert(!researchFrame(simtime));
 puts("Controls: 15 station wrap, overlapping presses, held action through results, both camera keys, 339/340 ms, timer wrap, garden and WALK passed");
}
// Drive the game with actual button edges through feedback, award cards and Camp.
static void seasonControls(void){
 initTest();runningGame=true;resetPad(simtime);assert(researchFrame(simtime));progress.studied[studyLane(PROF)][0]=studyQuota(0);
 for(int run=0;run<3;run++){
  campAt(PROF);press(false,55);press(false,55);
  assert(tr.scene==LIVE&&tr.round==0);
  for(int i=0;i<schoolSize(0);i++){
   if(i==7){
    press(false,1150);assert(tr.scene==PAUSE);
    int clock=tr.clock,age=tr.age;
    for(int j=0;j<400;j++)researchTick();
    assert(age==tr.age&&tr.clock==clock);
    press(false,55);assert(tr.scene==LIVE&&tr.round==i);
   }
   int want=i<passScore(0)-(run<2)?tr.answer:(tr.answer+1)%3;
   for(int j=0;j<3&&tr.sel!=want;j++)press(true,55);
   assert(tr.sel==want);press(false,55);
   assert(tr.scene==REPORT&&tr.round==i+1);
   press(false,55);
   if(i+1<schoolSize(0))assert(tr.scene==LIVE);
  }
  assert(tr.scene==REPORT&&tr.endPage==RESULT_CARD&&tr.passed==(run==2));
  bool unlock=false;
  for(int i=0;i<12&&tr.scene==REPORT;i++){
   if(tr.endPage==OPEN_LEVEL)unlock=true;
   press(false,55);
  }
  assert(unlock==(run==2)&&tr.scene==CAMP&&tr.mode==PROF);
 }
 assert(progress.clears[PROF][0]==1&&leagueOpen(PROF,1));
 press(false,55);
 for(int i=0;i<4&&tr.sel!=3;i++)press(true,55);
 press(false,55);assert(tr.choosing);press(true,55);press(false,55);
 assert(!tr.choosing&&progress.tier[PROF]==1);
 assert(journalRead()&&progress.tier[PROF]==1&&progress.clears[PROF][0]==1);
 puts("PASS simulated buttons: two failed 10/15 attempts, 11/15 pass, pause, results, medals, camp, level unlock, selection and reload");
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;dexControls();physicalControls();seasonControls();return 0;
}
