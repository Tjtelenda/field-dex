#include <stdlib.h>
#include <stdio.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
static uint8_t gameData[1353064],mem[524288];
static uint16_t display[16384];
typedef int esp_partition_t;
#define ESP_OK 0
static int esp_partition_read(const int *p,int a,void *b,size_t n){
 if(a<0x3f0000||a+n>0x400000)return 1;
 memcpy(b,mem+(a-0x3f0000),n);return 0;
}
static int esp_partition_write(const int *p,int a,const void *b,size_t n){
 if(a<0x3f0000||a+n>0x400000)return 1;
 memcpy(mem+(a-0x3f0000),b,n);return 0;
}
static int esp_partition_erase_range(const int *p,int a,size_t n){
 if(a<0x3f0000||a+n>0x400000)return 1;
 memset(mem+(a-0x3f0000),255,n);return 0;
}
static bool button(void){return false;}
static bool left_key(void){return false;}
static void flush(void){}
#include "main/research_port.h"
extern int saveMac(const void *p);
int setupGame(const char *path,const void *prior,int n){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 size_t r=fread(gameData,1,1353064,f);fclose(f);
 if(r!=1353064)return 0;
 static const int part=1;archivePart=&part;rom=gameData;fb=display;
 memset(mem,255,sizeof mem);
 memset(lifeFlash,255,sizeof lifeFlash);
 if(n==65536||n==sizeof mem)memcpy(mem,prior,n);
 if(n==sizeof mem)memcpy(lifeFlash,mem+65536,sizeof lifeFlash);
 storageFault=(n!=0&&n!=65536&&n!=sizeof mem)||!journalRead();researchInit(arc4random());clockResearch();return 1;
}
void saveGame(void){
 if(pending&&!storageFault){checkpoint();memcpy(mem+65536,lifeFlash,sizeof lifeFlash);if(!storageFault&&!saveMac(mem))storageFault=true;}
}
void physicalMac(int right);
void actGame(int code){
 if(code==3){researchBack();return;}
 if(code==4){if(tr.scene==LIVE)researchBack();saveGame();return;}
 if(tr.scene==CAMP&&tr.mode==RETURN&&code==1){campAt(GARDEN);return;}
 if(tr.scene==LIVE&&code==1&&(tr.mode==RUN||tr.mode==FISH))researchBack();
 else inputResearch(code==1);
}
void physicalMac(int right){
 int fast=tr.scene==LIVE&&(tr.mode==RUN||tr.mode==FISH);
 actGame(fast?!right:right);
}
void frameGame(unsigned char *dst){
 clockResearch();researchTick();if(tr.scene!=LIVE)saveGame();
 researchDraw();
 for(int i=0;i<16384;i++){
  int c=__builtin_bswap16(display[i]);dst[i*4]=(c>>11)*255/31;
  dst[i*4+1]=((c>>5)&63)*255/63;dst[i*4+2]=(c&31)*255/31;dst[i*4+3]=255;
 }
}
int checkGame(void){
 unsigned char rgba[65536];
 actGame(1);actGame(1);actGame(0);
 for(int j=0;j<80;j++)frameGame(rgba);
 printf("runner %d xp %u fault %d\n",tr.scene,book.xp,storageFault);if(tr.scene!=REPORT||!book.xp)return 0;
 actGame(0);actGame(0);actGame(1);actGame(1);
 if(tr.mode!=DETECT||tr.scene!=LIVE)return 0;
 tr.sel=tr.answer;actGame(1);frameGame(rgba);
 printf("quiz %d scene %d fault %d\n",tr.good,tr.scene,storageFault);return tr.good&&journalRead()&&!storageFault;
}
int campaignRestored(void){return !storageFault&&lastSeq>=2&&book.wins[DETECT]==1&&book.xp>=7&&tr.mode==GARDEN;}
