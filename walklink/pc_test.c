// Host-only integration checks with real journal, RAM flash and mocked buttons.
#define main original_main
#include "../research_test.c"
#undef main
#include "../main/walk_adapter.h"
static void verifyPC(int z){
 int home=0;bool seen[MAX_PARTNERS+1]={false};
 for(int k=0;k<3;k++){
  int index=colony.home[z][k];if(!index){assert(!resident(z,k));continue;}
  assert(index<=colony.used&&!seen[index]&&home==k);
  assert(lifeID(atHome(z,k))&&resident(z,k)==atHome(z,k)->species);
  seen[index]=true;home++;
 }
 for(int i=1;i<=colony.used;i++)assert(storedInPC(&colony.member[i])==!seen[i]);
 WlEntry roster[25];assert(wlRoster(roster)==(unsigned)home);
 for(int j=1;j<=home;j++){
  assert(roster[j-1].id==lifeID(atHome(z,j-1)));
  for(int i=0;i<j-1;i++)assert(roster[i].id!=roster[j-1].id);
 }
}
static void startPC(int z){
 garden.z=z;garden.depth=VISIT;garden.focus=0;pcOpen();assert(pc.mode==0);
}
static void firstPC(void){
 for(int i=0;i<12&&garden.depth==PC_WITHDRAW;i++)pcPress(true);
 assert(garden.depth==PC_CONFIRM);
}
static void stressPC(void){
 initTest();
 int id=26,z=nativeArea[id];
 for(int i=1;i<=5;i++){assert(recruitResident(id)==i);if(i==1)assert(!seatMember(z,i));}
 colony.selected=1;verifyPC(z);
 Individual *traveler=&colony.member[3],*stored=&colony.member[4];
 traveler->flags=stored->flags=1|4|8|16;
 traveler->xp=stored->xp=100000;
 traveler->bond=stored->bond=200;
 assert(fullyEvolved(traveler)&&!raisedCount());
 uint64_t walking=lifeID(&colony.member[3]);
 assert(wlCommit((WlBinding){walking,1,0},0,0));assert(journalRead());
 assert(wlAwaySlot(z,0)&&partner()==&colony.member[1]);
 checkRaised(traveler);checkRaised(stored);assert(!raisedCount());
 book.tides+=300;assert(needAge(traveler,0)==0&&needAge(stored,0)==0);
 settleCare();assert(!traveler->age[0]&&!stored->age[0]);
 garden.z=z;pcDepositSlot(0);assert(garden.depth==PC_HOME&&!pc.out);
 pcPress(false);pcPress(true);assert(pc.slot!=0);pcPress(true);
 assert(garden.depth==PC_CONFIRM);
 // Simulate the selected seat becoming unavailable right before confirmation.
 pc.slot=0;pc.out=colony.home[z][0];pcPress(true);
 assert(garden.depth==PC_HOME&&wlAwaySlot(z,0));verifyPC(z);
 for(int test=0;test<2;test++){
  startPC(z);pcPress(true);assert(garden.depth==PC_DEPOSIT);
  for(int k=0;k<6;k++){assert(pc.slot!=0);pcPress(false);}
  assert(pc.slot==1||pc.slot==2);
  if(pc.slot==2)pcPress(false);
  assert(pc.slot==1);pcPress(true);assert(garden.depth==PC_WITHDRAW);
  firstPC();pcPress(test!=0);
  assert(wlAwaySlot(z,0)&&colony.selected==1);verifyPC(z);
  if(!test)assert(colony.home[z][1]==2&&storedInPC(&colony.member[5]));
  else assert(colony.home[z][1]==5&&storedInPC(&colony.member[2]));
 }
 assert(journalAppend()&&journalRead());verifyPC(z);
 assert(wlCommit((WlBinding){walking,1,750},walking,750));
 assert(!wlAwaySlot(z,0)&&colony.member[3].steps==750);
 checkRaised(traveler);assert(raisedCount()==1&&raised(traveler)&&!raised(stored));
 colony.selected=3;partnerReward(1,200);assert(traveler->xp==100000);
 colony.selected=1;
 startPC(z);pcPress(false);pcPress(true);assert(garden.depth==PC_DEPOSIT);
 for(int i=0;i<3&&pc.slot!=0;i++)pcPress(false);
 assert(pc.slot==0);pcPress(true);assert(garden.depth==PC_CONFIRM);pcPress(true);
 assert(storedInPC(&colony.member[3])&&!wlTraining());
 assert(journalAppend()&&journalRead());verifyPC(z);
 uint64_t next=lifeID(&colony.member[1]);
 assert(wlCommit((WlBinding){next,2,0},walking,200));
 assert(colony.member[3].steps==750&&wlAway(&colony.member[1]));
 assert(!partnerSpecies());assert(!seatMember(z,1));assert(!advanceResident(z,1,26));startPC(z);pcPress(true);assert(pcIndex()==4);
 pcPress(false);assert(pcIndex()==3);firstPC();pcPress(true);
 assert(!storedInPC(&colony.member[3])&&colony.member[3].steps==750);
 assert(wlAway(&colony.member[1]));verifyPC(z);
 assert(wlRecall()&&journalRead()&&partner()==&colony.member[1]);
 assert(raisedCount()==1&&raised(traveler)&&traveler->flags==31&&stored->flags==29);
 assert(raisedSpecies(id)&&!raised(stored)&&storedInPC(stored));
}
static void capacity(void){
 initTest();int id=26,z=nativeArea[id];
 while(roomForGuest())assert(recruitResident(id));
 assert(colony.used==MAX_PARTNERS-442-GUEST_TOTAL&&!recruitResident(id));
 while(colony.used<MAX_PARTNERS){
  int i=++colony.used;
  colony.member[i]=makeLife(id,0x80000000u|(unsigned)i);
 }
 assert(!recruitResident(id)&&!hatchResident(colony.egg.species));
 assert(journalAppend()&&journalRead()&&colony.used==MAX_PARTNERS);verifyPC(z);
 for(int n=0;n<MAX_PARTNERS-3;n++){
  startPC(z);pcPress(true);pcPress(true);assert(garden.depth==PC_WITHDRAW);
  for(int q=100;q>0;q/=10){
   assert(pc.span==q);
   for(int press=0;press<n/q%10;press++)pcPress(false);
   pcPress(true);
  }
  assert(garden.depth==PC_CONFIRM&&pc.in==MAX_PARTNERS-n);
  pcPress(false);assert(garden.depth==PC_WITHDRAW);
 }
 startPC(z);pcPress(true);pcPress(true);assert(garden.depth==PC_WITHDRAW);
 firstPC();pcPress(true);assert(!storedInPC(&colony.member[MAX_PARTNERS]));
 lifeFault=2;assert(!journalAppend());lifeFault=0;
 assert(journalRead()&&storedInPC(&colony.member[MAX_PARTNERS]));verifyPC(z);
 startPC(z);pcPress(true);pcPress(true);firstPC();pcPress(true);
 assert(journalAppend()&&journalRead()&&!storedInPC(&colony.member[MAX_PARTNERS]));verifyPC(z);
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 rom=data;fb=display;
 stressPC();capacity();
 puts("PASS watch, PC swap, duplicate species, raised flags, cancel, 957 reserves, torn save recovery");
}
