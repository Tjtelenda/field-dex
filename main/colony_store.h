#pragma once
// Separate rotating snapshots in the unused tail of the existing archive. Publish
// only by committing a checked 512-byte journal record pointing to that snapshot.
enum {CBASE=0x380000,CSTRIDE=32768,COLONY_BLOCKS=14,CMAGIC=0x33444c46};
_Static_assert(ARCHIVE_SIZE<=CBASE&&CBASE+COLONY_BLOCKS*CSTRIDE==0x3f0000,"colony overlap");
typedef struct {uint32_t magic,size,crc,serial;} CHeader;
#include "catch_records.h"
enum { CATCH_OFFSET=sizeof(CHeader)+sizeof(Colony) };
_Static_assert(sizeof(CatchRecord)==12&&CATCH_OFFSET+sizeof catchRecords<=CSTRIDE,"fish records overlap");
_Static_assert(485+NAME_SIZE+1<=496,"trainer name overlaps catch journal stamp");
static int lastColony=-1;
static uint32_t lastColonyCRC;
#ifndef ESP_PLATFORM
static uint8_t lifeFlash[COLONY_BLOCKS*CSTRIDE];
static int lifeFault;
#endif
static bool lifeRead(int slot,int off,void *ptr,int n){
 if(slot<0||slot>=COLONY_BLOCKS||off<0||off+n>CSTRIDE)return false;
#ifdef ESP_PLATFORM
 return esp_partition_read(archivePart,CBASE+slot*CSTRIDE+off,ptr,n)==ESP_OK;
#else
 memcpy(ptr,lifeFlash+slot*CSTRIDE+off,n);return true;
#endif
}
// Existing Colony header, size, CRC and journal version remain byte-compatible.
// Six bytes of journal slack bind the separately stored tail to this commit.
// Old firmware can restore the original colony, ignoring the fishing extension.
static void catchStamp(uint8_t *dst){
 if(!catchRecords[0].species)return; // existing saves keep the erased stamp
 uint32_t crc=checkBytes((const uint8_t *)catchRecords,sizeof catchRecords);
 dst[0]='F';dst[1]=1;memcpy(dst+2,&crc,4);
}
static bool catchVerify(const uint8_t *src){
 catchReset();
 if(src[0]==255&&src[1]==255)return true;
 if(src[0]!='F'||src[1]!=1||!lifeRead(lastColony,CATCH_OFFSET,catchRecords,sizeof catchRecords))return false;
 uint32_t crc;memcpy(&crc,src+2,4);
 if(checkBytes((const uint8_t *)catchRecords,sizeof catchRecords)!=crc)return false;
 for(int i=0;i<CATCH_CAPACITY;i++){
  CatchRecord r=catchRecords[i];
  if(!r.species){if(!i||r.mm||r.grams)return false;continue;}
  if(r.species>1025||!r.mm||!r.grams||(i&&!catchRecords[i-1].species))return false;
  for(int j=0;j<i;j++)if(catchRecords[j].species==r.species)return false;
 }
 return true;
}
#include "profile_store.h"
static bool storeColony(int slot,uint32_t crc){
 CHeader h={CMAGIC,sizeof colony,crc,lastSeq+1},old;
 if(slot==lastColony||!lifeRead(slot,0,&old,sizeof old))return false;
 bool erase=old.magic==CMAGIC;
 if(erase&&old.size!=sizeof colony)return false;
 uint8_t chunk[512];
 if(!erase)for(int j=0;j<CSTRIDE;j+=sizeof chunk){
  if(!lifeRead(slot,j,chunk,sizeof chunk))return false;
  for(int k=0;k<sizeof chunk;k++)if(chunk[k]!=255)return false;
 }
#ifdef ESP_PLATFORM
 int address=CBASE+slot*CSTRIDE;
 if(erase&&esp_partition_erase_range(archivePart,address,CSTRIDE)!=ESP_OK)return false;
 if(esp_partition_write(archivePart,address,&h,sizeof h)!=ESP_OK||
    esp_partition_write(archivePart,address+sizeof h,&colony,sizeof colony)!=ESP_OK)return false;
 if(catchRecords[0].species&&esp_partition_write(archivePart,address+CATCH_OFFSET,catchRecords,sizeof catchRecords)!=ESP_OK)return false;
#else
 if(lifeFault==1)return false;
 uint8_t *base=lifeFlash+slot*CSTRIDE;
 memset(base,255,CSTRIDE);memcpy(base,&h,sizeof h);
 if(lifeFault==2)return false;
 memcpy(base+sizeof h,&colony,sizeof colony);
 if(lifeFault==3)return false;
 if(catchRecords[0].species)memcpy(base+CATCH_OFFSET,catchRecords,sizeof catchRecords);
#endif
 if(!lifeRead(slot,0,&old,sizeof old)||memcmp(&old,&h,sizeof h))return false;
 for(int j=0;j<sizeof colony;j+=sizeof chunk){
  int bytes=sizeof colony-j<sizeof chunk?sizeof colony-j:sizeof chunk;
  if(!lifeRead(slot,sizeof h+j,chunk,bytes)||memcmp(chunk,(uint8_t*)&colony+j,bytes))return false;
 }
 if(catchRecords[0].species)for(int j=0;j<sizeof catchRecords;j+=sizeof chunk){
  int bytes=sizeof catchRecords-j<sizeof chunk?sizeof catchRecords-j:sizeof chunk;
  if(!lifeRead(slot,CATCH_OFFSET+j,chunk,bytes)||memcmp(chunk,(uint8_t*)catchRecords+j,bytes))return false;
 }
 return true;
}
static bool loadColony(int slot,uint32_t crc){
 CHeader h;
 if(!lifeRead(slot,0,&h,sizeof h)||h.magic!=CMAGIC||h.size!=sizeof colony||h.crc!=crc||
    !lifeRead(slot,sizeof h,&colony,sizeof colony)||checkBytes((uint8_t*)&colony,sizeof colony)!=crc)return false;
 if(colony.used>MAX_PARTNERS||colony.selected>colony.used||colony.last>colony.used)return false;
 for(int j=1;j<=colony.used;j++){
  const Individual *p=&colony.member[j];
  if(!p->serial||!residentIndex(p->species))return false;
 }
 for(int z=0;z<8;z++)for(int k=0;k<3;k++){
  if(colony.home[z][k]>colony.used)return false;
  if(colony.home[z][k]&&nativeArea[atHome(z,k)->species]!=z)return false;
 }
 lastColony=slot;lastColonyCRC=crc;return true;
}
