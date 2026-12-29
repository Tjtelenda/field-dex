#pragma once
static int recruitResident(int species);
#include "growth.h"
enum {BROWSE, VISIT, CARE, RECALL, SEND, PC_HOME, PC_DEPOSIT, PC_WITHDRAW, PC_CONFIRM, GROWTH, CONFIRM_GROWTH, SUMMARY, GOALS, GRADUATE, DECOR, DECOR_VISIT, CANDY};
static struct {int z,branch,depth,focus,action,clock,reply,flash,recall,singer,singing,cry,next,answer,wait,cool;uint32_t rng;bool tour;} garden;
// Overview + care card followed by one card for each mapped evolution.
static int inspectPages(const Individual *p){
 int n=0;while(n<8&&growTo[p->species][n])n++;
 return n+2;
}
static int partnerPages(void){return partnerSpecies()?inspectPages(partner()):0;}
static int population(int z){
 int n=0;while(n<3&&resident(z,n))n++;return n;
}
static int guestOf(int z){
 const int ids[]={25,129,27,220,16,92,4,54};
 return ids[z];
}
static int desire(int z,int k){
 Individual *p=atHome(z,k);int worst=0;
 for(int j=1;j<3;j++)if(wellness(p,j)<wellness(p,worst))worst=j;
 return worst;
}
static void enterGarden(void){
 memset(&garden,0,sizeof garden);
 static uint32_t visits;garden.rng=(book.seed^rndState^book.tides^(++visits*2654435761u))|1;garden.next=175+garden.rng%301;
 garden.z=book.hatches?nativeArea[eggSpecies(book.hatches-1)]:0;garden.tour=true;
}
static unsigned chatter(void){
 garden.rng=garden.rng*1664525u+1013904223u;return garden.rng>>8;
}
static void gardenCall(int k,bool social){
 if(garden.z>=8||quiet||garden.cool||garden.cry)return;
 int n=population(garden.z);
 if(k<0||k>=(n?n:1)||(n&&wlAwaySlot(garden.z,k)))return;
 garden.singer=k;garden.singing=21;garden.cool=35;
 garden.cry=n?resident(garden.z,k):guestOf(garden.z);
 garden.next=625+chatter()%876;
 if(social&&n>1){garden.answer=(k+1)%n;garden.wait=40;}
}
#include "decor.h"
static void gardenTick(void){
 if(garden.cool)garden.cool--;
 if(garden.singing)garden.singing--;
 if(garden.wait&&!--garden.wait)gardenCall(garden.answer,false);
 if(garden.depth<=VISIT&&garden.z<8&&--garden.next<=0){
  int n=population(garden.z);
  garden.next=625+chatter()%876;
  if(!garden.tour||garden.clock<245)gardenCall(n?chatter()%n:0,(chatter()%3)!=0);
 }

 if(garden.flash)garden.flash--;
 if(garden.tour&&!garden.depth&&++garden.clock>=300){
  garden.wait=garden.cry=garden.singing=0;garden.z=(garden.z+1)%8;garden.clock=0;
 }
}
static int reserveIndex(int z,int nth){
 for(int i=colony.used;i>=1;i--){
  int id=colony.member[i].species;
  if(nativeArea[id]!=z)continue;
  int k=0;while(k<3&&colony.home[z][k]!=i)k++;
  if(k==3&&nth--==0)return i;
 }
 return 0;
}
static int reserveId(int z,int nth){return colony.member[reserveIndex(z,nth)].species;}
#include "pc_logic.h"
static void returnGarden(void){
 if(garden.depth>=DECOR){decorBack();return;}
 if(garden.depth>=PC_HOME&&garden.depth<=PC_CONFIRM){pcBack();return;}
 if(garden.depth==GRADUATE){garden.depth=VISIT;return;}
 if(garden.depth==GOALS||garden.depth==SUMMARY){garden.depth=CARE;garden.action=5;return;}
 if(garden.depth==CONFIRM_GROWTH)garden.depth=GROWTH;
 else if(garden.depth>=SEND){garden.action=0;garden.depth=CARE;}
 else if(garden.depth>VISIT)garden.depth=VISIT;
 else if(garden.depth==VISIT){garden.depth=BROWSE;garden.focus=0;}
 else campAt(GARDEN);
 garden.flash=0;
}
static void gardenPress(bool yes){
 int z=garden.z,n=z<8?population(z):0,m=n?n:1,k=garden.focus;
 garden.tour=false;garden.flash=0;
 if(garden.depth>=DECOR){decorInput(yes);return;}
 if(garden.depth>=PC_HOME&&garden.depth<=PC_CONFIRM){pcPress(yes);return;}
 if(n&&k<n&&wlAwaySlot(z,k)&&garden.depth>=CARE&&garden.depth!=RECALL){garden.depth=VISIT;return;}
 if(garden.depth==GRADUATE){if(yes)pcDepositSlot(k);else garden.depth=VISIT;return;}
 if(garden.depth==SUMMARY||garden.depth==GOALS){
  if(yes){garden.depth=CARE;garden.action=5;}else {
   garden.branch=(garden.branch+1)%inspectPages(atHome(z,k));
   garden.depth=garden.branch?GOALS:SUMMARY;
  }
  return;
 }
 if(garden.depth==GROWTH||garden.depth==CONFIRM_GROWTH){
  Individual *p=atHome(z,k);int count=0;
  while(count<8&&growTo[p->species][count])count++;
  int id=garden.branch<count?growTo[p->species][garden.branch]:0;
  if(!yes){
   if(garden.depth==CONFIRM_GROWTH)garden.depth=GROWTH;
   else garden.branch=(garden.branch+1)%(count+1);
  }else if(!id)returnGarden();
  else if(garden.depth==GROWTH){
   char why[24];if(canAdvance(p,id,why))garden.depth=CONFIRM_GROWTH;
   else returnGarden();
  }else if(advanceResident(z,k,id)){
   garden.z=nativeArea[id];garden.focus=garden.z==z?k:0;garden.depth=VISIT;
   garden.wait=garden.singing=garden.cry=0;garden.flash=60;garden.reply=3;
   gardenCall(garden.focus,false);if(raised(atHome(garden.z,garden.focus)))garden.depth=GRADUATE;
  }else garden.depth=GROWTH;
  return;
 }
 if(garden.depth==BROWSE){
  if(!yes){garden.wait=garden.cry=garden.singing=0;garden.z=(z+1)%9;}
  else if(z==8)campAt(GARDEN);
  else {garden.depth=VISIT;garden.focus=0;}
 }else if(garden.depth==VISIT){
  if(!yes)garden.focus=(k+1)%(m+5);
  else if(k<m){
   if(!n){garden.depth=CARE;garden.action=0;return;}
   if(wlAwaySlot(z,k)){walkRequested=true;return;}
   garden.depth=CARE;garden.action=raised(atHome(z,k))?3:attention[z][k]>=5?desire(z,k):1;
  }else if(k==m){habitatAt(z);}
  else if(k==m+1){
   pcOpen();
  }else if(k==m+2){openDecor();}
  else if(k==m+3){garden.depth=BROWSE;garden.focus=0;garden.tour=true;garden.clock=0;}
  else returnGarden();
 }else if(garden.depth==RECALL){
  int id=reserveId(z,garden.recall);
  if(!yes){garden.recall=id?garden.recall+1:0;return;}
  garden.wait=garden.cry=garden.singing=0;if(id&&seatMember(z,reserveIndex(z,garden.recall)))pending=true;
  garden.depth=VISIT;garden.focus=0;
 }else if(garden.depth==SEND){
  if(!yes)garden.action^=1;
  else{
   if(garden.action){settleCare();if(colony.selected==colony.home[z][k])colony.selected=0;garden.wait=garden.cry=garden.singing=0;
    for(int j=k;j<2;j++){colony.home[z][j]=colony.home[z][j+1];homeIndex[z][j]=homeIndex[z][j+1];attention[z][j]=attention[z][j+1];}
    colony.home[z][2]=0;homeIndex[z][2]=0;attention[z][2]=0;pending=true;
   }
   garden.depth=VISIT;garden.focus=0;
  }
 }else{
  if(!n){
   if(!yes){garden.action=(garden.action+1)%3;return;}
   if(garden.action==2){returnGarden();return;}
   if(!garden.action){
    int id=guestOf(z),index=0;
    for(int i=1;i<=colony.used;i++)if(colony.member[i].species==id){index=i;break;}
    if(index){if(!seatMember(z,index))index=0;}
    else index=recruitResident(id);
    if(!index){garden.flash=45;return;}
    garden.action=4;garden.focus=0;pending=true;gardenCall(0,false);return;
   }
   garden.depth=VISIT;garden.flash=48;garden.reply=3;gardenCall(0,false);return;
  }
  if(!yes){garden.action=(garden.action+1)%10;return;}
  int a=garden.action;
  if(a==9){returnGarden();return;}
  if(a==8){garden.depth=CANDY;return;}
  if(a==7){if(wlTrain(z,k))garden.depth=VISIT;return;}
  if(a==5){garden.branch=0;garden.depth=SUMMARY;return;}
  if(a==6){garden.depth=GROWTH;garden.branch=0;return;}
  if(a==4){colony.selected=colony.home[z][k];garden.flash=48;garden.reply=6;pending=true;garden.depth=VISIT;return;}
  if(a==3){pcDepositSlot(k);return;}
  if(!a&&!book.berry){garden.flash=45;tr.note=3;return;}
  if(!a)book.berry--;
  if(a==desire(z,k))attention[z][k]=0;
  bool doneBefore=raised(atHome(z,k));carePartner(z,k,a);
  if(a!=2){gardenCall(k,a==1);}garden.flash=50;garden.reply=a;pending=true;garden.depth=!doneBefore&&raised(atHome(z,k))?GRADUATE:VISIT;
 }
}
