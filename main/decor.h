#pragma once
// One fixture per scene. The first six IDs follow the game's persisted order.
static const char *decorBasicName(int id){
 static const char *const basic[]={"Bounce Ball","Echo Bell","Prism Lamp","Bubble Pool","Berry Bush","Story Book"};
 return id>=1&&id<=6?basic[id-1]:"-";
}
static const char *decorName(int id){
 return id<7?decorBasicName(id):id<=LAST_RELIC?legendaryDecorName(id):"-";
}
static bool decorFits(int z,int id){
 if((unsigned)z>=8||id<=0||id>LAST_RELIC)return false;
 if(id<=6)return true;
 int species=legendaryDecorSpecies(id);
 return species>0&&species<=1025&&nativeArea[species]==z;
}
static bool decorAvailable(int z,int id){
 return decorFits(z,id)&&(id<=6?decorBasic(id):legendaryDecorUnlocked(id));
}
static int decorAt(int z){
 if((unsigned)z>=8)return 0;
 int id=progress.decor[z];return decorAvailable(z,id)?id:0;
}
static int decorLocation(int id){
 if(id>0)for(int z=0;z<8;z++)if(progress.decor[z]==id)return z;
 return -1;
}
static void decorBond(Individual *p,int z,int events){
 if(events<=0||!p||!p->species||wlAway(p)||storedInPC(p)||p->bond==255)return;
 int id=decorAt(z);if(!id)return;
 int gain=1+(id>=7&&legendaryDecorSpecies(id)==p->species);
 p->bond=capi(p->bond+gain*events,0,255);pending=true;
}
enum {DECOR_RETURN=0,DECOR_PACK=LAST_RELIC+1};
static struct {int pick,arrival,status;bool confirm;} shelf;
static void decorBack(void){
 if(garden.depth==CANDY){garden.depth=CARE;garden.action=8;return;}
 if(shelf.confirm){shelf.confirm=false;return;}
 if(fromLegend){fromLegend=false;page=CARD;cardPage=19;return;}
 int n=population(garden.z);
 garden.depth=VISIT;garden.focus=(n?n:1)+2;
 garden.flash=0;
}
static void openDecor(void){
 int z=garden.z;
 int id=decorAt(z);
 if(!id)for(int i=7;i<=LAST_RELIC;i++)if(decorAvailable(z,i)){id=i;break;}
 if(!id)for(int i=1;i<=6;i++)if(decorAvailable(z,i)){id=i;break;}
 shelf=(__typeof__(shelf)){.pick=id?id:1};
 garden.depth=DECOR;garden.wait=garden.singing=garden.cry=0;
}
static void decorNext(void){
 int z=garden.z;
 do{
  shelf.pick=(shelf.pick+1)%(DECOR_PACK+1);
 }while(shelf.pick&&(shelf.pick==DECOR_PACK?!decorAt(z):!decorFits(z,shelf.pick)));
}
static void decorInput(bool yes){
 int z=garden.z,id=shelf.pick;
 if(garden.depth==CANDY){
  int k=garden.focus;
  if(yes&&k>=0&&k<population(z)&&!wlAwaySlot(z,k)&&useRareCandy(atHome(z,k))){
   garden.flash=55;garden.reply=3;garden.depth=raised(atHome(z,k))?GRADUATE:VISIT;
   gardenCall(k,false);
  }else decorBack();
  return;
 }
 if(garden.depth==DECOR_VISIT){
  // The resident is already recorded. Leaving early never repeats the grant.
  decorBack();return;
 }
 if(!yes){
  if(shelf.confirm)shelf.confirm=false;
  else decorNext();
  return;
 }
 if(!id){decorBack();return;}
 if(storageFault||(id!=DECOR_PACK&&!decorAvailable(z,id))){shelf.confirm=false;decorBack();return;}
 if(id==decorAt(z)&&id<7){decorBack();return;}
 if(!shelf.confirm){shelf.confirm=true;return;}
 shelf.confirm=false;
 if(id==DECOR_PACK){
  progress.decor[z]=0;pending=true;decorBack();return;
 }
 if(id==decorAt(z)&&id>=7){
  shelf.status=inviteLegend(id);
  shelf.arrival=tr.tick;garden.depth=DECOR_VISIT;
  return;
 }
 int old=decorLocation(id);if(old>=0)progress.decor[old]=0;
 progress.decor[z]=id;pending=true;
 if(id<7)decorBack();
}
