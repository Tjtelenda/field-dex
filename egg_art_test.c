#define main previous_main
#include "research_test.c"
#undef main
#include "main/home_partner.h"
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();campAt(EGG);goBrief();warm(2000);labInput(true);
 assert(tr.stage==LAB_REVEAL&&pendingHatch);
 for(int frame=0;frame<17;frame++){
  const uint8_t *p=eggFrames[frame];
  assert(p[0]&&p[1]);for(int j=0;j<p[0]*p[1];j++)assert(p[j+2]<sizeof eggPalette/sizeof *eggPalette);
 }
 for(int shine=0;shine<2;shine++){
  colony.member[colony.last].flags=shine;
  for(int i=0;i<442;i++){
   tr.catchId=eggSpecies(i);
   for(int age=0;age<=60;age++){
    tr.age=age;tr.tick=age+8*(i&1);
    header(age<38?"HATCH LAB":shine?"SHINY HATCH":"WELCOME");
    uint16_t guard[128*17];memcpy(guard,fb,sizeof guard);
    labReveal();assert(!memcmp(guard,fb,sizeof guard));
   }
  }
 }
 for(int i=0;i<12;i++){header("FIELD DEX");showCompanion(i);}
 puts("PASS 17 Egg poses and 53,924 hatch frames for 442 species plus shiny variants. Header intact.");
}
