#define main combined_main
#include "research_test.c"
#undef main
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 int stones=0;FILE *routes=fopen("private/stone-branches.tsv","w");assert(routes);
 int count=0;initTest();shots=fopen("private/life.raw","wb");
 for(int id=1;id<=1025;id++)for(int j=0;j<8&&growTo[id][j];j++){
  int to=growTo[id][j],z=nativeArea[id];
  memset(&colony,0,sizeof colony);memset(homeIndex,0,sizeof homeIndex);memset(attention,0,sizeof attention);
  assert(arrive(z,id));colony.selected=1;
  Individual *p=partner();p->flags=1;uint64_t uid=lifeID(p);
  progress.prestige=0;book.coins=2000;Rule r=growthRule[to];assert(r.level);
  char reason[24];assert(!canAdvance(p,to,reason));
  p->xp=30000;p->games=35;p->bond=255;p->steps=1000;
  book.tides=240*(count+1)+(r.phase==3?220:r.phase==2?45:5);
  p->born=book.tides-40;colony.careAt=book.tides;
  int unit=lifeUnit(p);assert(evolveLevel(r)>=5&&evolveLevel(r)>=r.level);
  p->xp=unit*(evolveLevel(r)-1)-1;
  assert(!canAdvance(p,to,reason)&&!strncmp(reason,"LEVEL ",6));
  p->xp++;
  unsigned wallet=book.coins;
  if(stoneRule(r)){
   ++stones;
   assert(!evolutionPrice(r));
   assert(!canAdvance(p,to,reason)&&!strcmp(reason,"NEED STONE CASE"));
   Individual before=*p;
   assert(!advanceResident(z,0,to)&&book.coins==wallet&&!memcmp(p,&before,sizeof before));
   campAt(GARDEN);goBrief();garden.z=z;garden.depth=GROWTH;garden.focus=0;garden.branch=j;
   researchDraw();gardenPress(true);assert(garden.depth!=CONFIRM_GROWTH&&p->species==id);
   progress.prestige=255;
   book.coins=wallet=0;assert(canAdvance(p,to,reason));progress.prestige=1;
   fprintf(routes,"%d\t%s\t%d\t%s\t%s\t%d\t%s\t%d\t%d\t%d\t%d\n",id,species_name(id),to,species_name(to),r.item,p->xp,gardenName[nativeArea[to]],r.phase,r.games,r.bond,r.steps);
  }else assert(evolutionPrice(r)==r.price);
  assert(canAdvance(p,to,reason));
  p->born=book.tides-29;assert(!canAdvance(p,to,reason));p->born=book.tides-40;
  for(int a=0;a<3;a++){
   p->age[a]=lifeTable[id][a+2];assert(!canAdvance(p,to,reason));p->age[a]=0;
  }
  if(r.bond){p->bond=r.bond-1;assert(!canAdvance(p,to,reason));p->bond=255;}
  if(r.games){p->games=r.games-1;assert(!canAdvance(p,to,reason));p->games=35;}
  if(r.steps){
   p->steps=r.steps-1;p->games=9;assert(!canAdvance(p,to,reason));
   p->games=10;assert(canAdvance(p,to,reason));p->steps=r.steps;p->games=35;
  }
  if(r.price&&!stoneRule(r)){
   book.coins=r.price-1;assert(!canAdvance(p,to,reason));
   progress.prestige=1;assert(!canAdvance(p,to,reason));progress.prestige=0;book.coins=wallet;
  }
  if(r.phase){
   unsigned t=book.tides;
   book.tides+=r.phase==1?30:r.phase==2?15:20;
   colony.careAt=book.tides;assert(!canAdvance(p,to,reason));colony.careAt=book.tides=t;
  }
  assert(canAdvance(p,to,reason));
  campAt(GARDEN);goBrief();garden.z=z;garden.depth=CARE;garden.focus=0;garden.action=6;
  gardenPress(true);assert(garden.depth==GROWTH);
  for(int k=0;k<j;k++)gardenPress(false);
  researchDraw();
  if(id==133&&j<3)capture();
  gardenPress(true);assert(garden.depth==CONFIRM_GROWTH);gardenPress(false);
  assert(p->species==id&&book.coins==wallet);
  gardenPress(true);researchDraw();gardenPress(true);
  assert(p->species==to&&partnerSpecies()==to&&lifeID(p)==uid&&partnerShiny()&&resident(nativeArea[to],0)==to&&book.coins==wallet-evolutionPrice(r));
  assert(lifeUnit(p)==unit&&lifeLevel(p)==evolveLevel(r));
  count++;
 }
 fclose(shots);fclose(routes);assert(count==462&&stones==47);puts("PASS all 47 Stone Case gates before P1, at P1 and P255, no cost, nonstone fees intact");
 printf("%d branches: care and clock gate, preview, cancel, explicit evolution, retained ID, shiny, partner, placement passed\n",count);
}
