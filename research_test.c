#include <assert.h>
#include <stdlib.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
static uint8_t data[ARCHIVE_SIZE],flashmem[65536];
static uint16_t display[16384];
typedef int esp_partition_t;
static bool rightHeld,leftHeld;
static int fault;
#define ESP_OK 0
static int esp_partition_read(const int *p,int addr,void *out,size_t n){
 assert(p&&addr>=0x3f0000&&addr+n<=0x400000);memcpy(out,flashmem+(addr-0x3f0000),n);return 0;
}
static int esp_partition_write(const int *p,int addr,const void *in,size_t n){
 assert(p&&addr>=0x3f0000&&addr+n<=0x400000);
 if(fault==1&&n==4)return 1;
 if(fault==2&&n>4)n=48;
 for(int i=0;i<n;i++)flashmem[addr-0x3f0000+i]&=((const unsigned char *)in)[i];
 return fault==2;
}
static int esp_partition_erase_range(const int *p,int addr,size_t n){
 assert(p&&addr>=0x3f0000&&addr+n<=0x400000&&addr%4096==0&&n==4096);
 memset(flashmem+(addr-0x3f0000),255,n);return 0;
}
static bool button(void){return rightHeld;}
static bool left_key(void){return leftHeld;}
static void flush(void){}
#include "main/research_port.h"
#include "main/dock.h"
static FILE *shots;
static void capture(void){researchDraw();fwrite(display,1,sizeof display,shots);}
static void initTest(void){
 static int part;archivePart=&part;
 memset(lifeFlash,255,sizeof lifeFlash);lifeFault=0;memset(flashmem,255,sizeof flashmem);book=(Book){0};storageFault=pending=false;fault=0;
 assert(journalRead());researchInit(384211);
}
static void journalTests(void){
 initTest();
 for(int i=0;i<500;i++){book.xp=i+1;pending=true;checkpoint();assert(!pending&&!storageFault);}
 book.xp=0;assert(journalRead()&&book.xp==500);
 for(fault=1;fault<=2;fault++){
  book.xp=999;assert(!journalAppend());assert(journalRead()&&book.xp==500);
 }
 fault=0;book.xp=701;assert(journalAppend());assert(journalRead()&&book.xp==701);
 flashmem[lastSlot*512+15]^=1;assert(journalRead()&&book.xp==500);
 flashmem[512*110]=42;assert(!journalRead());
 initTest();clockResearch();idleGrowth(61);assert(book.heat==1);idleGrowth(3600);assert(book.berry>=9);
 puts("500 save commits, wrap, torn data/commit, corruption, foreign contents, idle growth: OK");
}
static uint32_t simtime=1000;
static void press(bool left,int ms){
 rightHeld=!left;leftHeld=left;
 assert(researchFrame(simtime));
 for(int i=0;i<ms;i+=10){simtime+=10;assert(researchFrame(simtime));}
 rightHeld=leftHeld=false;simtime+=10;assert(researchFrame(simtime));simtime+=10;assert(researchFrame(simtime));
}
static void padTests(void){
 initTest();memset(progress.studied,1,sizeof progress.studied);assert(researchFrame(simtime));assert(tr.mode==GARDEN);
 press(true,490);assert(tr.mode==RUN);press(true,490);assert(tr.mode==DETECT);
 press(false,60);assert(tr.scene==BRIEF);
 press(false,60);assert(tr.scene==LIVE);
 press(true,50);assert(tr.sel==1);press(false,40);assert(tr.scene==REPORT);
 press(true,60);assert(tr.scene==CAMP);press(false,50);press(false,50);press(true,1150);assert(tr.scene==PAUSE);press(false,60);assert(tr.scene==LIVE);
 press(false,1150);assert(tr.scene==PAUSE);press(true,70);press(true,70);press(false,55);assert(tr.scene==CAMP);
 press(true,60);assert(tr.mode==BLITZ);press(false,50);press(true,50);assert(tr.scene==BRIEF&&tr.sel==2&&!book.blitzFree);
 press(false,50);assert(book.blitzFree);press(true,50);assert(tr.sel==3);press(true,50);assert(tr.sel==4);press(true,50);assert(!tr.sel);press(false,50);assert(tr.scene==LIVE);
 campAt(RUN);press(false,55);press(false,55);press(false,70);assert(tr.height>0);press(true,50);assert(tr.scene==PAUSE);
 campAt(SAFARI);press(false,50);press(false,50);press(true,60);assert(tr.dir==1);press(false,60);assert(tr.x==4);
 campAt(RUN);
 rightHeld=true;assert(researchFrame(simtime));simtime+=1200;assert(!researchFrame(simtime));rightHeld=false;
 puts("Physical button handler with fake GPIO and clock: OK");
}
static void quizTests(void){
 initTest();
 for(int g=0;g<=9;g++)for(int m=0;m<3;m++){
  book.filter=g;tr.mode=(int[]){DETECT,PROF,BLITZ}[m];liveStart();
  for(int i=0;i<1000;i++){
   if(g&&chart(tr.target)[18]!=g){fprintf(stderr,"bad %d mode %d id %d\n",g,tr.mode,tr.target);abort();}
   assert(tr.options[0]!=tr.options[1]&&tr.options[1]!=tr.options[2]&&tr.options[0]!=tr.options[2]);
   if(tr.mode==BLITZ)for(int j=0;j<3;j++)assert((chart(tr.target)[tr.options[j]]>=4)==(j==tr.answer));
   if(tr.mode==PROF)for(int j=0;j<3;j++)if(j!=tr.answer)assert((schoolValue(tr.kind,tr.target)<schoolValue(tr.kind,tr.options[j]))==tr.stage);
   if(tr.mode==DETECT)assert(tr.options[tr.answer]==tr.target);
   tr.sel=tr.answer;inputResearch(true);assert(tr.good);inputResearch(true);
   if(tr.quizDone){for(int q=0;q<16&&tr.scene==REPORT;q++)inputResearch(true);assert(tr.scene==CAMP);liveStart();}
  }
 }
 tr.mode=BLITZ;liveStart();for(int i=0;i<250;i++)researchTick();assert(tr.scene==REPORT&&tr.round==1&&!tr.progress);
 puts("30000 quiz cases across nine generation filters and national, timeout: OK");
}
static void playTests(void){
 initTest();book.xp=2200;
 for(int z=0;z<8;z++){
  book.biome=progress.tier[FISH]=z;assert(leagueOpen(FISH,z));
  for(int j=0;j<150;j++){
   tr.mode=SAFARI;liveStart();assert(zoneOf(tr.target)==z);
   while(!tr.stage){
    tr.dir=tr.tx>tr.x?1:tr.tx<tr.x?3:tr.ty>tr.y?2:0;inputResearch(true);
   }
   for(int i=0;i<16;i++)researchTick();inputResearch(false);assert(tr.good);
   tr.mode=FISH;liveStart();assert(progress.tier[FISH]==z&&tr.region==z);
   while(!tr.stage)researchTick();inputResearch(false);
   while(tr.scene==LIVE){if(tr.tension<39)inputResearch(false);researchTick();}assert(tr.good);
  }
  for(int i=0;i<5;i++)habitatAt(z);assert(book.garden[z]==5);
 }
 assert(tally(book.net,6)==48);
 for(int i=0;i<5000;i++){
  if(i%900==0){
   // Exercise a second cohort without losing the live egg or tray.
   memset(colony.member,0,sizeof colony.member);colony.used=colony.last=colony.selected=0;
   memset(colony.home,0,sizeof colony.home);memset(homeIndex,0,sizeof homeIndex);
  }
  warm(2000);campAt(EGG);goBrief();hatch();
  assert(pendingHatch&&tr.stage==LAB_REVEAL);tr.age=LAB_READY_AT;inputResearch(true);
  assert(!pendingHatch&&tr.stage==LAB_PICK);
 }
 assert(tally(book.species,8)==64);
 tr.mode=RUN;liveStart();
 for(int i=0;i<60000;i++){
  for(int j=0;j<5;j++)if(tr.ox[j]>=34&&tr.ox[j]<34+tr.speed*5&&tr.height==0)leap();
  researchTick();assert(tr.scene==LIVE);
 }
 assert(tr.progress>1500);printf("1200 fishing, 1200 trails, 5000 hatches, 40 gardens, %d auto-jumped obstacles OK\n",tr.progress);
 tr.mode=RUN;liveStart();for(int i=0;i<120;i++)researchTick();assert(tr.scene==REPORT);
}
static void campaignTests(void){
 initTest();int order[6]={0};
 for(int tour=0;tour<48;tour++){
  memset(order,0,sizeof order);
  for(int j=0;j<6;j++){
   int m=tourMode();assert(order[m]++==0);int n=tourTarget();
   rewards(m,1,n-1,0);assert(book.tourProgress==n-1);checkpoint();
   book.tourProgress=0;assert(journalRead()&&book.tourProgress==n-1);
   rewards(m,1,1,0);assert(book.tourProgress==0);checkpoint();
  }
  assert(book.journeys==tour+1);
 }
 for(int i=0;i<1025;i++)for(int j=0;j<3;j++)markSpecies(i+1);
 assert(indexed(3)==1025);pending=true;checkpoint();memset(&book,0,sizeof book);assert(journalRead()&&indexed(3)==1025);
 for(int i=0;i<4;i++){tr.sel=i;for(int j=0;j<8;j++)shop();assert(book.tools[i]==(i?3:1));}
 tr.mode=BLITZ;liveStart();int ticks=tr.clock;researchBack();for(int j=0;j<900;j++)researchTick();assert(tr.clock==ticks);
 tr.mode=RUN;liveStart();leap();researchTick();leap();researchTick();leap();assert(tr.jumps==2);
 printf("48 tours, 1025 three-star entries, upgrades, pause, double jump, %zu-byte save OK\n",sizeof(Entry));
}
static void drawTests(void){
 initTest();book.xp=2000;
 shots=fopen("research.raw","wb");assert(shots);
 campAt(RUN);tr.tick=41;capture();
 for(int z=0;z<8;z++){
  book.biome=z;tr.mode=RUN;liveStart();tr.meters=40;tr.tick=20;tr.ox[0]=72;tr.height=16;tr.jumps=1;capture();
 }
 tr.mode=DETECT;liveStart();capture();tr.mode=BLITZ;liveStart();capture();tr.mode=PROF;liveStart();capture();
 book.biome=1;tr.mode=FISH;liveStart();tr.stage=1;capture();tr.stage=2;capture();
 tr.mode=SAFARI;liveStart();capture();tr.stage=1;capture();
 tr.mode=EGG;goBrief();warm(2000);capture();hatch();tr.age=18;capture();labContinue();
 tr.mode=GARDEN;goBrief();book.garden[1]=5;capture();
 tr.mode=TOOLS;goBrief();capture();tr.mode=QUEST;goBrief();capture();tr.mode=ATLAS;goBrief();capture();
 tr.sel=1;tr.stage=13;badges();capture();tr.mode=RUN;liveStart();researchBack();capture();
 tr.mode=TOUR;goBrief();capture();tr.sel=1;capture();tr.sel=2;capture();
 tr.mode=ATLAS;goBrief();tr.sel=6;tr.stage=24;capture();
 tr.mode=RUN;goBrief();capture();liveStart();tr.score=730;tr.meters=1524;tr.progress=10;finishTrip(false);capture();
 fclose(shots);
 shots=fopen("index.raw","wb");number=25;openIndex();loggedCount=masterCount=0;usbHost=true;
 for(int k=0;k<3;k++){homeCursor=k;render(13,NULL);fwrite(display,1,sizeof display,shots);}
 campAt(DETECT);capture();liveStart();tr.target=25;tr.sel=tr.answer;quizAnswer(false);capture();tr.mode=ATLAS;goBrief();tr.sel=6;tr.stage=24;capture();
 campAt(RUN);goBrief();capture();campAt(FISH);goBrief();capture();campAt(SAFARI);goBrief();capture();
 fclose(shots);
 shots=fopen("dash.raw","wb");tr.mode=RUN;liveStart();tr.ox[0]=100;
 for(int i=0;i<200;i++){
  for(int j=0;j<5;j++)if(tr.ox[j]>=34&&tr.ox[j]<34+tr.speed*5&&!tr.height)leap();
  researchTick();capture();
 }
 fclose(shots);
 for(int i=0;i<50000;i++){
  if(i%160==0){campAt(dice(11));goBrief();}
  if(i%6==0)inputResearch(dice(2));researchTick();if(i%5==0)researchDraw();
 }
 puts("30 screens, 200 runner frames and 50k randomized ticks OK");
}
static void motionTests(void){
 initTest();
 int coverage[5]={0};
 for(int i=1;i<=988;i++){
  int id=residents[i];assert(ways[id]<5);
  coverage[ways[id]]++;
  if(ways[id]){
   assert(wing_start[id]);
   for(int j=0;j<4;j++)paintActor(wing_data+wing_start[id]-1,64,76,j,1);
  }
  if(nativeArea[id]==1)assert(ways[id]==2||ways[id]==3);
  if(ways[id]==4)assert(nativeArea[id]==7);
 }
 for(int j=0;j<5;j++)assert(coverage[j]>0);
 for(int n=1;n<=3;n++)for(int k=0;k<n;k++)for(int dx=-5;dx<=5;dx++){
  int x=meadowX(k,n,dx),y=meadowY(k,n);
  for(int j=-5;j<=5;j++){
   int c=islandMap[128*(y-14)+x+j];
   assert(((c>>5)&63)>2*(c>>11)&&((c>>5)&63)>2*(c&31));
  }
 }
 int set[][3]={{35,16,84},{173,396,41},{25,1,12},{129,98,226},{170,370,341},{393,54,418},{25,1,133},{25,1,133}};
 shots=fopen("private/motion.raw","wb");assert(shots);
 for(int r=0;r<8;r++){
  memset(homeIndex,0,sizeof homeIndex);campAt(GARDEN);goBrief();
  int z=garden.z=nativeArea[set[r][0]];
  for(int i=2;i>=0;i--)assert(arrive(z,set[r][i]));
  tr.tick=49;garden.tour=false;
  if(r==6){gardenCall(0,true);garden.wait=24;}
  if(r==7){garden.depth=VISIT;garden.focus=1;attention[0][1]=15;}
  capture();
 }
 fclose(shots);
 shots=fopen("private/flight.raw","wb");assert(shots);
 for(int r=0;r<8;r++){
  memset(homeIndex,0,sizeof homeIndex);campAt(GARDEN);goBrief();
  int z=garden.z=nativeArea[set[r][0]];
  for(int i=2;i>=0;i--)assert(arrive(z,set[r][i]));
  garden.tour=false;garden.next=2000;
  if(r==7){garden.depth=VISIT;garden.focus=1;attention[0][1]=15;}
  for(int f=0;f<80;f++){
   if(f==12&&r==6)gardenCall(0,true);
   if(f==36&&r==7){gardenPress(true);gardenPress(true);}
   capture();garden.cry=0;researchTick();researchTick();
  }
 }
 fclose(shots);
 puts("Checked all 988 movement assignments, aquatic placement, grass anchors and motion frames");
}
static void sceneTests(void){
 initTest();quiet=false;
 assert(nativeArea[25]==0&&nativeArea[129]==1&&!arrive(1,25));
 int want[8][3];
 shots=fopen("private/scenes.raw","wb");assert(shots);
 campAt(GARDEN);goBrief();
 for(int z=0;z<8;z++){
  int chosen=0;
  assert(frame_start[guestOf(z)]&&nativeArea[guestOf(z)]==z);
  for(int i=1;i<=988&&chosen<3;i++){
   int id=residents[i];if(nativeArea[id]==z&&id!=guestOf(z)&&chosen<2)want[z][2-chosen++]=id;
   if(chosen==2){want[z][0]=guestOf(z);chosen++;break;}
  }
  assert(chosen==3);
  for(int k=2;k>=0;k--)assert(arrive(z,want[z][k]));
  assert(!arrive(z,want[z][0]));
  garden.z=z;tr.tick=68;attention[z][1]=7;attention[z][2]=13;
  capture();
  for(int t=0;t<480;t++)clearing(z,t);
 }
 garden.z=0;garden.depth=VISIT;garden.focus=1;capture();
 inputResearch(true);capture();inputResearch(true);capture();
 assert(garden.depth==VISIT&&attention[0][1]==0);
 fclose(shots);
 assert(journalAppend());memset(homeIndex,0,sizeof homeIndex);assert(journalRead());
 for(int z=0;z<8;z++)for(int k=0;k<3;k++)assert(resident(z,k)==want[z][k]);
 assert(attention[7][2]==13);
 assert(journalAppend());flashmem[512*lastSlot+472]^=1;
 assert(journalRead()&&lastSeq==1);
 memset(flashmem+460,255,48);assert(journalRead()&&lastSeq==1);
 initTest();quiet=false;campAt(GARDEN);goBrief();
 Book before=book;
 for(int i=0;i<2400;i++){researchTick();garden.cry=0;}
 assert(garden.z==0&&!memcmp(&book,&before,sizeof before)&&!pending);
 runningGame=true;resetPad(simtime);researchFrame(simtime);garden.clock=299;
 press(false,60);assert(garden.z==0&&garden.depth==VISIT&&!garden.tour);
 press(true,1150);assert(garden.depth==BROWSE);
 press(true,60);assert(garden.z==1);
 press(true,1150);assert(tr.scene==CAMP);
 runningGame=false;
 campAt(GARDEN);goBrief();assert(arrive(0,25)&&arrive(0,1));
 garden.tour=false;gardenCall(0,true);assert(garden.cry);
 int first=garden.cry;garden.cry=0;
 for(int t=0;t<40;t++)researchTick();
 assert(garden.cry&&garden.cry!=first);
 garden.cry=0;
 for(int t=0;t<60;t++)researchTick();
 garden.next=1;researchTick();assert(garden.cry);garden.cry=0;
 quiet=true;
 for(int t=0;t<4000;t++){researchTick();assert(!garden.cry);}
 quiet=false;idleGrowth(10800);assert(attention[0][0]==12);
 garden.depth=VISIT;garden.focus=0;gardenPress(true);
 assert(garden.action==desire(0,0));gardenPress(true);assert(!attention[0][0]);
 gardenPress(true);garden.action=3;gardenPress(true);assert(garden.depth==PC_CONFIRM);gardenPress(false);
 assert(population(0)==2);
 gardenPress(true);garden.action=3;gardenPress(true);assert(garden.depth==PC_CONFIRM);gardenPress(true);
 assert(population(0)==1);
 for(int step=0;step<20000;step++){
  if(tr.scene!=BRIEF){campAt(GARDEN);goBrief();}
  if(step%17==0)researchBack();else if(step%3==0)inputResearch(dice(2));
  researchTick();researchDraw();garden.cry=0;
 }
 campAt(RUN);
 puts("All 8 scenes, 24 active slots, migration, idle/press race, social calls, mute and care OK");
}
static void habitatChecks(void){
 initTest();
 int seen[1026]={0};
 for(int i=0;i<442;i++){int n=eggSpecies(i);assert(frame_start[n]&&!seen[n]++);}
 for(int i=1;i<=988;i++){
  assert(frame_start[residents[i]]);
  for(int j=0;j<4;j++)residentDraw(residents[i],64,80,j,2);
 }
 motionTests();sceneTests();
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;
 assert(!dockUpdate(0,false)&&idleSleep(false,30000,false)&&!idleSleep(false,29999,false));
 assert(dockUpdate(100,true)&&dockUpdate(2599,false)&&!dockUpdate(2600,false));
 assert(!idleSleep(true,600000,false)&&idleSleep(true,0,true));
 assert(dockUpdate(UINT32_MAX-20,true)&&dockUpdate(20,false)&&!dockUpdate(2500,false));
 for(int i=1;i<=1025;i++)assert(miniature(i,1,1)>0);
 puts("Dock idle, manual sleep, disconnect grace, clock wrap, 1025 thumbnails OK");
 habitatChecks();journalTests();padTests();quizTests();playTests();campaignTests();drawTests();return 0;
}
