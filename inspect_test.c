#define main other_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
static void snap(void){render(0,NULL);fwrite(display,1,sizeof display,shots);}
int main(){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();cardDraw=trainerCard;companionPages=partnerPages;shots=fopen("private/inspect.raw","wb");assert(shots);
 page=CARD;cardPage=2;dexPress(false,1);assert(page==HOME);
 int slot=recruitResident(133);assert(slot);colony.selected=slot;
 Individual *p=partner();assert(partnerSpecies()==133);
 p->xp=lifeUnit(p)*9+lifeUnit(p)*2/3;p->games=18;p->bond=148;p->steps=840;
 book.coins=100;book.tides=44;assert(partnerPages()==12);
 campAt(GARDEN);goBrief();garden.z=nativeArea[133];garden.focus=0;garden.depth=CARE;garden.action=5;capture();
 gardenPress(true);assert(garden.depth==SUMMARY);capture();
 gardenPress(false);assert(garden.depth==GOALS);capture();
 for(int i=0;i<8;i++){gardenPress(false);assert(garden.branch==i+2);if(i==0||i==3||i==4)capture();}
 gardenPress(false);assert(garden.branch==10);capture();gardenPress(false);assert(garden.branch==11);capture();gardenPress(false);assert(garden.depth==SUMMARY);gardenPress(true);assert(garden.depth==CARE&&garden.action==5);
 page=CARD;cardPage=2;snap();dexPress(false,1);assert(page==CARD&&cardPage==4);
 for(int i=0;i<12;i++){assert(cardPage==4+i);dexPress(true,1);}
 assert(cardPage==4);dexPress(false,1);assert(cardPage==2);
 p->species=196;p->flags|=RAISED_BIT;p->xp=29*lifeUnit(p);dexPress(false,1);assert(cardPage==4);snap();
 dexPress(false,2);assert(cardPage==2);
 fclose(shots);shots=fopen("private/stone.raw","wb");assert(shots);
 int paths=0,stonePages=0;
 for(int i=1;i<=1025;i++)if(residentIndex(i)){
  p->species=i;p->flags=0;
  for(int tab=0;tab<inspectPages(p);tab++){
   inspectDraw(slot,tab);
   if(tab>1&&tab<inspectPages(p)-2){
    int id=growTo[i][tab-2];Rule r=growthRule[id];
    assert(!!r.games+!!r.steps+!!r.phase+!!r.bond+2*!!r.price<=4);
    if(stoneRule(r)){
     stonePages++;
     assert(!!r.games+!!r.steps+!!r.phase+!!r.bond<=1);
     unsigned money=book.coins;
     for(int prestige=0;prestige<2;prestige++){
      progress.prestige=prestige;inspectDraw(slot,tab);
      if(i==133&&id==134){
       fwrite(display,1,sizeof display,shots);
       garden.depth=GROWTH;garden.branch=tab-2;capture();
      }
      assert(book.coins==money&&p->species==i);
     }
     progress.prestige=0;
    }
    assert(strlen(species_name(id))<=14);paths++;
   }
  }
 }
 assert(stonePages==47);fclose(shots);printf("PASS Inspect, care & card, 8 branches, stars, %d mapped routes\n",paths);
}
