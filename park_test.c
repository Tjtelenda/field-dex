#define main mainBase
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/walk_adapter.h"
int main(){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();cardDraw=trainerCard;
 shots=fopen("private/park.raw","wb");openIndex();
 for(int i=0;i<3;i++)dexPress(true,1);
 render(0,0);fwrite(display,1,sizeof display,shots);
 dexPress(false,1);assert(page==CARD);for(int i=0;i<3;i++){render(0,0);fwrite(display,1,sizeof display,shots);dexPress(true,1);}
 dexPress(false,1);assert(page==HOME);dexPress(true,1);dexPress(false,1);assert(page==15&&quickWalk);
 quickWalk=false;openIndex();homeCursor=5;clicks(2);assert(page==SETTINGS);clicks(2);assert(page==13);clicks(2);assert(page==SETTINGS);clicks(3);assert(page==HOME);
 for(int z=0;z<8;z++){
  campAt(GARDEN);goBrief();garden.z=z;gardenPress(true);gardenPress(true);assert(garden.depth==CARE);
  if(!z)capture();gardenPress(true);assert(population(z)==1&&garden.action==4);
  if(!z)capture();gardenPress(true);assert(partnerSpecies()==guestOf(z));if(!z)capture();
  gardenPress(true);for(int i=0;i<9&&garden.action!=7;i++)gardenPress(false);
  assert(garden.action==7);if(!z)capture();gardenPress(true);assert(walkRequested&&wlPreferred==lifeID(partner()));walkRequested=false;
  uint64_t id=wlPreferred;
  assert(wlCommit((WlBinding){id,colony.trip+1,0},colony.walking,0));
  assert(wlAwaySlot(z,0)&&!partnerSpecies());if(!z)capture();gardenPress(true);assert(walkRequested);walkRequested=false;
  assert(wlCommit((WlBinding){id,colony.trip,201},id,201)&&partner()->steps==201);
 }
 assert(colony.used==8&&journalRead()&&colony.used==8);
 fclose(shots);puts("PASS 8 guest invites, partner, training, returns, save, menu shortcuts");
}
