#pragma once
#include "pocket.h"
#define CART_TAG 0x31424754u
#define RAM_TAG 0x31564247u
#define ACTIVE_CRC (isYellow?0x7d527d62u:isRed?0x9f7fdd53u:CART_CRC)
#define TR_TX (*(isYellow?&extras.trade.txY:isRed?&extras.trade.txR:&extras.trade.tx))
#define TR_VISITORS (*(isYellow?&extras.trade.visitorsY:isRed?&extras.trade.visitorsR:&extras.trade.visitors))
#include "pocket_store_fwd.h"
typedef struct {uint32_t tag,cart,seq,crc,header;} RamHeader;
static uint32_t pocketSeq,pocketHash;
static int pocketSlot;
static bool pocketEmpty(uint32_t off,int n){
 uint8_t b[512];
 for(int i=0;i<n;i+=sizeof b){
  if(!cartRead(off+i,b,sizeof b))return false;
  for(int j=0;j<sizeof b;j++)if(b[j]!=255)return false;
 }
 return true;
}
static bool pocketValid(uint32_t off,RamHeader *h){
 if(!cartRead(off,h,sizeof *h)||h->tag!=RAM_TAG||h->cart!=ACTIVE_CRC||h->header!=cartCRC(0,h,16))return false;
 uint8_t b[512];uint32_t crc=0;
 for(int i=0;i<CART_SAVE;i+=sizeof b){
  if(!cartRead(off+4096+i,b,sizeof b))return false;
  crc=cartCRC(crc,b,sizeof b);
 }
 return crc==h->crc;
}
#ifdef TRADE_WALLET
#include "trade_store.h"
#endif
static bool pocketRestore(uint8_t*ram){
 #ifdef TRADE_WALLET
 memset(&roster,0,sizeof roster);
 uint32_t finalSeq=0;bool anyFinal=false;
 #endif
 pocketSlot=-1;pocketSeq=0;bool broken=false;
 for(int i=0;i<2;i++){
  uint32_t off=RAM_BASE+65536*i;
  RamHeader h;
  if(pocketValid(off,&h)){
#ifdef TRADE_WALLET
   TradeBank r;uint32_t mark;
   if(!tradeRead(off,h.seq,&r)||!cartRead(off+32,&mark,4))return false;
   if(mark==TRADE_MARK&&(!anyFinal||(int32_t)(h.seq-finalSeq)>0)){anyFinal=true;finalSeq=h.seq;}
   if(r.tx!=TR_TX&&!(mark==TRADE_MARK&&!TR_TX&&!r.count)) {broken=true;continue;}
#endif
   if(pocketSlot<0||(int32_t)(h.seq-pocketSeq)>0){
    if(!cartRead(off+4096,ram,CART_SAVE))return false;
    pocketSeq=h.seq;pocketSlot=i;
#ifdef TRADE_WALLET
    roster=r;
#endif
   }
  }else if(!pocketEmpty(off,65536)){
   if(!cartRead(off,&h,sizeof h)||h.tag!=RAM_TAG||h.cart!=ACTIVE_CRC)return false;
   broken=true;
  }
 }
 #ifdef TRADE_WALLET
 if((anyFinal&&(pocketSlot<0||(int32_t)(finalSeq-pocketSeq)>0))||TR_VISITORS!=roster.count||
    (pocketSlot<0&&TR_TX))return false;
 if(!TR_TX&&roster.tx){TR_TX=roster.tx;pending=true;}
#endif
 if(pocketSlot<0){if(broken)return false;memset(ram,255,CART_SAVE);}
 pocketHash=cartCRC(0,ram,CART_SAVE);
 return true;
}
typedef struct {uint32_t tag,seq,size,crc,level,check;} CartFreeze;
static int cartLevel;
static uint8_t *quickPoint;
static int quickSize;
static bool readPoint(uint32_t a,uint32_t seq){
 CartFreeze h;
 if(!quickPoint||!cartRead(a+64,&h,sizeof h)||h.tag!=0x31545350||h.seq!=seq||h.size<1||h.size>SNAP_CAP||
  h.level>5||h.check!=cartCRC(0,&h,20)||!cartRead(a+0x9000,quickPoint,h.size)||cartCRC(0,quickPoint,h.size)!=h.crc)return false;
 quickSize=h.size;cartLevel=h.level;return true;
}
static bool storeCart(uint8_t *ram,int n){
#ifdef TRADE_WALLET
 if(roster.count&&(memcmp(roster.owner,ram+0x2598,11)||memcmp(roster.owner+11,ram+0x2605,2)))return false;
#endif
 uint32_t crc=cartCRC(0,ram,CART_SAVE);
 if(!n&&crc==pocketHash){
#ifdef TRADE_WALLET
  return !tradeStage;
#else
  return true;
#endif
 }
 RamHeader h={RAM_TAG,ACTIVE_CRC,pocketSeq+1,crc,0},readback;
 h.header=cartCRC(0,&h,16);
 int next=pocketSlot==0?1:0;
 uint32_t off=RAM_BASE+65536*next;
 if(!cartErase(off,65536)||!cartWrite(off,&h,16)||!cartWrite(off+4096,ram,CART_SAVE))return false;
#ifdef TRADE_WALLET
 if(!tradeWrite(off,h.seq))return false;
#endif
 if(n){
  CartFreeze snap={0x31545350,h.seq,n,cartCRC(0,quickPoint,n),cartLevel,0};
  snap.check=cartCRC(0,&snap,20);
  if(!cartWrite(off+0x9000,quickPoint,n)||!cartWrite(off+64,&snap,sizeof snap)||!readPoint(off,h.seq))return false;
 }
 if(!cartWrite(off+16,&h.header,4)||!pocketValid(off,&readback)||readback.seq!=h.seq)return false;
#ifdef TRADE_WALLET
 if(TR_TX&&!tradeStage&&!tradeMark(off))return false;
#endif
 pocketHash=crc;pocketSeq=h.seq;pocketSlot=next;
 return true;
}
static bool pocketCommit(uint8_t *ram){return storeCart(ram,0);}
