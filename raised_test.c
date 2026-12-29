#define main unused_research_test
#include "research_test.c"
#undef main
static void resetRoster(void){
 memset(&colony,0,sizeof colony);memset(homeIndex,0,sizeof homeIndex);memset(attention,0,sizeof attention);
 colony.careAt=book.tides;
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 rom=data;fb=display;initTest();
 assert(sizeof(Individual)==32&&sizeof(Colony)==30864);
 int finals=0;
 for(int j=1;j<=988;j++){
  int id=residents[j],z=nativeArea[id];resetRoster();
  assert(arrive(z,id));colony.selected=1;Individual *p=partner();
  p->flags=0xe1;assert(!raised(p)&&!storedInPC(p)&&!seatMember(z,1));
  int unit=lifeUnit(p);assert(unit>0&&lifeNext(p)==unit&&lifeProgress(p)==0);
  for(int k=0;k<3;k++)carePartner(z,0,k);
  assert(!careCount(p)&&p->xp==0);book.tides+=600;
  carePartner(z,0,0);partnerReward(0,4);carePartner(z,0,2);
  assert(careCount(p)==3&&!raised(p));
  assert(p->xp>=16);p->flags=0xe1;p->bond=0;
  p->xp=unit*(RAISE_LEVEL-1)-1;assert(lifeNext(p)==1&&lifeProgress(p)==unit-1);
  checkRaised(p);assert(!raised(p));p->age[0]=500;
  colony.walking=lifeID(p);carePartner(z,0,0);assert(!raised(p)&&p->age[0]==500);
  assert(!awardXP(p,3)&&lifeNext(p)==1);
  colony.walking=0;assert(awardXP(p,1)==1);
  assert(!careCount(p)&&p->age[0]==500&&lifeLevel(p)==30);
  assert(lifeNext(p)==(growTo[id][0]?unit:0));
  awardXP(p,UINT32_MAX);
  assert(lifeLevel(p)==(growTo[id][0]?100:30)&&!lifeNext(p));
  assert(raised(p)==(!growTo[id][0])&&(p->flags&0xe1)==0xe1);
  if(raised(p))finals++;
 }
 resetRoster();assert(arrive(nativeArea[1],1));colony.selected=1;
 Individual *baby=partner();baby->bond=96;
 idleGrowth(3600);assert(baby->xp==1);idleGrowth(10800);assert(baby->xp==2);
 baby->xp=0;book.tides=baby->born;
 for(int t=0;t<240;t++)idleGrowth(60);
 assert(baby->xp==2);
 carePartner(nativeArea[1],0,0);assert(baby->xp==9);
 carePartner(nativeArea[1],0,0);assert(baby->xp==9);
 baby->bond=160;partnerReward(0,4);assert(baby->xp==15);
 offstage(nativeArea[1],0);assert(!awardXP(baby,100));idleGrowth(3600);assert(baby->xp==15);
 resetRoster();int z=nativeArea[2];assert(arrive(z,2));colony.selected=1;
 Individual *p=partner();uint64_t uid=lifeID(p);p->flags=1;
 book.tides+=600;book.coins=1000;
 for(int a=0;a<3;a++)carePartner(z,0,a);
 for(int i=0;i<140;i++)partnerReward(i%6,10);
 assert(!raised(p)&&advanceResident(z,0,3)&&raised(p)&&raisedCount()==1&&raisedSpecies(3));
 int xp=p->xp,gamesPlayed=p->games;
 book.tides+=100;partnerReward(0,16);assert(p->xp==xp&&p->games==gamesPlayed+1&&raised(p));
 offstage(z,0);assert(storedInPC(p)&&!partnerSpecies());int age=needAge(p,0);
 book.tides+=4000;assert(needAge(p,0)==age);assert(journalAppend()&&journalRead());
 assert(raised(p)&&raisedCount()==1&&storedInPC(p)&&lifeID(p)==uid&&needAge(p,0)==age);
 colony.walking=uid;assert(!seatMember(z,1));colony.walking=0;
 assert(seatMember(z,1)&&!storedInPC(p)&&needAge(p,0)==age&&partnerShiny());
 book.tides+=20;assert(needAge(p,0)==age+20);
 assert(arrive(z,3)&&!raised(atHome(z,0))&&raised(atHome(z,1))&&raisedCount()==1);
 // A pre-Prestige Raichu stays a Raichu and retains its raised star.
 resetRoster();z=nativeArea[26];assert(arrive(z,26));colony.selected=1;p=partner();
 p->xp=29*lifeUnit(p);checkRaised(p);uid=lifeID(p);
 progress.prestige=0;assert(raised(p)&&journalAppend()&&journalRead());
 assert(partnerSpecies()==26&&raised(partner())&&lifeID(partner())==uid&&!progress.prestige);
 progress.prestige=1;assert(journalAppend()&&journalRead()&&progress.prestige==1);
 assert(partnerSpecies()==26&&raised(partner())&&lifeID(partner())==uid);
 printf("988 species, %d final forms, evolution, care, sticky completion, duplicate species, XP stop, PC + watch freezes and save passed\n",finals);
}
