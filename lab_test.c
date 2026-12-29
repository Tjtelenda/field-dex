// Production input, drawing and persistence over the in-memory board doubles.
#define main previous_tests
#include "research_test.c"
#undef main
static int named;
static void onName(int slot){assert(slot==pendingHatch);named=slot;assert(journalAppend());}
static void L(void){inputResearch(false);researchDraw();}
static void R(void){inputResearch(true);researchDraw();}
static void setup(void){initTest();campAt(EGG);goBrief();assert(eggStore.uses==3&&labCount()==1);}
static void saved(void){
 assert(journalAppend());memset(&eggStore,0,sizeof eggStore);memset(&colony,0,sizeof colony);
 assert(journalRead());researchInit(82456);campAt(EGG);goBrief();
}
static void legacy(void){
 setup();book.heat=incubationMinutes(colony.egg.species);colony.walking=lifeID(&colony.egg);
 uint64_t id=colony.walking;eggStore=(EggStore){0};labInitialize(true);
 assert(eggStore.uses==3&&eggStore.boost[0]==2&&eggBoosted()&&book.heat==eggNeed());
 assert(id==lifeID(&colony.egg)&&wlAway(&colony.egg));saved();
 assert(id==lifeID(&colony.egg)&&book.heat==eggNeed()&&eggStore.uses==3&&eggBoosted());
}
static void rewardTest(void){
 setup();int eggs=0,charges=0;
 for(int i=0;i<10000;i++){
  int m=i%6;campAt(m);eggStore.uses=0;
  rewards(m,4,1,1);
  if(tr.labPrize==1){eggs++;assert(labCount()==2);eggStore.egg[1]=(Individual){0};}
  else if(tr.labPrize==2){charges++;assert(eggStore.uses==3);}
 }
 assert(eggs>=600&&eggs<1000&&charges>=130&&charges<370);
 printf("Prizes in 10,000 simulated wins with capacity: %d egg, %d incubator\n",eggs,charges);
}
static void rack(void){
 setup();uint64_t first=lifeID(&colony.egg);int oldNeed=eggNeed();
 assert(oldNeed>=360&&oldNeed<=1080&&labFindEgg());
 R();assert(tr.stage==LAB_TOOLS);R();assert(tr.stage==LAB_BOOST);L();assert(eggStore.uses==3);
 R();R();assert(eggStore.uses==2&&eggCanWalk()&&!labEquip());
 R();assert(walkRequested&&wlPreferred==first);walkRequested=false;
 colony.walking=first;assert(!labActivate(1));warm(2000);hatch();assert(!pendingHatch&&!colony.used);
 colony.walking=0;book.heat=0;
 labOpen();L();R();uint64_t second=lifeID(&colony.egg);assert(first!=second&&eggStore.active==1&&!eggCanWalk());
 idleGrowth(600);assert(book.heat==10&&eggStore.heat[0]==30);saved();
 assert(lifeID(&colony.egg)==second&&book.heat==10&&labHeat(0)==30);
 idleGrowth(300);saved();assert(book.heat==15&&labHeat(0)==45);
 while(labFindEgg()){}
 assert(labCount()==8);for(int i=0;i<8;i++)for(int j=0;j<i;j++)assert(lifeID(labEgg(i))!=lifeID(labEgg(j)));
 idleGrowth(18*3600);saved();assert(book.heat==eggNeed());
 hatchNaming=onName;R();assert(tr.stage==LAB_REVEAL&&storedInPC(&colony.member[1])&&pendingHatch==1);
 assert(!labDiscovered(0)&&labDiscovered(1)&&labCount()==7);
 assert(lifeID(&colony.member[1])==second&&lifeID(&colony.egg)!=second);
 for(int i=0;i<80;i++){researchTick();researchDraw();}
 L();assert(tr.age==0);R();assert(!named);R();assert(named==1&&tr.stage==LAB_EXTERNAL);
 saved();assert(pendingHatch==1&&tr.stage==LAB_REVEAL&&tr.age>=LAB_READY_AT);
 labReturn();hatchNaming=NULL;saved();assert(!pendingHatch&&labCount()==7);
 for(int i=0;i<7;i++){assert(book.heat==eggNeed());R();R();R();assert(!pendingHatch&&tr.stage==LAB_PICK);}
 assert(colony.used==8&&labCount()==1&&colony.egg.serial==9&&eggStore.uses==2);
 for(int i=0;i<8;i++)assert(labDiscovered(i));
 assert(!labDiscovered(8));saved();assert(colony.used==8&&labCount()==1);
}
static void labRenderTest(char *target){
 setup();FILE*f=target?fopen(target,"wb"):NULL;
 for(int i=1;i<6;i++)assert(labFindEgg());
 for(int j=0;j<4;j++){
  tr.tick=6;researchDraw();if(f)fwrite(display,1,sizeof display,f);R();
 }
 labOpen();warm(2000);R();
 for(int i=0;i<80;i++){
  researchDraw();if(f)fwrite(display,1,sizeof display,f);researchTick();
 }
 if(f)fclose(f);
 for(int i=0;i<442;i++){
  int id=eggSpecies(i);
  assert(frame_start[id]&&labNeed(id)>=360&&labNeed(id)<=1080);
  tr.catchId=id;tr.stage=LAB_REVEAL;tr.age=50;
  for(int j=0;j<2;j++){tr.tick=j*8;colony.member[colony.last].flags=j;researchDraw();}
 }
}
int main(int argc,char **argv){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);fb=display;rom=data;
 legacy();rewardTest();rack();labRenderTest(argc>1?argv[1]:NULL);
 puts("Lab: legacy heat and walk ID, 8 slots, passive/boost, staged naming reload, PC, out-of-order log, 442 normal and shiny renders passed");
 return 0;
}
