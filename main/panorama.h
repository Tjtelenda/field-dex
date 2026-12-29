#pragma once
// The LCD/DMA buffer stays internal. Only the second, temporary scene uses
// external memory. This is a viewer, not a simulation tick or a save path.
#ifdef ESP_PLATFORM
#include "esp_heap_caps.h"
#endif
static uint16_t *panoramaTile;
static bool panoramaInit(void){
 if(panoramaTile)return true;
#ifdef ESP_PLATFORM
 panoramaTile=heap_caps_malloc(128*128*sizeof *panoramaTile,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
#else
 static uint16_t hostTile[128*128];panoramaTile=hostTile;
#endif
 return panoramaTile!=NULL;
}
enum {PANO_SEGMENT=10000,PANO_STILL=2000};
static int panoramaOffset(uint32_t elapsed){
 int local=elapsed%PANO_SEGMENT;
 if(local<=PANO_STILL)return 0;
 // Cubic easing. Peak velocity 24 px/sec, so a 25Hz renderer crosses
 // at most one pixel between display updates. Integer math is wrap-safe.
 int64_t u=local-PANO_STILL,d=PANO_SEGMENT-PANO_STILL;
 return (128*u*u*(3*d-2*u)+d*d*d/2)/(d*d*d);
}
static uint16_t panoShade(uint16_t pixel,int amt){
 return __builtin_bswap16(blend565(__builtin_bswap16(pixel),BG,amt));
}
static void panoramaPaint(int z,int t){
 vista(z,t);gardenAir(z,t);
 // Extend the sky and foreground in the original palette. Sample before
 // painting the actors so neither a resident nor its thoughts are repeated.
 for(int j=0;j<14;j++)for(int i=0;i<128;i++)
  fb[128*j+i]=panoShade(fb[(z==0?27-j:14)*128+i],(14-j)*2);
 for(int j=98;j<128;j++)for(int i=0;i<128;i++)
  fb[128*j+i]=panoShade(fb[(97-(j-98)/3)*128+i],j-96);
 // Near foreground silhouettes at the outdoor diorama edge.
 for(int k=0;k<23;k++){
  int x=k*6+(k*13+z)%5,h=7+(k*19+z*11)%17;
  int sway=waveTri(t/10+k,4)/2;
  rect(x,128-h,2,h,BG);rect(x+sway,126-h,2,3,BG);
  rect(x-2,130-h,2,4,BG);rect(x+2,131-h,2,2,BG);
  if(k%5==2)rect(x+sway,124-h,2,2,terrain[z][5]);
 }
 gardenActors(z,t);
}
#include "clouds.h"
static void panoramaDraw(uint32_t elapsedMs){
 int z=(elapsedMs/PANO_SEGMENT)%8;
 int t=(int)(elapsedMs/40u),offset=panoramaTile?panoramaOffset(elapsedMs):0;
 uint16_t *screen=fb;
 // Preserve an interrupted garden selection, visuals and audio queue.
 __typeof__(garden) saved=garden;
 garden=(__typeof__(garden)){.z=z,.depth=BROWSE};
 if(offset<128)panoramaPaint(z,t);
 if(offset){
  garden.z=(z+1)%8;
  if(offset<128)fb=panoramaTile;
  panoramaPaint(garden.z,t);fb=screen;
  if(offset<128)for(int y=0;y<128;y++){
   uint16_t *line=screen+128*y;
   memmove(line,line+offset,2*(128-offset));
   memcpy(line+128-offset,panoramaTile+128*y,2*offset);
  }
 }
 garden=saved;
 cloudPass(128-offset,t,z);
 if(offset<=35||offset>=93){
  const char *name=gardenName[(z+(offset>=93))%8];
  text(4,5,name,1,BG);text(4,4,name,1,IVORY);
 }
 int pct=batteryPercent();
 if(pct>=0){
  rect(108,4,15,8,BG);rect(123,6,2,4,IVORY);rect(109,5,13,6,IVORY);
  rect(110,6,11,4,BG);rect(110,6,(pct*11+50)/100,4,pct<=15?RED:TEAL);
 }
}
