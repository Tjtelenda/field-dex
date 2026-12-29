#define main original_main
#include "research_test.c"
#undef main
#include "main/walk_adapter.h"
// Rebuild the pre-profile v3 log using its actual envelope, no new fields.
static void legacy(int first,int next,bool fish){
 initTest();assert(!onboardingDone&&starterIndex==0&&!pendingHatch);
 assert(recruitResident(25)==1);book.heat=incubationMinutes(colony.egg.species)/2;
 colony.walking=lifeID(&colony.egg);colony.trip=3;colony.credited=123;
 strcpy(trainerName,"ASH");
 if(fish)assert(catchRecord(130,600,22000));
 uint32_t crc=checkBytes((const uint8_t*)&colony,sizeof colony);
 for(int k=0;k<2;k++){
  int loc=k?next:first;assert(storeColony(loc,crc));
  Block b;memset(&b,255,sizeof b);b.entry.magic=JMAGIC;b.entry.sequence=k+1;b.entry.data=book;
  b.entry.checksum=checkBytes(b.raw,sizeof(Entry)-4);
  b.words[118]=loc;b.words[119]=crc;b.raw[484]=0x54;
  memcpy(b.raw+485,trainerName,NAME_SIZE+1);
  catchStamp(b.raw+496);b.raw[502]=0x47;b.raw[503]=3;
  b.words[126]=checkBytes(b.raw,504);b.words[127]=JCOMMIT;
  assert(validSlot(&b)&&jwrite(k,0,&b,sizeof b));
 }
 uint32_t a=checkBytes(lifeFlash+first*CSTRIDE,CSTRIDE),b=checkBytes(lifeFlash+next*CSTRIDE,CSTRIDE);
 memset(trainerName,0,sizeof trainerName);assert(journalRead()&&onboardingDone&&profileSlot==-1);
 assert(!strcmp(trainerName,"ASH")&&starterIndex==0&&trainerChoice==0);
 assert(catchBest(130).grams==(fish?22000:0));
 researchInit(384211);assert(eggBoosted()&&eggStore.uses==3&&wlAway(&colony.egg));
 assert(journalAppend()&&profileSlot>=11&&lastColony<11);
 assert(checkBytes(lifeFlash+first*CSTRIDE,CSTRIDE)==a&&checkBytes(lifeFlash+next*CSTRIDE,CSTRIDE)==b);
 assert(journalRead()&&colony.trip==3&&colony.credited==123&&wlAway(&colony.egg));
 assert(setNickname(1,"SPARK")&&journalAppend()&&journalRead());
 assert(checkBytes(lifeFlash+next*CSTRIDE,CSTRIDE)==b);
 assert(!strcmp(nickname(1),"SPARK")&&catchBest(130).grams==(fish?22000:0));
}
static void profiles(void){
 initTest();assert(!onboardingDone&&profileSlot==-1&&!nickname(1)[0]);
 assert(!setNickname(0,"NO")&&!setNickname(961,"NO")&&!setNickname(1,"012")&&!setNickname(1,"ABCDEFGHIJK"));
 for(int i=1;i<=960;i++)assert(setNickname(i,i&1?"ABCDEFGHIJ":"SEED-A"));
 assert(recruitResident(25)==1);trainerChoice=1;starterIndex=1;onboardingDone=1;
 memset(dexProfile.options,15,6);
 while(labCount()<8)assert(labFindEgg());
 assert(labActivate(4)&&labEquip());assert(labActivate(2)&&labEquip());
 assert(journalAppend());int loc=profileSlot;assert(loc>=11&&loc<=13);
 for(int i=0;i<6;i++){
  idleGrowth(60);assert(journalAppend()&&profileSlot==loc&&journalRead());
  assert(labHeat(4)==(i+1)*3&&labHeat(0)==i+1&&labHeat(2)==(i+1)*3);
 }
 assert(eggStore.active==2&&eggStore.uses==1&&labCount()==8);
 assert(dexProfile.options[5]==15&&starterIndex==1&&trainerChoice==1&&onboardingDone);
 for(int i=1;i<=960;i++)assert(!strcmp(nickname(i),i&1?"ABCDEFGHIJ":"SEED-A"));
 for(lifeFault=4;lifeFault<=6;lifeFault++){
  assert(setNickname(1,"LOST")&&!journalAppend()&&journalRead());
  assert(!strcmp(nickname(1),"ABCDEFGHIJ")&&profileSlot==loc);
 }
 lifeFault=0;
 for(fault=1;fault<=2;fault++){
  assert(setNickname(1,"LOST")&&!journalAppend()&&journalRead());
  assert(!strcmp(nickname(1),"ABCDEFGHIJ")&&profileSlot==loc);
 }
 fault=0;
 for(int i=0;i<160;i++){
  uint32_t old=checkBytes(lifeFlash+profileSlot*CSTRIDE,CSTRIDE);
  int keep=profileSlot;trainerChoice=i%2;colony.member[1].xp++;
  assert(journalAppend()&&journalRead()&&trainerChoice==i%2);
  assert(keep!=profileSlot&&profileSlot>=11&&lastColony<11);
  assert(old==checkBytes(lifeFlash+keep*CSTRIDE,CSTRIDE));
 }
 assert(setNickname(1,"FINAL")&&journalAppend());
 lifeFlash[profileSlot*CSTRIDE+PROFILE_START+15]^=1;
 assert(journalRead()&&!strcmp(nickname(1),"ABCDEFGHIJ"));
 WlEntry roster[25];assert(wlRoster(roster)==2&&!strcmp(roster[1].name,"ABCDEFGHIJ"));
 uint64_t id=roster[0].id;assert(wlCommit((WlBinding){id,1,0},0,0));
 assert(!labActivate(1)&&journalRead()&&wlAway(&colony.egg));
 warm(2000);assert(wlRoster(roster)==2&&wlCommit((WlBinding){id,1,500},id,500));
 assert(labActivate(1)&&journalAppend()&&journalRead()&&!eggBoosted());
 assert(wlRoster(roster)==1&&!roster[0].egg);
 assert(wlCommit((WlBinding){roster[0].id,2,0},id,800));
 assert(labEgg(2)->steps==500&&wlRecall()&&labActivate(2));
 hatch();assert(pendingHatch&&journalAppend()&&journalRead()&&pendingHatch==2);
 assert(lifeID(&colony.member[2])==id&&storedInPC(&colony.member[2]));
 labOpen();labContinue();assert(!pendingHatch&&journalAppend()&&journalRead()&&!pendingHatch);
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 for(int i=0;i<14;i++)legacy(i,(i+1)%14,i%2);
 profiles();
 printf("PASS 14 legacy rotations, 960 names, 8 eggs, idle projection, options, 160 wraps, sidecar tears, journal fallback, watch return, pending hatch. Metadata %zu bytes\n",sizeof dexProfile+sizeof eggStore);
}
