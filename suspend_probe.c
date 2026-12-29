#include <stdio.h>
#include <assert.h>
#include <zlib.h>
#include "main/gbcore.c"
static uint32_t cartCRC(uint32_t c,const void*p,int n){return crc32(c,p,n);}
#include "main/cart_sleep.h"
static uint8_t original[CART_SIZE],copy[CART_SIZE],save[CART_SAVE],snapshotData[SNAP_CAP];
static uint16_t panelBuf[128*128];
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(original,1,CART_SIZE,f)==CART_SIZE);fclose(f);
 uint32_t id=cartCRC(0,original,CART_SIZE);
 bool yellow=id==0x7d527d62;
 assert(yellow||id==0xd6da8a1a||id==0x9f7fdd53);
 SleepTicket t=ticketFor(id,5);
 assert(matchTicket(t,id,5)&&!matchTicket(t,id,7)&&!matchTicket(t,id+1,5));
 t.check^=1;assert(!matchTicket(t,id,5));
 memcpy(copy,original,CART_SIZE);
 pocketNewDefaults(copy,save,yellow);
 assert(!memcmp(copy,original,CART_SIZE));
 for(int fast=0;fast<=1;fast++){
  memset(save,255,sizeof save);
  if(fast)pocketNewDefaults(copy,save,yellow);
  assert(pocketInit(copy,save,panelBuf));
  int off=yellow?0x1354:0x1355;
  bool hit=false;
  for(int i=0;i<1600;i++){
   assert(pocketFrame(i>250&&i%40<4?8:0,true));
   if(core->wram[off]==(fast?1:3)&&core->wram[off+3]==1){hit=true;break;}
  }
  assert(hit);
  int n=pocketFreeze(snapshotData);assert(n>0);
  assert(pocketFrame(0,true));
  uint32_t video=cartCRC(0,panelBuf,sizeof panelBuf);
  pocketClose();assert(pocketInit(copy,save,panelBuf)&&pocketThaw(snapshotData,n));
  assert(pocketFrame(0,true)&&cartCRC(0,panelBuf,sizeof panelBuf)==video);
  pocketClose();
 }
 puts("PASS Medium baseline / Fast on blank, nonblank untouched, ticket guards, thaw next frame");
}
