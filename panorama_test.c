#include <assert.h>
#include <stdlib.h>
#include <limits.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
#include "main/expedition.h"
#include "main/trail_art.h"
#include "main/panorama.h"
static uint8_t data[ARCHIVE_SIZE];
static uint16_t display[128*128],same[128*128];
int main(int argc,char **argv){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;researchInit(380);
 FILE *shots=argc>1?fopen(argv[1],"wb"):NULL;
 batteryState.percent=57;
 panoramaDraw(6000); // No scratch available.
 assert(panoramaInit()&&panoramaInit());
 for(int z=0;z<8;z++)for(int i=1;i<=988&&population(z)<3;i++){
  int id=residents[i];if(nativeArea[id]==z)assert(arrive(z,id));
 }
 colony.member[1].flags|=1;colony.selected=1;
 colony.walking=lifeID(&colony.member[3]);
 garden.depth=CARE;garden.focus=1;garden.cry=7;garden.flash=25;garden.wait=6;
 __typeof__(garden) before=garden;Book bk=book;Colony cl=colony;Trip trip=tr;
 uint32_t seed=rndState;bool dirty=pending;
 for(unsigned i=0;i<80000;i+=40){
  int x=panoramaOffset(i);assert(x>=0&&x<=128);
  if(i%10000){int dx=x-panoramaOffset(i-40);assert(dx==0||dx==1);}
  panoramaDraw(i);
  assert(fb==display&&!memcmp(&before,&garden,sizeof garden));
  if(shots&&(i%10000==1040||i%10000==6000))fwrite(display,1,sizeof display,shots);
 }
 if(shots)fclose(shots);
 for(int k=0;k<8;k++){
  int t=10000*k+6000;
  memset(display,255,sizeof display);panoramaDraw(t);memcpy(same,display,sizeof same);
  memset(display,0,sizeof display);panoramaDraw(t);assert(!memcmp(display,same,sizeof same));
 }
 panoramaDraw(UINT32_MAX);panoramaDraw(0);
 assert(!memcmp(&bk,&book,sizeof book)&&!memcmp(&cl,&colony,sizeof colony)&&!memcmp(&trip,&tr,sizeof trip));
 assert(rndState==seed&&pending==dirty&&fb==display);
 puts("8 habitats, 2000 frames, deterministic transitions, one-pixel steps, fallback, wrap, state restored");
}
