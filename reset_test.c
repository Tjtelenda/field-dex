#define main ignore_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/story.h"
static unsigned tick,mode;
static unsigned now(void){return tick;}
static void waitSim(int ms){
 tick+=ms;assert(tick<18000);
 rightHeld=mode&&((tick>=100&&tick<220)||(tick>=500&&tick<(mode==1?3440:3800)));
 leftHeld=mode==2&&tick>=1800&&tick<2100;
}
#define WAIT(ms) waitSim(ms)
#include "main/reset.h"
int main(int argc,char **argv){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();onboardingDone=1;assert(journalAppend());resetAction=resetDialog;
 if(argc==2){
  f=fopen(argv[1],"rb");assert(f&&fread(lifeFlash,1,sizeof lifeFlash,f)==sizeof lifeFlash&&fread(flashmem,1,sizeof flashmem,f)==sizeof flashmem);fclose(f);
  assert(journalRead()&&onboardingDone);researchInit(384211);openIndex();setupStory();assert(page==HOME);
 }
 uint32_t before=checkBytes(lifeFlash,sizeof lifeFlash),journal=checkBytes(flashmem,sizeof flashmem);
 for(mode=0;mode<4;mode++){
  tick=0;settingsOpen(HOME);for(int i=0;i<10;i++)clicks(1);assert(settingRow==10);clicks(2);assert(journalRead());
  if(mode<3)assert(lastSlot>=0&&onboardingDone&&before==checkBytes(lifeFlash,sizeof lifeFlash)&&journal==checkBytes(flashmem,sizeof flashmem));
 }
 assert(lastSlot<0&&!onboardingDone);
 for(unsigned i=0;i<sizeof lifeFlash;i++)assert(lifeFlash[i]==255);
 for(unsigned i=0;i<sizeof flashmem;i++)assert(flashmem[i]==255);
 book=(Book){0};researchInit(1234);openIndex();setupStory();assert(page==STORY&&story.state==S_PROF&&!colony.used&&eggStore.uses==3&&labCount()==1);
 puts("PASS timeout, short hold, L cancellation, confirmed reset and blank profile");
}
