#pragma once
#include "partner_quiz.h"
#include "lecture.h"
enum { S_PROFILE,S_ART,S_READY,S_QUIZ,S_MATCH,S_NICK,S_DONE,S_FAIL,S_PROF,S_OFFER };
static struct {int state,pos,id,slot;bool setup,hatching,placed;} story;
static void storyStep(int stage){page=STORY;story.state=stage;story.pos=0;}
static void storyCommit(void){
 pending=true;checkpoint();
 if(storageFault)storyStep(S_FAIL);
}
static void placement(const char *label){
 int slot=story.slot;
 if(slot<1||slot>colony.used){storyStep(S_FAIL);return;}
 Individual *p=&colony.member[slot];int z=nativeArea[p->species];
 if(label)setNickname(slot,label);
 story.placed=!storedInPC(p)||seatMember(z,slot);
 if(story.hatching)labReturn();
 else{
  starterIndex=slot;onboardingDone=true;
  if(story.placed)colony.selected=slot;
 }
 storyStep(S_DONE);storyCommit();
}
static void storyNamed(const char *s){
 finishName=NULL;nameForPartner=false;
 if(story.slot){placement(s);return;}
 if(!s){storyStep(S_ART);story.pos=trainerChoice;return;}
 strcpy(trainerName,s);storyStep(S_READY);storyCommit();
}
static void enterStoryName(bool partnerName){
 editName(true);nameForPartner=partnerName;finishName=storyNamed;
}
static void fromHatch(int index){
 memset(&story,0,sizeof story);story.slot=index;story.hatching=true;
 if(index<1||index>colony.used){storyStep(S_FAIL);return;}
 story.id=colony.member[index].species;storyStep(S_NICK);storyCommit();
}
static void storyProfile(void){
 memset(&story,0,sizeof story);storyStep(S_PROFILE);
}
static void storyStart(void){
 storyProfile();story.setup=true;storyStep(S_PROF);
}
static void storyLeave(void){
 if(finishName==storyNamed){finishName=NULL;nameForPartner=false;}
 if(page==STORY||page==NAME_ENTRY){
  if(pendingHatch&&story.hatching&&pendingHatch==story.slot)placement(NULL);
  if(!onboardingDone&&story.slot&&!story.hatching&&story.slot<=colony.used)placement(NULL);
 }
}
static void storyChoose(int count){
 bool yes=count==2;
 if(count>=3){storyLeave();openIndex();return;}
 switch(story.state){
 case S_PROF:
  if(!yes){if(story.pos)story.pos--;return;}
  if(story.pos<OAK_PAGES-1){story.pos++;return;}
  storyStep(S_ART);story.pos=trainerChoice;return;
 case S_PROFILE:
  if(!yes){story.pos=(story.pos+1)%3;return;}
  if(story.pos==2){page=CARD;return;}
  if(story.pos==0){storyStep(S_ART);story.pos=trainerChoice;return;}
  if(starterIndex){page=CARD;cardPage=2;return;}
  storyStep(S_READY);return;
 case S_ART:
  if(!yes){story.pos^=1;return;}
  trainerChoice=story.pos;
  if(story.setup)enterStoryName(false);
  else {page=CARD;cardPage=0;storyCommit();}
  return;
 case S_READY:
  if(!yes){if(story.setup){storyStep(S_ART);story.pos=trainerChoice;}else storyProfile();return;}
  if(starterIndex||colony.used+labCount()+unclaimedGuests()>=MAX_PARTNERS){storyStep(S_FAIL);return;}
  quizStart(book.seed^book.tides^rndState^(uint32_t)rand());storyStep(S_QUIZ);return;
 case S_QUIZ:
  story.id=quizPress(yes);
  if(story.id)storyStep(S_MATCH);
  return;
 case S_MATCH:
  if(!yes){story.pos^=1;return;}
  if(story.pos){storyStep(S_READY);return;}
  if(starterIndex||colony.used+labCount()+unclaimedGuests()>=MAX_PARTNERS||!residentIndex(story.id)){storyStep(S_FAIL);return;}
  story.slot=++colony.used;
  colony.member[story.slot]=makeLife(story.id,0x40000000u|(unsigned)story.slot);
  // Commit the one-time entitlement before opening the optional keyboard.
  starterIndex=story.slot;onboardingDone=true;
  story.placed=seatMember(nativeArea[story.id],story.slot);
  if(story.placed)colony.selected=story.slot;
  storyStep(S_NICK);storyCommit();return;
 case S_NICK:
  if(yes)enterStoryName(true);else placement(NULL);
  return;
 case S_DONE:
  if(story.hatching){runningGame=true;campAt(EGG);goBrief();page=15;resetPad(0);}
  else if(story.setup){homeIcon=story.id;storyStep(S_OFFER);}
  else {homeIcon=story.id;openIndex();homeCursor=1;}
  return;
 case S_OFFER:
  openIndex();
  if(yes&&infoStart)infoStart();
  return;
 case S_FAIL:openIndex();return;
 }
}
static void storyDraw(int tick){
 int state=story.state;
 if(state==S_QUIZ){partnerQuizDraw(tick);return;}
 if(state==S_OFFER){introOakPage(-1,tick);return;}
 if(state==S_PROF){introOakPage(story.pos,tick);return;}
 if(state==S_ART){introTrainers(story.pos,tick);return;}
 if(state==S_DONE&&story.setup){introAdventure(story.id,tick);return;}
 if(state==S_PROFILE){
  header("FIELD PROFILE");pr(23,SUN,"%s",trainerName);
  const char *items[]={"Trainer art",starterIndex?"Team record":"Partner quiz","Back"};
  for(int i=0;i<3;i++){int y=44+i*21;if(i==story.pos)rect(9,y-4,110,15,TEAL);pr(y,i==story.pos?BG:IVORY,"%s",items[i]);}
  keysBar("Next","Choose");return;
 }
 if(state==S_READY){
  header("PARTNER QUIZ");pr(24,TEAL,"WELCOME %.10s",trainerName);
  redSprite(redFull,33,24);pr(88,SUN,"10 CHOICES");pr(101,IVORY,"WHO WILL JOIN YOU?");
  keysBar("Back","Begin");return;
 }
 if(state==S_FAIL){
  header("FIELD PROFILE");pr(45,SUN,"%s",storageFault?"CHECK SAVE DATA":"NO SPACE AVAILABLE");keysBar("Home","Home");return;
 }
 int id=story.id;
 header(state==S_MATCH?"YOUR MATCH":state==S_NICK?"NEW FRIEND":"PARTNER FILE");
 vista(nativeArea[id],tick);
 rect(0,0,128,15,BG);pr(4,SUN,"%s",state==S_MATCH?"YOUR MATCH":state==S_NICK?"NEW FRIEND":"PARTNER FILE");
 int y=58-waveTri(tick/3,2);
 residentTint(id,64,y,tick/6%2,1,story.slot&&(colony.member[story.slot].flags&1));
 rect(0,62,128,53,BG);
 const char *name=nickname(story.slot);pr(65,SUN,"%.19s",*name?name:species_name(id));
 if(state==S_MATCH){
  pr(77,TEAL,"%s / %s",quizTrait(),quizAffinity());
  pr(89,IVORY,"%s",gardenName[nativeArea[id]]);
  pr(102,SUN,"%s",story.pos?"TRY AGAIN":"TEAM UP");
  keysBar("Next","Select");
 }else if(state==S_NICK){
  pr(82,IVORY,"GIVE A NICKNAME?");pr(100,TEAL,"%s",gardenName[nativeArea[id]]);keysBar("No","Yes");
 }else{
  pr(79,IVORY,"%s",story.placed?"AT HOME IN":"AREA FULL / IN PC");
  pr(95,TEAL,"%s",gardenName[nativeArea[id]]);keysBar(story.hatching?"Lab":"Home",story.hatching?"Lab":"Home");
 }
}
static void setupStory(void){
 storyRender=storyDraw;storyInput=storyChoose;profileOpen=storyProfile;storyHome=storyLeave;hatchNaming=fromHatch;
 if(storageFault)return;
 if(pendingHatch)fromHatch(pendingHatch);
 else if(!onboardingDone)storyStart();
}
