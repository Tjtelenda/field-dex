#pragma once
// The first pier opens immediately. Distinct catches at each new
// destination make progress possible without needing a rare encounter.
static const uint8_t pierGoal[9]={0,3,7,12,17,22,28,34,42};
static const char *const piers[9]={"Fern River","Coral Reef","Amber Rapids","Ice Shelf","Neon Harbor","Moon Pools","Ruby Vents","Star Sea","Great Lake"};
static int pierSlot(int pier,int pos){return pos==6?FISH_REGULAR+pier:pier*6+pos;}
static bool netKnown(int i){
 return i<FISH_REGULAR?(book.net[i/8]&(1u<<(i%8)))!=0:catchBest(shoalDex[i]).mm!=0;
}
static int pierCount(int pier){
 int n=0;
 if(pier==8){n=tally(book.net,6);for(int i=48;i<FISH_COUNT;i++)n+=netKnown(i);}
 else for(int i=0;i<7;i++)n+=netKnown(pierSlot(pier,i));
 return n;
}
static int outdoorTimeGoal(int tier){
 static const uint16_t seconds[]={60,120,180,300};
 return seconds[tier];
}
static int outdoorChoiceCount(int mode){return mode==FISH?9:4;}
static const char* outdoorLabel(int mode,int idx){
 static const char *const routes[]={"Meadow Path","Wind Pass","Storm Trail","Meteor Road"};
 static const char *const safari[]={"Day Walk","Twilight","Night Watch","Wild Chase"};
 if(idx<0||idx>=outdoorChoiceCount(mode))return "-";
 return mode==FISH?piers[idx]:mode==RUN?routes[idx]:safari[idx];
}
static int outdoorQuota(int mode,int tier){
 static const uint8_t run[]={3,5,8,12},photos[]={8,16,28,45},casts[]={3,6,9,12,15,18,21,24,36};
 if(tier<0||tier>=outdoorChoiceCount(mode))return 0;
 return mode==RUN?run[tier]:mode==SAFARI?photos[tier]:casts[tier];
}
// Only a completed result can count. Never skip a pier on lifetime net
// totals alone. The fishing quota is local and the species goal global.
static bool outdoorOpen(int mode,int idx){
 if(idx<0||idx>=outdoorChoiceCount(mode))return false;
 if(mode==FISH&&idx&&pierCount(8)<pierGoal[idx])return false;
 for(int k=0;k<idx;k++){
  if(progress.clears[mode][k]<outdoorQuota(mode,k))return false;
  if(mode==RUN&&progress.seconds[k]<outdoorTimeGoal(k))return false;
 }
 return true;
}
static bool outdoorMastered(int m){
 if(m!=RUN&&m!=FISH&&m!=SAFARI)return false;
 int k=outdoorChoiceCount(m)-1;
 return outdoorOpen(m,k)&&progress.clears[m][k]>=outdoorQuota(m,k)&&
        (m!=RUN||progress.seconds[k]>=outdoorTimeGoal(k));
}
static const char* outdoorHint(int mode,int idx){
 static char result[40];
 if(idx<0||idx>=outdoorChoiceCount(mode))return "-";
 int quota=outdoorQuota(mode,idx),done=capi(progress.clears[mode][idx],0,quota);
 if(mode==FISH&&idx<8)snprintf(result,sizeof result,"%d/%d FISH %d/%d SPEC",done,quota,pierCount(8),pierGoal[idx+1]);
 else snprintf(result,sizeof result,"%d/%d %s",done,quota,mode==RUN?"CLEARS":mode==FISH?"LAKE CATCHES":"PHOTOS");
 return result;
}
