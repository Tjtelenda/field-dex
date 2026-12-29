#pragma once
// 342 sectors hold three species each. The last sector is a redo log.
// Artwork occupies [0,1962835) of the same 4 MiB reserved graphics slot.
enum {VL_OFFSET=0x200000, VL_PAGE=4096, VL_COUNT=342, VL_BYTES=(VL_COUNT+1)*VL_PAGE};
#define VL_MAGIC 0x31424c56u
typedef struct {uint32_t magic,slot,mask;print_t sample[3][3];uint32_t crc;} VoiceSector;
_Static_assert(sizeof(print_t)==360&&sizeof(VoiceSector)<=VL_PAGE&&VL_OFFSET+VL_BYTES<=0x400000,"Voice storage");
static VoiceSector vlBuf;
static uint8_t vlSeen[VL_COUNT];
static bool vlReady;
static int vlTotal;
#ifdef ESP_PLATFORM
static const esp_partition_t *vlPart;
static bool vlRead(int slot,VoiceSector *b){
 return vlPart&&slot>=0&&slot<=VL_COUNT&&esp_partition_read(vlPart,VL_OFFSET+slot*VL_PAGE,b,sizeof *b)==ESP_OK;
}
static bool vlErase(int slot){
 return vlPart&&slot>=0&&slot<=VL_COUNT&&esp_partition_erase_range(vlPart,VL_OFFSET+slot*VL_PAGE,VL_PAGE)==ESP_OK;
}
static bool vlWrite(int slot,const VoiceSector *b){
 return vlPart&&slot>=0&&slot<=VL_COUNT&&esp_partition_write(vlPart,VL_OFFSET+slot*VL_PAGE,b,sizeof *b)==ESP_OK;
}
#else
static bool vlRead(int,VoiceSector *);
static bool vlWrite(int,const VoiceSector *);
static bool vlErase(int);
#endif
static uint32_t vlCRC(const VoiceSector *b){
 const uint8_t *p=(const uint8_t *)b;uint32_t h=~0u;
 for(int i=0;i<sizeof(*b)-4;i++){h^=p[i];for(int j=0;j<8;j++)h=(h>>1)^((h&1)?0xedb88320u:0);}
 return ~h;
}
static bool vlValid(const VoiceSector *b){
 return b->magic==VL_MAGIC&&b->slot<VL_COUNT&&b->mask<8&&(b->slot<VL_COUNT-1||b->mask<4)&&b->crc==vlCRC(b);
}
static bool vlBlank(void){
 for(int i=0;i<sizeof vlBuf;i++)if(((uint8_t*)&vlBuf)[i]!=255)return false;
 return true;
}
static bool vlCommit(int slot){
 uint32_t crc=vlBuf.crc;
 return vlErase(slot)&&vlWrite(slot,&vlBuf)&&vlRead(slot,&vlBuf)&&vlValid(&vlBuf)&&vlBuf.crc==crc;
}
static bool vlMount(void){
 vlReady=false;vlTotal=0;
#ifdef ESP_PLATFORM
 vlPart=esp_partition_find_first(ESP_PARTITION_TYPE_APP,ESP_PARTITION_SUBTYPE_APP_OTA_0,NULL);
 if(!vlPart||vlPart->address!=0x20000||vlPart->size!=0x400000)return false;
#endif
 if(!vlRead(VL_COUNT,&vlBuf))return false;
 if(vlValid(&vlBuf)){
  if(!vlCommit(vlBuf.slot)||!vlErase(VL_COUNT))return false;
 }else if(!vlBlank()&&vlBuf.magic!=VL_MAGIC)return false;
 for(int s=0;s<VL_COUNT;s++){
  if(!vlRead(s,&vlBuf))return false;
  if(vlBlank())vlSeen[s]=0;
  else if(vlValid(&vlBuf)&&vlBuf.slot==s)vlSeen[s]=vlBuf.mask;
  else return false;
  vlTotal+=__builtin_popcount(vlSeen[s]);
 }
 memset(&vlBuf,0,sizeof vlBuf);vlReady=true;return true;
}
static bool vlKnown(int id){
 return vlReady&&id>=1&&id<=1025&&(vlSeen[(id-1)/3]&(1<<((id-1)%3)));
}
static bool vlSave(int id,const print_t *takes){
 if(!vlReady||id<1||id>1025)return false;
 int slot=(id-1)/3,k=(id-1)%3;
 bool had=vlKnown(id);
 if(!vlRead(slot,&vlBuf))return false;
 if(vlBlank()){if(vlSeen[slot])return false;memset(&vlBuf,0,sizeof vlBuf);vlBuf.magic=VL_MAGIC;vlBuf.slot=slot;}
 else if(vlBuf.slot!=slot||vlBuf.mask!=vlSeen[slot]||!vlValid(&vlBuf))return false;
 if(takes){memcpy(vlBuf.sample[k],takes,sizeof vlBuf.sample[k]);vlBuf.mask|=1u<<k;}
 else{memset(vlBuf.sample[k],0,sizeof vlBuf.sample[k]);vlBuf.mask&=~(1u<<k);}
 vlBuf.crc=vlCRC(&vlBuf);
 if(!vlCommit(VL_COUNT)||!vlCommit(slot)||!vlErase(VL_COUNT)){vlReady=false;return false;}
 vlSeen[slot]=vlBuf.mask;vlTotal+=(takes!=NULL)-had;memset(&vlBuf,0,sizeof vlBuf);return true;
}
static bool vlClear(void){
 if(!vlReady||!vlErase(VL_COUNT))return false;
 for(int s=0;s<VL_COUNT;s++)if(vlSeen[s]&&!vlErase(s)){vlReady=false;return false;}
 return vlMount();
}
static int vlDistance(const print_t *x,const print_t *y){
 return cost(x,y)*11500/(1+magnitude(x)+magnitude(y));
}
static void vlCompare(const print_t *x,int group){
 if(!vlReady||!vlTotal||group<1||group>9)return;
 for(int s=0;s<VL_COUNT;s++)if(vlSeen[s]){
  int first=s*3+1,last=first+2>1025?1025:first+2;
  if(group<chart(first)[18]||group>chart(last)[18])continue;
  if(!vlRead(s,&vlBuf)||!vlValid(&vlBuf)||vlBuf.slot!=s){vlReady=false;return;}
  for(int k=0;k<3;k++)if(vlSeen[s]&(1<<k)){
   int id=s*3+k+1;if(chart(id)[18]!=group)continue;
   int best=99999,second=99999;
   for(int a=0;a<3;a++){
    int v=vlDistance(x,&vlBuf.sample[k][a]);
    if(v<best){second=best;best=v;}else if(v<second)second=v;
   }
   if(best<4600&&second<5600)rankVoice(id,(best*3+second)/4);
  }
 }
 memset(&vlBuf,0,sizeof vlBuf);
}
