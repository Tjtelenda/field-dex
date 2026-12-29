#define main old_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/story.h"
static void snapStar(void){page=CARD;cardPage=18;render(5,NULL);fwrite(display,1,sizeof display,shots);}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();setupStory();assert(page==STORY&&story.state==S_PROF);cardDraw=trainerCard;
 shots=fopen("private/keeper.raw","wb");assert(shots);snapStar();
 for(int n=0;n<442;n++)assert(!relicSpecies(eggSpecies(n)));
 for(int k=1;k<=1025;k++)if(stoneRule(growthRule[k])){
  Rule r=growthRule[k];int m=stoneTrack(r);assert(m>=0&&m<=5&&!stoneAccess(r));
  progress.ranks[m]=1;assert(stoneAccess(r));progress.ranks[m]=0;
 }
 for(int d=7;d<=20;d++){assert(!recruitResident(legendaryDecorSpecies(d)));assert(inviteLegend(d)==-2);}
 progress.prestige=5;memset(progress.ranks,5,6);
 for(int d=7;d<=20;d++){
  int s=legendaryDecorSpecies(d),z=nativeArea[s];
  while(homeIndex[z][2])offstage(z,2);
  progress.decor[z]=d;assert(inviteLegend(d)==1);Individual *p=atHome(z,0);
  assert(p->species==s&&lifeLevel(p)==1&&fullyEvolved(p));assert(!keeper());
  assert(awardXP(p,29*lifeUnit(p))&&raised(p));assert(!useRareCandy(p));assert(inviteLegend(d)==-1);
  if(d==18||d==19)snapStar();
 }
 assert(keeper()&&unclaimedGuests()==GUEST_TOTAL-14&&journalAppend()&&journalRead()&&keeper());
 snapStar();dexPress(true,1);assert(cardPage==16);dexPress(true,1);dexPress(true,1);assert(cardPage==18);dexPress(false,1);assert(cardPage==19);dexPress(false,1);assert(cardPage==18);
 fclose(shots);puts("PASS blank opening, stones, exclusivity, 14 level-one guests to 14 stars, permanent title and navigation");
}
