// HOST only. All residents and step assignments exist solely in memory.
#include <assert.h>
#include <stdlib.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
#include "main/expedition.h"
static void fresh(int z){
 colony=(Colony){0};book=(Book){.seed=414};garden.z=z;garden.depth=VISIT;garden.focus=0;
 memset(homeIndex,0,sizeof homeIndex);memset(attention,0,sizeof attention);pending=false;quiet=true;
}
static int add(int species){
 int i=++colony.used;assert(i<=MAX_PARTNERS);
 Individual p=makeLife(species,i);p.steps=314*i;p.games=i;p.bond=72;p.xp=1024*i;p.flags=i%2;
 colony.member[i]=p;return i;
}
static void pressL(void){gardenPress(false);assert(garden.focus>=0);}
static void pressR(void){gardenPress(true);assert(garden.focus>=0);}
static void populated(int z,int species){
 fresh(z);
 for(int i=0;i<3;i++)assert(seatMember(z,add(species)));
 attention[z][0]=3;attention[z][1]=4;attention[z][2]=5;colony.selected=3;
}
static void empty(void){
 fresh(0);garden.focus=2;pressR();assert(garden.depth==PC_HOME&&pc.count==0&&!pc.active);
 pressR();assert(garden.depth==PC_WITHDRAW&&!pcIndex());pressR();pressL();pressR();
 assert(garden.depth==PC_DEPOSIT&&!pcIndex());pressR();pressL();pressR();assert(garden.depth==VISIT&&garden.focus==2&&!pending);
}
static void swap(int z,int species){
 populated(z,species);add(species);add(species);int other=z?1:4;assert(nativeArea[other]!=z);add(other);
 Colony before=colony;garden.focus=4;pressR();assert(pc.count==2&&pc.active==3&&garden.depth==PC_HOME);
 pressR();assert(pcIndex()==3&&garden.depth==PC_DEPOSIT);pressL();assert(pcIndex()==2);
 pressR();assert(garden.depth==PC_WITHDRAW&&pcIndex()==5&&pc.out==2);
 pressL();assert(pcIndex()==4);pressR();assert(garden.depth==PC_CONFIRM&&pc.in==4&&pc.out==2);
 pressL();assert(garden.depth==PC_WITHDRAW);returnGarden();assert(garden.depth==PC_DEPOSIT);
 returnGarden();returnGarden();assert(garden.depth==VISIT&&!memcmp(&before,&colony,sizeof colony)&&!pending);
 pressR();pressR();pressL();pressR();pressL();pressR();pressR();
 assert(pending&&garden.depth==VISIT&&garden.focus==1&&colony.selected==3);
 assert(colony.home[z][0]==3&&colony.home[z][1]==4&&colony.home[z][2]==1);
 assert(attention[z][0]==3&&attention[z][1]==0&&attention[z][2]==5);
 assert(!memcmp(before.member,colony.member,sizeof colony.member));
 pcDepositSlot(0);pressL();assert(garden.depth==VISIT&&garden.focus==0&&colony.selected==3);
 pcDepositSlot(0);pressR();assert(!colony.selected&&population(z)==2);
 pcOpen();pressR();assert(garden.depth==PC_WITHDRAW);pressR();pressR();
 assert(population(z)==3&&garden.focus==0&&colony.home[z][0]==5);
 pcOpen();pressL();pressR();pressR();assert(pc.mode&&pc.out==5&&!pc.in);pressR();assert(population(z)==2);
 assert(!memcmp(before.member,colony.member,sizeof colony.member));
}
static void away(void){
 populated(0,1);add(1);colony.walking=lifeID(atHome(0,0));
 pcOpen();assert(pc.active==2);pressR();assert(pc.slot==1);pressL();assert(pc.slot==2);pressL();assert(pc.slot==1);
 pressR();pressR();assert(garden.depth==PC_CONFIRM);colony.walking=lifeID(atHome(0,1));pressR();
 assert(garden.depth==PC_HOME&&!pending&&colony.home[0][1]==2);
 pcDepositSlot(1);assert(garden.depth==PC_HOME);colony.walking=lifeID(&colony.member[4]);
 pcOpen();assert(pc.count==0);colony.walking=0;pcOpen();pressR();pressR();pressR();
 assert(garden.depth==PC_CONFIRM);colony.walking=lifeID(&colony.member[4]);pressR();assert(!pending&&colony.home[0][0]==3);
}
static void many(int count){
 fresh(0);for(int i=0;i<count;i++)add(1);
 for(int i=0;i<count;i++){
  pcOpen();pressR();int taps=0;
  while(pc.span>1){
   while(pcEnd()<=i){pressL();assert(++taps<30);}
   assert(pc.cursor<=i&&pcEnd()<=count);pressR();taps++;
  }
  while(pc.cursor!=i){pressL();assert(++taps<30);}
  assert(pcIndex()==count-i);pressR();assert(pc.in==count-i&&garden.depth==PC_CONFIRM);
  while(garden.depth!=PC_HOME)returnGarden();
  assert(!pending&&!population(0));
 }
}
int main(void){
 empty();away();
 for(int z=0;z<8;z++)swap(z,guestOf(z));
 int sizes[]={1,9,10,11,99,100,101,960};
 for(int j=0;j<8;j++)many(sizes[j]);
 puts("PC: all 8 areas, empty, swaps, cancellation, deposit, direct, away revalidation, selection, identity, 960-member navigation passed");
 return 0;
}
