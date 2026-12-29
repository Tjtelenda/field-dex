#pragma once
// Keep all 48 historical net positions. One additional encounter per region.
enum {FISH_REGULAR=48,FISH_COUNT=56};
enum {REEL_STEADY,REEL_DIVE,REEL_REST,REEL_BURST};
static const uint16_t shoalDex[FISH_COUNT]={
 129,118,339,119,340,130, // river
 116,456,117,457,230,226, // offshore
 318,550,602,603,319,604, // rapids
 170,211,171,458,883,369, // ice shelf
 963,223,224,964,846,847, // harbor
 349,904,370,594,350,902, // moonlit pool
 690,692,691,693,779,976, // vents
 746,978,368,367,320,321, // distant sea
 245,490,647,484,489,788,721,382 // special encounters in region order
};
enum {SILHOUETTE,EAR_TEST,FIELD_CLUES};
static int teamScore(int raw){
 int64_t n=(int64_t)raw*(100+capi(partnerBonus(),0,10))/100;
 return n>2147483647?2147483647:(int)n;
}
static bool hasRunner(void){
 for(int i=0;i<8;i++)for(int k=0;k<3;k++)if(resident(i,k)&&!wlAwaySlot(i,k))return true;
 return false;
}
// Draw without replacement. Each block visits every region and its join
// to the previous block never repeats the same region consecutively.
static void nextRegion(void){
 int previous=tr.region;
 if(!tr.toVisit)tr.toVisit=255;
 int available=tr.toVisit&~(1<<previous);
 int n=0,bag[8];
 for(int i=0;i<8;i++)if(available&(1<<i))bag[n++]=i;
 tr.region=bag[dice(n)];
 tr.toVisit&=~(1<<tr.region);tr.regionBanner=38;
 tr.regionRemaining=500+dice(251);
}
static void runPoints(void){
 int64_t pts=tr.meters/4+(int64_t)tr.coins*8;
 tr.score=teamScore(pts>2147483647?2147483647:(int)pts);
}
static bool sameClue(int a,int b){
 // The supplied audio has a single duplicate pair. A text fallback also
 // disambiguates the two Nidoran entries when the font lacks sex symbols.
 return a==b||((a==963||a==964)&&(b==963||b==964))||
        ((a==29||a==32)&&(b==29||b==32));
}
static const char *quizName(int id){
 return id==29?"Nidoran F":id==32?"Nidoran M":species_name(id);
}
