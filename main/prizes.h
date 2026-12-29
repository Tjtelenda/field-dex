#pragma once
static void markSpecies(int id);
static uint8_t gameRank(int m){return m>=0&&m<6?progress.ranks[m]:0;}
static int gameRankMax(void){return 5;}
static const uint16_t guestDex[]={384,249,383,382,250,251,145,144,487,245,385,150,151,493,146,243,244,377,378,379,380,381,483,484};
_Static_assert(sizeof guestDex/sizeof *guestDex==GUEST_TOTAL,"guest table");
static int legendaryDecorSpecies(int id){return id>=7&&id<=LAST_RELIC?guestDex[id-7]:0;}
static const char *legendaryDecorName(int id){
 static const char *const names[]={"Jade Orb","Silver Wing","Red Orb","Blue Orb","Rainbow Wing","Time Flute","Thunder Crest","Ice Crest","Griseous Orb","Aurora Bell","Wish Tag","Gene Core","Old Sea Map","Azure Flute","Flame Crest","Storm Fang","Ember Fang","Stone Seal","Frost Seal","Steel Seal","Rose Wing","Cobalt Wing","Adamant Orb","Lustrous Orb"};
 return id>=7&&id<=LAST_RELIC?names[id-7]:"";
}
static bool relicSpecies(int s){
 for(int j=0;j<GUEST_TOTAL;j++)if(guestDex[j]==s)return true;
 return false;
}
// Each new encounter has one permanent, visible unlock rule.
static const uint8_t relicLane[]={SAFARI,RUN,BLITZ,PROF,DETECT,FISH,SAFARI,RUN,PROF,FISH};
static int relicRank(int d){return d<13?3:d<19?5:d<21?d-15:d<27?2:4;}
static int relicPrestige(int d){return d<19?0:d==19?3:d==20?5:d<27?0:d<29?1:2;}
static int relicGame(int d){return d<19?(d-7)%6:d<21?-1:relicLane[d-21];}
static bool legendaryDecorUnlocked(int id){
 if(id<7||id>LAST_RELIC)return false;
 if(progress.prestige<relicPrestige(id))return false;
 int m=relicGame(id);
 if(m>=0)return gameRank(m)>=relicRank(id);
 for(int i=0;i<6;i++)if(gameRank(i)<relicRank(id))return false;
 return true;
}
static bool decorBasic(int id){return id>=1&&id<=6&&(progress.prestige||progress.board[id-1]);}
static int candyCount(void){return progress.candy;}
static void addCandy(int n){int a=capi(n,0,99-progress.candy);progress.candy+=a;book.coins+=(n-a)*50;}
static void contractPrize(int m,int stage){if(!(stage%2))addCandy(1);}
static bool useRareCandy(Individual *p){
 if(!p||!p->species||!candyCount()||wlAway(p)||storedInPC(p)||!lifeNext(p)||storageFault)return false;
 awardXP(p,lifeNext(p));progress.candy--;pending=true;return true;
}
static const char *gameRewardName(int m,int rank){
 static const char *const stones[]={"Thunder / Sun","Dusk / Moon","Fire / Dawn","Water / Ice","Leaf / Oval","Shiny Stone"};
 if(m<0||m>=6||rank<1||rank>5)return "";
 if(rank==1)return stones[m];
 if(rank==2)return "+3 INCUBATOR";
 if(rank==4)return "+6 RARE CANDY";
 return legendaryDecorName((rank==3?7:13)+m);
}
static bool grantGameRank(int m,int rank){
 if(m<0||m>=6||rank>5||rank!=gameRank(m)+1||storageFault)return false;
 if(rank==2){int extra=capi(9-eggStore.uses,0,3);eggStore.uses+=extra;book.coins+=(3-extra)*50;}
 if(rank==4)addCandy(6);
 progress.ranks[m]=rank;pending=true;return true;
}
static int unclaimedGuests(void){
 unsigned mask=0;
 for(int j=1;j<=colony.used;j++)for(int k=0;k<GUEST_TOTAL;k++)if(colony.member[j].species==guestDex[k])mask|=1u<<k;
 return GUEST_TOTAL-__builtin_popcount(mask);
}
static int inviteLegend(int decor){
 if(!legendaryDecorUnlocked(decor)||storageFault)return -2;
 int s=legendaryDecorSpecies(decor),z=nativeArea[s];
 if(!residentIndex(s)||z>=8||progress.decor[z]!=decor)return -2;
 for(int j=1;j<=colony.used;j++)if(colony.member[j].species==s)return -1;
 if(colony.used>=MAX_PARTNERS)return 0;
 int i=++colony.used;colony.member[i]=makeLife(s,0x80000000u|(unsigned)i);
 bool placed=!homeIndex[z][2]&&seatMember(z,i);
 markSpecies(s);pending=true;return placed?1:2;
}
// The award can always be rebuilt from saved identities, including the PC.
static int constellation(int *first){
 unsigned mask=0;
 for(int j=1;j<=colony.used;j++){
  Individual *p=&colony.member[j];if(!raised(p))continue;
  for(int k=0;k<14;k++)if(p->species==guestDex[k])mask|=1u<<k;
 }
 if(first){
  *first=0;
  for(int k=0;k<14;k++)if(!(mask&(1u<<k))){
   if(!*first)*first=7+k;
   if(legendaryDecorUnlocked(7+k)){*first=7+k;break;}
  }
 }
 return mask;
}
static bool keeper(void){return legendaryDecorUnlocked(20)&&constellation(NULL)==16383;}
