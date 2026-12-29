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
