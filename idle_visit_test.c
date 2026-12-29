#define main orig_main
#include "research_test.c"
#undef main
#include "main/panorama.h"
#include "main/idle_visit.h"
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();panoramaInit();openIndex();assert(!enterIdleArea(false,true,2));onboardingDone=1;
 for(int t=0;t<80000;t+=40){
  int z=prominentArea(t),current=t/10000;
  assert(z==(current+(panoramaOffset(t)>=64))%8);
  openIndex();assert(!enterIdleArea(true,false,z)&&page==HOME);
  assert(!enterIdleArea(true,true,z)&&page==HOME);
  assert(enterIdleArea(false,true,z)&&page==15&&runningGame&&tr.scene==BRIEF&&tr.mode==GARDEN&&!garden.tour&&garden.depth==VISIT&&garden.z==z);
 }
 assert(!enterIdleArea(false,true,-1));
 campAt(PROF);goBrief();liveStart();researchBack();
 assert(tr.scene==PAUSE&&idleResumeGame()&&!enterIdleArea(false,true,2));
 inputResearch(true);tr.sel=tr.answer;inputResearch(true);assert(tr.scene==REPORT);
 assert(idleResumeGame()&&!enterIdleArea(false,true,2)&&tr.round==1);puts("PASS wake, visit, tie, wrap, chord, onboarding and all 2000 timestamps");
}
