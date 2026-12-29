#define main prior
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();cardDraw=trainerCard;
 page=CARD;cardPage=0;dexPress(true,1);dexPress(false,1);dexPress(true,1);dexPress(true,1);dexPress(false,1);
 assert(cardPage==19);f=fopen("private/legends.raw","wb");assert(f);
 for(int k=7;k<=LAST_RELIC;k++){
  assert(journalRelic==k);int s=legendaryDecorSpecies(k);
  assert(!legendaryDecorUnlocked(k)&&residentIndex(s)>0);
  for(int j=7;j<k;j++)assert(legendaryDecorSpecies(j)!=s);
  render(5,NULL);fwrite(display,1,sizeof display,f);
  printf("%s | %s | %s\n",species_name(s),legendaryDecorName(k),gardenName[nativeArea[s]]);
  if(k>=21){
   int m=relicGame(k);progress.ranks[m]=relicRank(k)-1;progress.prestige=relicPrestige(k);
   assert(!legendaryDecorUnlocked(k));progress.ranks[m]++;
   assert(legendaryDecorUnlocked(k));if(progress.prestige){progress.prestige--;assert(!legendaryDecorUnlocked(k));}
   progress=(League){0};
  }
  dexPress(true,1);
 }
 assert(journalRelic==7);fclose(f);
 memset(progress.ranks,5,6);progress.prestige=5;
 for(int i=0;i<442;i++)assert(!relicSpecies(eggSpecies(i)));
 for(int k=7;k<=LAST_RELIC;k++){
  int s=legendaryDecorSpecies(k);assert(!recruitResident(s));
  progress.decor[nativeArea[s]]=k;assert(inviteLegend(k)>0);assert(inviteLegend(k)==-1);
  assert(journalAppend()&&journalRead()&&colony.used==k-6);render(4,NULL);dexPress(true,1);
 }
 assert(!unclaimedGuests());puts("PASS 24 pages, grants, restrictions and reloads");
}
