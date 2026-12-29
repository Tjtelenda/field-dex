#pragma once
// Last 64 KiB inside the previously blank 4 MiB Field archive region.
// Each 512-byte slot is committed with a separate final word. Never erase
// the sector holding the newest validated save. Foreign contents disable writes.
enum { JBASE=0x3f0000, JLEN=65536, JSLOT=512, JSLOTS=128 };
_Static_assert(ARCHIVE_SIZE<=JBASE,"archive must not touch journal");
typedef struct { uint32_t magic,sequence;Book data;uint32_t checksum; } Entry;
_Static_assert(sizeof(Entry)<JSLOT-4,"record too large");
#define JMAGIC 0x544C4201u
#define JCOMMIT 0x454E4421u
typedef union { uint8_t raw[JSLOT];uint32_t words[128];Entry entry; } Block;
static int lastSlot=-1;
static uint32_t lastSeq;
static uint32_t checkBytes(const uint8_t *p,int n){
 uint32_t h=~0u;while(n--){h^=*p++;for(int j=0;j<8;j++)h=(h>>1)^(0xedb88320u&-(h&1));}return ~h;
}
#include "colony_store.h"
static bool emptySlot(const Block *s){
 for(int i=0;i<128;i++)if(s->words[i]!=0xffffffffu)return false;
 return true;
}
// Preserve the v1 checksum and commit offset. Extension lives in 36 unused bytes.
_Static_assert(sizeof(Entry)==460,"save layout");
static bool oldGarden(const Block *s){
 for(int i=472;i<508;i++)if(s->raw[i]!=255)return false;
 return true;
}
static int gardenCode(const Block *s,int i){
 int pos=472+10*i/8;
 return (word(s->raw+pos)>>(10*i%8))&1023;
}
static bool gardenOK(const Block *s){
 if(oldGarden(s))return true;
 if(s->raw[502]==0x47&&s->raw[503]==3)return s->words[118]<COLONY_BLOCKS&&checkBytes(s->raw,504)==s->words[126];
 if(s->raw[502]!=0x47||(s->raw[503]!=1&&s->raw[503]!=2)||checkBytes(s->raw,504)!=s->words[126])return false;
 for(int i=0;i<24;i++)if(gardenCode(s,i)>988)return false;
 return true;
}
static bool validSlot(const Block *s){
 const Book *b=&s->entry.data;
 return s->entry.magic==JMAGIC&&s->words[127]==JCOMMIT&&s->entry.checksum==checkBytes(s->raw,sizeof(Entry)-4)&&b->biome<8&&b->filter<=9&&b->egg>=1&&b->egg<=64&&gardenOK(s);
}
static bool journalRead(void){
 if(!profileInit()||!extrasInit())return false;
 previousPrimary=previousProfile=-1;
 Block block;lastSlot=-1;lastSeq=0;lastColony=-1;lastColonyCRC=0;
 bool unknown=false;uint32_t seq[JSLOTS]={0};uint8_t ok[JSLOTS]={0};
 for(int i=0;i<JSLOTS;i++){
  if(!jread(i,&block,sizeof block))return false;
  if(emptySlot(&block))continue;
  if(block.entry.magic!=JMAGIC){unknown=true;continue;}
  if(validSlot(&block)){ok[i]=1;seq[i]=block.entry.sequence;}
 }
 bool broken=false;
 for(;;){
  int best=-1;
  for(int i=0;i<JSLOTS;i++)if(ok[i]&&(best<0||(int32_t)(seq[i]-seq[best])>0))best=i;
  profileReset();catchReset();memset(&colony,0,sizeof colony);memset(homeIndex,0,sizeof homeIndex);memset(attention,0,sizeof attention);
  if(best<0)return !unknown&&!broken;
  if(!jread(best,&block,sizeof block)||!validSlot(&block))return false;
  if(block.raw[503]==3&&(!loadColony(block.words[118],block.words[119])||!profileReadStamp(&block.raw[496]))){
   broken=true;ok[best]=0;continue;
  }
  if(block.raw[503]==3&&block.raw[484]==0x54&&validName((char *)&block.raw[485])){
   memcpy(trainerName,&block.raw[485],NAME_SIZE+1);trainerName[NAME_SIZE]=0;
  }
  // Preserve the prior committed allocation during upgrades and retries.
  int prev=-1;
  for(int j=0;j<JSLOTS;j++)if(ok[j]&&j!=best&&(prev<0||(int32_t)(seq[j]-seq[prev])>0))prev=j;
  if(prev>=0){
   Block older;
   if(!jread(prev,&older,sizeof older))return false;
   if(older.raw[503]==3){
    previousPrimary=older.words[118];
    previousProfile=older.raw[496]=='P'?(older.raw[497]&127):-1;
   }
  }
  if(block.raw[503]!=3)onboardingDone=1;
  lastSlot=best;lastSeq=seq[best];book=block.entry.data;
  if(profileSlot>=0)profileWarm(&eggStore,book.tides);
  if(block.raw[503]==3){
   if(block.raw[480]==0xa9&&block.raw[481]<=53){
    playing=block.raw[481];game=playing?playing:9;
    int g=block.raw[482],k=block.raw[483];
    if(g>0&&g<=53&&games[g-1].route>=0&&k<10&&routes[games[g-1].route][k].town){
     lastGame=g;lastStep=k;if(game==g)step=k;
    }
   }
   for(int i=0;i<24;i++){
    int z=i/3,k=i%3;
    homeIndex[z][k]=residentIndex(atHome(z,k)->species);
    attention[z][k]=(block.raw[460+i/2]>>((i%2)*4))&15;
   }
  }else{
   // Legacy saves only had aggregate progress. Restore all earned hatch slots.
   for(uint32_t j=0;j<book.hatches&&j<442;j++){
    int id=eggSpecies(j);colony.member[++colony.used]=makeLife(id,j+1);
   }
   if(oldGarden(&block)){
    for(int z=0;z<8;z++)if(book.pet[z]&&colony.used){
     int idx=(book.pet[z]-1)%colony.used+1;
     seatMember(nativeArea[colony.member[idx].species],idx);
    }
   }else for(int i=23;i>=0;i--){
    int id=residents[gardenCode(&block,i)];
    for(int j=1;j<=colony.used&&id;j++)if(colony.member[j].species==id){seatMember(nativeArea[id],j);break;}
   }
  }
  nextIdentity();return !unknown;
 }
}
static bool journalAppend(void){
 int i=(lastSlot+1)%JSLOTS;Block block,check;
 if(!jread(i,&check,sizeof check))return false;
 if(!emptySlot(&check)){
  i=((i+7)/8*8)%JSLOTS;
  if(lastSlot>=0&&i/8==lastSlot/8)return false;
  for(int j=i;j<i+8;j++){
   if(!jread(j,&check,sizeof check)||(!emptySlot(&check)&&check.entry.magic!=JMAGIC))return false;
  }
  if(!jerase(i))return false;
 }
 memset(&block,255,sizeof block);block.entry.magic=JMAGIC;
 block.entry.sequence=lastSeq+1;block.entry.data=book;
 block.entry.checksum=checkBytes(block.raw,sizeof(Entry)-4);
 uint32_t crc=checkBytes((uint8_t*)&colony,sizeof colony);
 int loc=lastColony;
 if(loc<0||loc>=PRIMARY_COUNT||crc!=lastColonyCRC||catchDirty()){
  loc=nextPrimary();
  if(!storeColony(loc,crc))return false;
 }
 block.words[118]=loc;block.words[119]=crc;block.raw[502]=0x47;block.raw[503]=3;
 for(int j=0;j<24;j+=2)block.raw[460+j/2]=attention[j/3][j%3]|(attention[(j+1)/3][(j+1)%3]<<4);
 block.raw[480]=0xa9;block.raw[481]=playing;block.raw[482]=lastGame;block.raw[483]=lastStep;
 block.raw[484]=0x54;memcpy(&block.raw[485],trainerName,NAME_SIZE+1);
 int newSlot;uint32_t newCRC;
 if(!profilePublish(&block.raw[496],&newSlot,&newCRC))return false;
 block.words[126]=checkBytes(block.raw,504);
 block.words[127]=JCOMMIT;
 if(!jwrite(i,0,&block,508)||!jwrite(i,508,&block.words[127],4))return false;
 if(!jread(i,&check,sizeof check)||!validSlot(&check)||memcmp(&block,&check,sizeof block))return false;
 previousPrimary=lastColony;previousProfile=profileSlot;
 if(profileSlot!=newSlot)profileEggs=eggStore;
 profileSlot=newSlot;profileCRC=newCRC;loadedMarkCRC=checkBytes((const uint8_t*)&readerMarks,sizeof readerMarks);
 loadedLeagueCRC=leagueCRC();
 lastSlot=i;lastSeq++;lastColony=loc;lastColonyCRC=crc;catchPublished();return true;
}
static void checkpoint(void){
 if(!pending||storageFault)return;
 badges();
 if(!journalAppend())storageFault=true;else pending=false;
}
