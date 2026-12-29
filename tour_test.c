#define main skip_research_test
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/home_partner.h"
#include "main/tour.h"
static int frames,lessons;
static void paint(void){
 assert(page==INFO_TOUR);
 if(info.leaf>=0){
  const InfoTopic *lesson=infoTopic();
  const char *card=lesson->cards[info.leaf];
  assert(card&&*card&&strlen(info.park?sign[info.mode]:lesson->title)<=16);
  int lines=0;
  for(;*card;lines++){
   int k=strcspn(card,"\n");assert(k>0&&k<=20);
   assert(strspn(card,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/.:#',>?+ ")>=(size_t)k);
   card+=k;if(*card)card++;
  }
  assert(lines<=4);
  lessons++;
 }
 render(frames%11,NULL);assert(page==INFO_TOUR);
 if(shots)assert(fwrite(display,1,sizeof display,shots)==sizeof display);
 frames++;
}
static void buttonEvent(int k){assert(!dexPress(k==1,k==3?2:1));}
static void topic(void){
 paint();buttonEvent(2);assert(!info.leaf);
 while(info.leaf>=0){paint();buttonEvent(2);if(trial.state){assert(trial.state==TRY_OFFER);paint();buttonEvent(1);}}
}
int main(int argc,char **argv){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 if(argc>1){shots=fopen(argv[1],"wb");assert(shots);}
 rom=data;fb=display;initTest();setupInfoTour();showHomePartner=showCompanion;
 tr.mode=PROF;tr.tick=451;tr.scene=LIVE;
 Trip old=tr;League lg=progress;Book oldBook=book;Colony prev=colony;TrainerProfile prefs=dexProfile;
 gameOrigin=12;gameCursor=31;settingRow=4;openIndex();
 buttonEvent(3);assert(page==QUICK);for(int i=0;i<2;i++)buttonEvent(1);
 buttonEvent(2);assert(page==INFO_TOUR);
 for(int pos=0;pos<HOME_COUNT;pos++){
  int app=homeOrder[pos];
  if(app==HOME_INFO){paint();buttonEvent(1);continue;}
  assert(info.app==app&&!info.park&&info.leaf==-1);topic();
  if(app==1){
   for(int i=0;i<STATIONS-1;i++){assert(info.park&&info.mode==parkOrder[i]);topic();buttonEvent(1);}
   assert(info.mode==RETURN);paint();buttonEvent(2);assert(!info.park);
  }
  buttonEvent(1);
 }
 assert(!info.app&&page==INFO_TOUR);buttonEvent(2);buttonEvent(2);buttonEvent(1);assert(!info.leaf);buttonEvent(1);assert(info.leaf==-1);
 buttonEvent(1);buttonEvent(2);buttonEvent(2);buttonEvent(2);assert(info.park);
 buttonEvent(2);buttonEvent(3);assert(info.park&&info.leaf==-1);buttonEvent(3);assert(!info.park);
 buttonEvent(3);assert(page==HOME);
 assert(!memcmp(&old,&tr,sizeof tr)&&!memcmp(&lg,&progress,sizeof lg)&&!memcmp(&oldBook,&book,sizeof book)&&!memcmp(&prev,&colony,sizeof prev)&&!memcmp(&prefs,&dexProfile,sizeof prefs));
 assert(!walkRequested&&gameOrigin==12&&gameCursor==31&&settingRow==4&&quickRow==2&&homeCursor==0);
 for(int i=0;i<3;i++)buttonEvent(1);
 assert(homeCursor==HOME_INFO);buttonEvent(2);assert(page==INFO_TOUR&&info.app==0);
 for(int i=0;i<3;i++)buttonEvent(1);
 buttonEvent(2);assert(page==HOME&&homeCursor==HOME_INFO);
 for(int i=0;i<HOME_COUNT;i++){int old=homePos(homeCursor);buttonEvent(1);assert(homePos(homeCursor)==(old+1)%HOME_COUNT);}
 assert(homeCursor==HOME_INFO);
 printf("Tour OK: %d frames, %d pages, all 11 apps and 14 Park activities, back/exit, line fit, no save or Walk changes\n",frames,lessons);
 if(shots)fclose(shots);
}
