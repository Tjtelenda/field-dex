#define main old_test
#include "research_test.c"
#undef main
#include "main/panorama.h"
static void visitDecor(int z){
 campAt(GARDEN);goBrief();garden.z=z;gardenPress(true);
 int n=population(z);for(int i=0;i<(n?n:1)+2;i++)gardenPress(false);
 assert(garden.depth==VISIT);gardenPress(true);assert(garden.depth==DECOR);
}
static void chooseDecor(int id){
 for(int i=0;i<25&&shelf.pick!=id;i++)gardenPress(false);
 assert(id==shelf.pick);
}
static void placeDecor(int z,int id){
 visitDecor(z);chooseDecor(id);
 int prev=progress.decor[z];
 gardenPress(true);assert(shelf.confirm);gardenPress(false);assert(!shelf.confirm&&progress.decor[z]==prev);
 gardenPress(true);gardenPress(true);assert(progress.decor[z]==id);
}
int main(){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);fb=display;rom=data;
 initTest();panoramaInit();shots=fopen("private/decor.raw","wb");assert(shots);
 visitDecor(0);assert(shelf.pick==1);capture();gardenPress(true);assert(!progress.decor[0]&&garden.depth==VISIT);
 for(int id=1;id<=6;id++){
  for(int m=0;m<6;m++)assert(decorBasic(m+1)==(m+1<id));
  progress.board[id-1]=1;
  placeDecor(id-1,id);assert(garden.depth==VISIT);
  assert(arrive(id-1,guestOf(id-1)));visitDecor(id-1);capture();decorBack();tr.tick=32;capture();
 }
 visitDecor(6);chooseDecor(1);gardenPress(true);capture();gardenPress(true);assert(!progress.decor[0]&&progress.decor[6]==1);
 visitDecor(6);chooseDecor(DECOR_PACK);gardenPress(true);gardenPress(true);assert(!progress.decor[6]);
 placeDecor(0,1);Individual *p=atHome(0,0);int bond=p->bond;
 idleGrowth(3600);assert(p->bond==bond+1);
 p->age[1]=lifeTable[p->species][3];carePartner(0,0,1);assert(p->bond==bond+6);
 carePartner(0,0,1);assert(p->bond==bond+6);
 colony.walking=lifeID(p);decorBond(p,0,3);assert(p->bond==bond+6);colony.walking=0;
 garden.focus=0;garden.depth=CARE;garden.action=8;progress.candy=2;capture();int lv=lifeLevel(p);
 gardenPress(true);capture();gardenPress(false);assert(candyCount()==2&&garden.depth==CARE);
 gardenPress(true);gardenPress(true);assert(candyCount()==1&&lifeLevel(p)==lv+1);
 for(int id=7;id<=LAST_RELIC;id++){
  int s=legendaryDecorSpecies(id),z=nativeArea[s];
  assert(residentIndex(s)&&z<8&&decorFits(z,id)&&!decorFits((z+1)%8,id));
  visitDecor(z);chooseDecor(id);gardenPress(true);assert(!shelf.confirm&&garden.depth==VISIT);
 }
 for(int m=0;m<6;m++)progress.ranks[m]=5;
 progress.prestige=5;
 for(int id=7;id<=LAST_RELIC;id++){
  int s=legendaryDecorSpecies(id),z=nativeArea[s];
  printf("%s|%s|%s|%s\n",sign[(id-7)%6],legendaryDecorName(id),species_name(s),gardenName[z]);
  placeDecor(z,id);capture();gardenPress(true);capture();
  int before=colony.used;
  gardenPress(true);assert(garden.depth==DECOR_VISIT&&shelf.status>0&&colony.used==before+1);tr.tick=48;capture();
  assert(colony.member[colony.used].species==s);gardenPress(true);assert(garden.depth==VISIT);
  if(!storedInPC(&colony.member[colony.used])){
   Individual *a=&colony.member[colony.used];a->bond=0;decorBond(a,z,1);assert(a->bond==2);
  }
  visitDecor(z);assert(shelf.pick==id);gardenPress(true);gardenPress(true);assert(shelf.status==-1&&colony.used==before+1);
 }
 assert(journalAppend());League copy=progress;memset(&progress,0,sizeof progress);assert(journalRead());assert(!memcmp(&copy,&progress,sizeof progress));
 for(int t=0;t<80000;t+=73)panoramaDraw(t);
 assert(!memcmp(&copy,&progress,sizeof progress));fclose(shots);
 puts("PASS 6 earnable items / 24 relics, legends + PC, moves, packing, locked/double invite, care/idle bond, candy, journal and panorama");
}
