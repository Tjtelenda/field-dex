#pragma once
// Each game bank carries its own visitor roster. The Dex journal publishes
// the matching transaction number last. A staged bank alone cannot commit.
typedef struct {uint16_t slot;uint8_t mon[44],ot[11],name[11];} Visitor;
typedef struct {uint32_t magic,seq,tx;uint8_t owner[13],count;Visitor pal[5];uint32_t crc;} TradeBank;
_Static_assert(sizeof(TradeBank)<3968,"trade header bounds");
static TradeBank roster;
static bool tradeStage;
#define TRADE_MARK 0x33444e45u
static bool tradeRead(uint32_t a,uint32_t seq,TradeBank *r){
 if(!cartRead(a+128,r,sizeof *r))return false;
 if(r->magic==UINT32_MAX){
  for(unsigned i=0;i<sizeof *r;i++)if(((uint8_t*)r)[i]!=255)return false;
  memset(r,0,sizeof *r);return true;
 }
 return r->magic==0x314b4e4c&&r->seq==seq&&r->count<=5&&r->crc==cartCRC(0,r,offsetof(TradeBank,crc));
}
static bool tradeWrite(uint32_t a,uint32_t seq){
 if(!TR_TX)return !roster.count;
 TradeBank test;
 roster.magic=0x314b4e4c;roster.seq=seq;roster.tx=TR_TX;
 roster.crc=cartCRC(0,&roster,offsetof(TradeBank,crc));
 return cartWrite(a+128,&roster,sizeof roster)&&tradeRead(a,seq,&test)&&!memcmp(&test,&roster,sizeof test);
}
static bool tradeMark(uint32_t a){
 uint32_t marker=TRADE_MARK,v;
 return cartWrite(a+32,&marker,4)&&cartRead(a+32,&v,4)&&v==marker;
}
