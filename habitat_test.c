// Host simulation of the actual UI, cry state, idle compositor and save journal.
// Optional raw RGB565 output argument for screenshots. No device access.
#define main priorResearch
#include "research_test.c"
#undef main
#include "main/panorama.h"
#include "main/idle_visit.h"
static void shot(void){
 drawGarden();
 if(shots)assert(fwrite(display,1,sizeof display,shots)==sizeof display);
}
static void showScene(int z,int tick){
 garden.z=z;tr.tick=tick;garden.depth=BROWSE;garden.tour=false;shot();
}
static void setup(void){
 initTest();onboardingDone=1;quiet=false;
 campAt(GARDEN);goBrief();garden.tour=false;garden.z=0;
}
static void people(void){
 setup();
 int set=0;for(int i=1;i<=MAX_PARTNERS;i++){
  Individual p=makeLife(25,i);
  int n=natureOf(&p);assert(n>=0&&n<7);
  unsigned r=palRoll(&p);p.species=26;assert(palRoll(&p)==r);
  assert(palGame(&p)<6&&palDecor(&p)>=1&&palDecor(&p)<=6&&palHour(&p)<4&&palFood(&p)<5);
  assert((n==PAL_ADVENTURE)==adventurous(&p));set|=1<<n;
 }
 assert(set==127);
 assert(arrive(0,1)&&arrive(0,133)&&arrive(0,25));
 colony.selected=3;Individual *p=atHome(0,0);
 garden.depth=VISIT;garden.focus=0;
 gardenPress(true);assert(garden.depth==CARE);
 while(garden.action!=9)gardenPress(false);
 shot();gardenPress(true);assert(garden.depth==PERSONALITY);shot();
 gardenPress(false);shot();gardenPress(false);shot();gardenPress(false);gardenPress(true);
 assert(garden.depth==TASTING);shot();
 garden.flavor=(palFood(p)+1)%5;unsigned berries=book.berry;
 gardenPress(true);assert(!palSeen(3,PAL_FOOD)&&book.berry+1==berries);
 gardenPress(true);p->age[0]=lifeTable[25][2];
 while(garden.flavor!=palFood(p))gardenPress(false);
 int b=p->bond;
 gardenPress(true);assert(palSeen(3,PAL_FOOD)&&book.berry+2==berries&&p->bond>=b+6);
 b=p->bond;gardenPress(true);gardenPress(true);assert(p->bond==b);shot();
 gardenPress(true);gardenPress(true);assert(garden.depth==TASTING&&!book.berry);
 garden.flavor=5;gardenPress(true);
 book.tides=12*palHour(p);colony.careAt=book.tides;
 progress.prestige=1;progress.decor[0]=palDecor(p);
 p->age[1]=lifeTable[25][3];carePartner(0,0,1);int f=palScore(1,3);assert(f>=4);
 carePartner(0,0,1);assert(f==palScore(3,1));partnerReward(palGame(p),8);
 carePartner(0,0,2);assert(extras.social[2]==31);gardenPress(false);shot();
 int prior=atHome(0,1)->bond;
 palGrow(2,3,36);assert(atHome(0,1)->bond==prior+2);palGrow(3,2,40);assert(atHome(0,1)->bond==prior+2);
 gardenPress(false);shot();gardenPress(true);assert(garden.depth==CARE);
 unsigned signature=palRoll(p);int points=palScore(2,3);
 colony.walking=lifeID(p);idleGrowth(1800);assert(points==palScore(2,3));colony.walking=0;
 pcDepositSlot(0);pcCommit();assert(storedInPC(p));idleGrowth(1800);assert(points==palScore(2,3));
 assert(seatMember(0,3));idleGrowth(1800);assert(palScore(2,3)>points&&palRoll(p)==signature);
 int value=palScore(2,3);assert(journalAppend());memset(extras.social,0,sizeof extras.social);
 assert(journalRead()&&palScore(3,2)==value&&extras.social[2]==31);
 palGrow(2,3,10);lifeFault=6;assert(!journalAppend());lifeFault=0;storageFault=false;
 assert(journalRead()&&palScore(3,2)==value);
 for(int j=1;j<=3;j++)for(int k=j+1;k<=3;k++)palGrow(j,k,90);
 book.tides=(book.tides/48)*48+2;
 colony.member[1].born=book.tides-2;colony.member[3].born=book.tides;
 int kinds=0;for(int j=0;j<21;j++){
  garden.depth=BROWSE;int t=j*220+70;PalScene a=palScene(0,3,t);
  if(!(kinds&(1<<a.kind)))showScene(0,t);
  kinds|=1<<a.kind;
 }
 // Test deliberately selected natures separately, including day and night.
 assert((kinds&62)==62);
 garden.z=0;garden.depth=BROWSE;garden.wait=0;
 colony.walking=lifeID(atHome(0,1));garden.cool=garden.cry=0;gardenCall(0,true);
 assert(garden.answer==2);for(int j=0;j<48;j++)gardenTick();
 for(int t=0;t<880;t++){PalScene a=palScene(0,3,t);if(a.kind)assert(a.a!=1&&a.b!=1);}
}
static void scenes(void){
 setup();unsigned signs=0,each[8]={0},hours[8]={0};
 for(int z=0;z<8;z++)assert(arrive(z,guestOf(z)));
 for(int h=0;h<4;h++)for(int z=0;z<8;z++){
  book.tides=12*h;showScene(z,101);
  uint32_t prev=rndState;Colony old=colony;FieldExtras oldExtra=extras;
  for(unsigned t=0;t<280;t+=7){clearing(z,t);panoramaDraw(z*10000+t*29);}
  assert(!memcmp(&old,&colony,sizeof old)&&!memcmp(&oldExtra,&extras,sizeof extras)&&prev==rndState);
 }
 for(unsigned cycle=0;cycle<40;cycle++){
  book.tides=cycle*12+5;
  int z=(cycle*5+cycle/8+book.seed)&7;
  int event=habitatEvent(z);assert(event>0&&event<=5);bool fresh=!(signs&(1<<(event-1)));signs|=1<<(event-1);each[z]|=1<<(event-1);hours[z]|=1<<dayPart();
  assert(!habitatEvent((z+1)%8));
  garden.z=z;garden.depth=BROWSE;gardenPress(true);assert(garden.depth==ENCOUNTER&&garden.branch==event-1);
  assert(!relicSpecies(garden.find)&&nativeArea[garden.find]==z);gardenPress(false);
  assert(habitatEvent(z)&&garden.depth==VISIT);
  for(int j=0;j<population(z)+4;j++)gardenPress(false);
  gardenPress(true);assert(garden.depth==ENCOUNTER);returnGarden();
  assert(enterIdleArea(false,true,z)&&garden.depth==ENCOUNTER);
  if(fresh)shot();
  unsigned n=colony.used,c=book.coins,b=book.berry;
  gardenPress(true);assert(garden.status>0&&!habitatEvent(z));
  if(event>=4)assert(colony.used==n+1);
  else assert(book.coins>c||book.berry>b);
  if(fresh)shot();
  n=colony.used;c=book.coins;b=book.berry;
  gardenPress(true);assert(garden.depth==VISIT&&colony.used==n&&book.coins==c&&book.berry==b);
  if(cycle==3)assert(journalAppend()&&journalRead()&&!habitatEvent(z));
  book.tides+=3;assert(!habitatEvent(z));
 }
 assert(signs==31);for(int i=0;i<8;i++)assert(each[i]==31&&hours[i]==15);
 setup();book.tides=5;int z=book.seed&7;
 assert(enterIdleArea(false,true,z));storageFault=true;gardenPress(true);assert(garden.status==-1&&habitatEvent(z));
 storageFault=false;gardenPress(false);assert(garden.depth==VISIT);
}
static void saturation(void){
 setup();colony.used=MAX_PARTNERS;
 for(int i=1;i<=MAX_PARTNERS;i++)colony.member[i]=makeLife(25,i);
 assert(seatMember(0,1)&&seatMember(0,2));
 for(int i=1;i<=PAL_PAIRS;i++)palGrow(i,i+1,1);
 palGrow(900,901,253);palGrow(901,900,8);assert(palScore(900,901)==255&&palScore(1,2)==1);
 assert(palScore(2,3)==0);profileReset();assert(!palScore(1,2)&&!palGet(PAL_END));
}
int main(int argc,char **argv){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 shots=argc>1?fopen(argv[1],"wb"):NULL;
 assert(panoramaInit());people();scenes();saturation();
 if(shots)fclose(shots);
 puts("PASS 7 personalities, discoveries, care, PC/travel, affection ledger, rollback, 32 light/area combos, 40 events and replay");
}
