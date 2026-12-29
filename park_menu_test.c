#define main old_main
#include "research_test.c"
#undef main
#include "main/home_partner.h"
#include "main/panorama.h"
#include "main/idle_visit.h"
static void snap(void){assert(fwrite(display,1,sizeof display,shots)==sizeof display);}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();assert(tr.mode==GARDEN);showHomePartner=showCompanion;onboardingDone=1;panoramaInit();batteryState.percent=84;
 shots=fopen("private/park-menu.rgb","wb");assert(shots);
 unsigned mask=0;
 for(int i=0;i<STATIONS;i++){
  int m=parkOrder[i];mask|=1u<<m;
  assert(tr.mode==m&&campIndex(m)==i&&tr.scene==CAMP);
  unsigned crc=0,changed=0;uint32_t rng=rndState;
  Book saved=book;Colony old=colony;
  for(int j=0;j<100;j++){
   tr.tick=j*2;researchDraw();
   unsigned hash=checkBytes((uint8_t*)(display+14*128),48*256);
   if(j&&crc!=hash)changed++;
   crc=hash;snap();
  }
  printf("%s %d changes\n",sign[m],changed);fflush(stdout);assert(changed>=10);
  assert(rng==rndState&&!memcmp(&saved,&book,sizeof book)&&!memcmp(&old,&colony,sizeof colony));
  inputResearch(false);
 }
 assert(mask==0x7fff&&tr.mode==GARDEN);
 assert(arrive(nativeArea[25],25));colony.selected=1;
 for(int j=0;j<100;j++){openIndex();render(j%12,NULL);snap();}
 for(int j=0;j<100;j++){panoramaDraw(j*80);keysBar("Wake","Visit");rect(40,115,42,13,BG);int z=prominentArea(j*80);for(int k=0;k<8;k++)rect(42+k*5,120,3,k==z?5:3,k==z?SUN:DIM);snap();}
 fclose(shots);
}
