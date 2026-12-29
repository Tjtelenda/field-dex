#pragma once
// The stable slot, not the species or the current seat, owns its name.
enum { NICK_SLOTS=960, NICK_WIDTH=11 };
typedef struct {
 uint16_t choice,starter,reveal;
 uint8_t done,version,options[6],pad[2];
 char nick[NICK_SLOTS][NICK_WIDTH];
} TrainerProfile;
#ifdef ESP_PLATFORM
static TrainerProfile *profileRam;
static bool profileInit(void){
 if(!profileRam)profileRam=heap_caps_calloc(1,sizeof *profileRam,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 return profileRam!=NULL;
}
#define dexProfile (*profileRam)
#else
static TrainerProfile dexProfile;
static bool profileInit(void){return true;}
#endif
#define trainerChoice (dexProfile.choice)
#define starterIndex (dexProfile.starter)
#define pendingHatch (dexProfile.reveal)
#define onboardingDone (dexProfile.done)
static inline const char *nickname(int slot){
 return slot>=1&&slot<=NICK_SLOTS?dexProfile.nick[slot-1]:"";
}
static inline bool nicknameOK(const char *s){
 if(!s||*s==' ')return false;
 int i=0;
 for(;i<NICK_WIDTH&&s[i];i++)if(!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ- ",s[i]))return false;
 return i<NICK_WIDTH&&(!i||s[i-1]!=' ');
}
static inline bool setNickname(int slot,const char *name){
 if(slot<1||slot>NICK_SLOTS||!nicknameOK(name))return false;
 char value[NICK_WIDTH]={0};memcpy(value,name,strlen(name));
 memcpy(dexProfile.nick[slot-1],value,sizeof value);return true;
}

#include "trail_data.h"
// Fixed-size regions allow independent versioning without moving any previous saves.
typedef struct {
 union {TrailData trail;uint8_t trailRegion[4096];};
 _Alignas(4) uint8_t social[4096];
 #define TRADE_WALLET 1
 union {uint8_t team[4096];struct{uint8_t teamPad[4004];
 struct {uint32_t tx;uint16_t stamps;uint8_t wins[6],gift[7],tick,visitors,visitorsY,visitorsR;uint32_t txY,txR;} trade;};};
 uint8_t pins[1536];
} FieldExtras;
_Static_assert(sizeof(FieldExtras)==13824,"fixed profile extension");
#ifdef ESP_PLATFORM
static FieldExtras *extraRam;
#define extras (*extraRam)
static bool extrasInit(void){
 if(!extraRam)extraRam=heap_caps_calloc(1,sizeof *extraRam,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 return extraRam!=NULL;
}
#else
static FieldExtras extras;
static bool extrasInit(void){return true;}
#endif
static void (*pinPartner)(int slot);
static bool (*partnerPinned)(int slot);
