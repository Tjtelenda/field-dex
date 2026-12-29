#pragma once
#include <stddef.h>
// The last three snapshot slots are reused as rotating sidecars. A legacy primary
// in that range remains valid until at least two later commits replace it.
// The base Colony, 512-byte log and fish tail retain their exact on-flash layout.
enum {PRIMARY_COUNT=11,PROFILE_START=sizeof(CHeader),EGGS_START=PROFILE_START+sizeof(TrainerProfile)};
_Static_assert(EGGS_START+sizeof(EggStore)<CSTRIDE&&(int)NICK_SLOTS==(int)MAX_PARTNERS,"profile capacity");
enum {MARK_START=EGGS_START+sizeof(EggStore)};
typedef struct {Bookmarks body;uint32_t crc;} SavedMarks;
_Static_assert(MARK_START+sizeof(SavedMarks)<CSTRIDE,"bookmark bounds");
// The league follows bookmarks in the previously unused part of a sidecar.
// Keep all existing offsets and the original journal and profile checksums.
enum {LEAGUE_START=MARK_START+sizeof(SavedMarks)};
typedef struct {uint32_t tag;League data;uint32_t crc;} LeagueSave;
_Static_assert(LEAGUE_START+sizeof(LeagueSave)<=CSTRIDE,"league bounds");
_Static_assert(offsetof(League,track)==216&&sizeof(League)==244,"league version");
static uint32_t loadedLeagueCRC;
static uint32_t leagueCRC(void){return checkBytes((const uint8_t*)&progress,sizeof progress);}
// Bind progress to the journal's existing profile hash via the reserved pad.
// This prevents torn writes that reuse a stale profile allocation from
// satisfying a newer journal entry with a different league generation.
static uint16_t leagueTag(uint32_t crc){
 static const League blank={0};
 if(crc==checkBytes((const uint8_t*)&blank,sizeof blank))return 0;
 unsigned tag=(crc>>16)^(crc&65535);return tag?tag:1;
}
static bool readLeague(int slot){
 LeagueSave l;
 if(!lifeRead(slot,LEAGUE_START,&l,sizeof l))return false;
 bool blank=true;
 for(int i=0;i<sizeof l;i++)if(((uint8_t*)&l)[i]!=255){blank=false;break;}
 if(blank)return !dexProfile.pad[0]&&!dexProfile.pad[1]; // legacy only
 uint16_t tag;memcpy(&tag,dexProfile.pad,2);
 if(l.tag==0x3147454cu){
  enum {oldSize=offsetof(League,track)};
  static const uint8_t blankV1[oldSize]={0};
  uint32_t crc;memcpy(&crc,(uint8_t*)&l+4+oldSize,4);
  if(crc!=checkBytes((const uint8_t*)&l.data,oldSize))return false;
  uint16_t fold=(crc>>16)^(crc&65535);
  if(tag!=(crc==checkBytes(blankV1,oldSize)?0:(fold?fold:1)))return false;
  memset((uint8_t*)&l.data+oldSize,0,sizeof l.data-oldSize);
  l.crc=crc;
 }else if(l.tag!=0x3247454cu||l.crc!=checkBytes((const uint8_t*)&l.data,sizeof l.data)||tag!=leagueTag(l.crc))return false;
 for(int m=0;m<6;m++)if(l.data.tier[m]>=leagueChoices(m)||l.data.board[m]>8||l.data.ranks[m]>5)return false;
 if(l.data.candy>99)return false;
 unsigned seen=0;
 for(int z=0;z<8;z++){
  int d=l.data.decor[z];if(!d)continue;
  if(d>LAST_RELIC||(seen&(1u<<d))||(d>=7&&nativeArea[legendaryDecorSpecies(d)]!=z))return false;
  seen|=1u<<d;
 }
 progress=l.data;loadedLeagueCRC=l.crc;return true;
}
static uint32_t loadedMarkCRC;
static int profileSlot=-1,previousProfile=-1,previousPrimary=-1;
static uint32_t profileCRC;
// Advance the inactive eggs from their last saved baseline. Reusing that
// baseline avoids erasing a 32 KiB profile block for every minute of idle.
static EggStore profileEggs;
static void profileWarm(EggStore *tray,uint32_t now){
 uint32_t dt=now-tray->savedTides;
 for(int i=0;i<8;i++)if(i!=tray->active&&tray->egg[i].serial){
  unsigned limit=labNeed(tray->egg[i].species);
  unsigned heat=tray->heat[i]+(dt>limit?limit:dt)*(tray->boost[i]==1?incubatorRate():1);
  tray->heat[i]=heat>limit?limit:heat;
 }
}
enum { EXTRA_START=12288 };
_Static_assert(LEAGUE_START+sizeof(LeagueSave)<=EXTRA_START&&EXTRA_START+sizeof(FieldExtras)<=CSTRIDE,"extension overlap");
static uint32_t profileHash(const EggStore *tray){
 uint32_t pair[]={checkBytes((const uint8_t*)&dexProfile,sizeof dexProfile),checkBytes((const uint8_t*)tray,sizeof *tray)};
 if(dexProfile.version==2){
  uint32_t fields[]={pair[0],pair[1],checkBytes((const uint8_t*)&extras,sizeof extras)};
  return checkBytes((const uint8_t*)fields,sizeof fields);
 }
 return checkBytes((const uint8_t*)pair,sizeof pair);
}
static void profileReset(void){
 memset(&progress,0,sizeof progress);loadedLeagueCRC=leagueCRC();
 memset(&readerMarks,0,sizeof readerMarks);loadedMarkCRC=0;
 memset(&dexProfile,0,sizeof dexProfile);memset(&eggStore,0,sizeof eggStore);
 memset(&extras,0,sizeof extras);dexProfile.version=1;profileSlot=-1;profileCRC=0;
}
static int nextPrimary(void){
 int i=(lastColony+1)%PRIMARY_COUNT;
 if(i==previousPrimary)i=(i+1)%PRIMARY_COUNT;
 return i;
}
static int nextProfile(void){
 int i=profileSlot<PRIMARY_COUNT?PRIMARY_COUNT:profileSlot;
 for(int k=0;k<COLONY_BLOCKS-PRIMARY_COUNT;k++){
  i=i+1==COLONY_BLOCKS?PRIMARY_COUNT:i+1;
  if(i!=profileSlot&&i!=previousProfile&&i!=lastColony&&i!=previousPrimary)return i;
 }
 return -1;
}
static bool profileCompare(int slot,int off,const void *ptr,int n){
 uint8_t buf[256];
 for(int i=0;i<n;i+=sizeof buf){
  int len=n-i<(int)sizeof buf?n-i:(int)sizeof buf;
  if(!lifeRead(slot,off+i,buf,len)||memcmp(buf,(const uint8_t *)ptr+i,len))return false;
 }
 return true;
}
static bool profileWrite(int slot,uint32_t crc){
 if(slot<PRIMARY_COUNT||slot>=COLONY_BLOCKS||slot==lastColony||slot==previousPrimary||slot==profileSlot||slot==previousProfile)return false;
 // Use the old allocation envelope so rollback firmware can reclaim the block.
 // Sidecars are referenced only from journal bytes 496..501, never from word 118.
 LeagueSave league={0x3247454cu,progress,leagueCRC()};
 SavedMarks tail={readerMarks,checkBytes((uint8_t*)&readerMarks,sizeof readerMarks)};
 CHeader h={CMAGIC,sizeof colony,crc,lastSeq+1},old;
 if(!lifeRead(slot,0,&old,sizeof old))return false;
 bool erase=old.magic==CMAGIC&&old.size==sizeof colony;
 if(!erase){
  uint8_t buf[256];
  for(int offset=0;offset<CSTRIDE;offset+=sizeof buf){
   if(!lifeRead(slot,offset,buf,sizeof buf))return false;
   for(int j=0;j<(int)sizeof buf;j++)if(buf[j]!=255)return false;
  }
 }
#ifdef ESP_PLATFORM
 int address=CBASE+slot*CSTRIDE;
 if((erase&&esp_partition_erase_range(archivePart,address,CSTRIDE)!=ESP_OK)||
   esp_partition_write(archivePart,address,&h,sizeof h)!=ESP_OK||
   esp_partition_write(archivePart,address+PROFILE_START,&dexProfile,sizeof dexProfile)!=ESP_OK||
   esp_partition_write(archivePart,address+EGGS_START,&eggStore,sizeof eggStore)!=ESP_OK||
   esp_partition_write(archivePart,address+LEAGUE_START,&league,sizeof league)!=ESP_OK||
   esp_partition_write(archivePart,address+EXTRA_START,&extras,sizeof extras)!=ESP_OK||
   esp_partition_write(archivePart,address+MARK_START,&tail,sizeof tail)!=ESP_OK)return false;
#else
 if(lifeFault==4)return false;
 uint8_t *base=lifeFlash+slot*CSTRIDE;
 memset(base,255,CSTRIDE);memcpy(base,&h,sizeof h);
 if(lifeFault==5)return false;
 memcpy(base+PROFILE_START,&dexProfile,sizeof dexProfile);
 if(lifeFault==6)return false;
 if(lifeFault==7)return false;
 memcpy(base+EXTRA_START,&extras,sizeof extras);
 memcpy(base+LEAGUE_START,&league,sizeof league);
 memcpy(base+EGGS_START,&eggStore,sizeof eggStore);memcpy(base+MARK_START,&tail,sizeof tail);
#endif
 return profileCompare(slot,EXTRA_START,&extras,sizeof extras)&&profileCompare(slot,LEAGUE_START,&league,sizeof league)&&profileCompare(slot,MARK_START,&tail,sizeof tail)&&profileCompare(slot,0,&h,sizeof h)&&profileCompare(slot,PROFILE_START,&dexProfile,sizeof dexProfile)&&profileCompare(slot,EGGS_START,&eggStore,sizeof eggStore);
}
static bool profileLoad(int slot,const uint8_t *stamp){
 if(slot<PRIMARY_COUNT||slot>=COLONY_BLOCKS||slot==lastColony)return false;
 CHeader h;
 if(!lifeRead(slot,0,&h,sizeof h)||h.magic!=CMAGIC||h.size!=sizeof colony||
    !lifeRead(slot,PROFILE_START,&dexProfile,sizeof dexProfile)||
    !lifeRead(slot,EGGS_START,&eggStore,sizeof eggStore)||
    (dexProfile.version==2&&!lifeRead(slot,EXTRA_START,&extras,sizeof extras))||h.crc!=profileHash(&eggStore))return false;
 if((dexProfile.version!=1&&dexProfile.version!=2)||onboardingDone>1||starterIndex>colony.used||pendingHatch>colony.used||
    eggStore.active>=8||eggStore.uses>9)return false;
 if(dexProfile.version==2&&!trailValid())return false;
 for(int i=0;i<8;i++){
  Individual *e=&eggStore.egg[i];
  if(eggStore.shell[i]>64||eggStore.boost[i]>2||
     (e->serial&&(e->species>1025||!residentIndex(e->species))))return false;
 }
 for(int i=0;i<NICK_SLOTS;i++)if(!nicknameOK(dexProfile.nick[i]))return false;
 uint32_t expected;memcpy(&expected,stamp+2,4);
 if(stamp[1]&128){
  uint8_t fish[6]={'F',1};uint32_t fcrc=expected^h.crc;
  memcpy(fish+2,&fcrc,4);if(!catchVerify(fish))return false;
 }else if(expected!=h.crc)return false;
 SavedMarks tail;
 if(!lifeRead(slot,MARK_START,&tail,sizeof tail))return false;
 if(checkBytes((const uint8_t*)&tail.body,sizeof tail.body)==tail.crc)readerMarks=tail.body;
 loadedMarkCRC=checkBytes((const uint8_t*)&readerMarks,sizeof readerMarks);
 if(!readLeague(slot))return false;
 profileEggs=eggStore;profileSlot=slot;profileCRC=h.crc;return true;
}
static bool profileReadStamp(const uint8_t *stamp){
 if(stamp[0]=='P')return profileLoad(stamp[1]&127,stamp);
 onboardingDone=1;return catchVerify(stamp);
}
static bool profilePublish(uint8_t *stamp,int *newSlot,uint32_t *newCRC){
 dexProfile.version=2;
 uint16_t tag=leagueTag(leagueCRC());memcpy(dexProfile.pad,&tag,2);
 EggStore projected=profileEggs;int slot=profileSlot;
 if(slot>=0)profileWarm(&projected,book.tides);
 bool passive=slot>=0&&!memcmp(&projected,&eggStore,sizeof projected);
 uint32_t crc=profileHash(passive?&profileEggs:&eggStore);
 uint32_t mc=checkBytes((const uint8_t*)&readerMarks,sizeof readerMarks);
 if(slot<0||crc!=profileCRC||mc!=loadedMarkCRC||leagueCRC()!=loadedLeagueCRC){
  eggStore.savedTides=book.tides;crc=profileHash(&eggStore);
  slot=nextProfile();if(slot<0||!profileWrite(slot,crc))return false;
 }
 *newSlot=slot;*newCRC=crc;
 catchStamp(stamp);
 if(stamp[0]=='F'){
  uint32_t fcrc;memcpy(&fcrc,stamp+2,4);crc^=fcrc;slot|=128;
 }
 stamp[0]='P';stamp[1]=slot;memcpy(stamp+2,&crc,4);
 return true;
}
