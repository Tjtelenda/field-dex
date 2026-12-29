#define main ignore_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/story.h"
#include "main/tour.h"
static void scenePic(void){render(4,0);fwrite(display,1,sizeof display,shots);}
static void typeA(void){dexPress(false,1);dexPress(false,1);for(int i=0;i<5;i++)dexPress(true,1);dexPress(false,1);}
int main(){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;cardDraw=trainerCard;
 shots=fopen("private/story.raw","wb");assert(shots);
 initTest();setupInfoTour();setupStory();assert(page==STORY&&story.state==S_PROF);scenePic();clicks(2);scenePic();clicks(2);assert(story.pos==2);scenePic();clicks(2);assert(story.pos==3);scenePic();for(int i=4;i<OAK_PAGES;i++){clicks(2);assert(story.pos==i);scenePic();}clicks(2);assert(story.state==S_ART);scenePic();clicks(1);scenePic();clicks(2);assert(page==NAME_ENTRY);scenePic();typeA();assert(!strcmp(trainerName,"A")&&story.state==S_READY);scenePic();clicks(2);
 for(int i=0;i<10;i++){assert(story.state==S_QUIZ);if(i<2)scenePic();clicks(2);}
 assert(story.state==S_MATCH);scenePic();clicks(2);assert(story.state==S_NICK);scenePic();clicks(1);assert(story.state==S_DONE&&starterIndex==1&&partnerSpecies()==story.id&&colony.used==1);scenePic();
 assert(journalRead()&&trainerChoice==1&&onboardingDone&&starterIndex==1);
 clicks(2);assert(page==STORY&&story.state==S_OFFER);scenePic();
 clicks(2);assert(page==INFO_TOUR&&info.app==0);scenePic();dexPress(false,2);assert(page==HOME);
 storyStep(S_OFFER);clicks(1);assert(page==HOME&&colony.used==1);
 setupStory();assert(page==HOME);homeCursor=3;clicks(2);scenePic();openIndex();homeCursor=5;clicks(2);assert(page==SETTINGS);scenePic();
 for(int i=0;i<4;i++)clicks(1);assert(settingRow==4);clicks(2);scenePic();assert(showTour(false,80,31000)&&!showTour(false,15,31000)&&!showTour(false,80,60000));assert(idleLimit(true,70)==60000&&idleLimit(false,15)==15000);
 assert(journalAppend()&&journalRead()&&dexProfile.options[2]==1);
 campAt(EGG);goBrief();warm(2000);labInput(true);assert(pendingHatch==2);tr.age=60;labInput(true);assert(story.state==S_NICK&&page==STORY);
 assert(journalRead()&&pendingHatch==2);setupStory();assert(story.slot==2);clicks(2);assert(nameForPartner);typeA();assert(story.state==S_DONE&&!pendingHatch);clicks(2);assert(page==15&&tr.mode==EGG&&tr.stage==LAB_PICK);
 assert(journalRead()&&!strcmp(nickname(2),"A")&&!storedInPC(&colony.member[2])&&colony.used==2);
 page=CARD;cardPage=3;scenePic();settingsOpen(HOME);settingRow=5;scenePic();
 fclose(shots);puts("PASS trainer select, typed name, branching quiz, one partner, boot, settings, hatch interruption, nickname and lab return");
}
