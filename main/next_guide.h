#pragma once
// Read only the international Gen I in-game save, never CPU/VRAM state.
// The result is a suggested chapter. Skipped gyms and optional areas exist.
typedef struct {int edition,ch,badges;const char *hint;} Journey;
static Journey lastJourney;
static void (*refreshJourney)(void);
static bool journeyItem(const uint8_t*s,int id){
 for(int j=0;j<2;j++){
  const uint8_t*b=s+(j?0x27e6:0x25c9);
  if(*b>(j?50:20)||b[1+2*(*b)]!=255)continue;
  for(int i=0;i<*b;i++)if(b[1+i*2]==id&&b[2+i*2])return true;
 }
 return false;
}
static Journey journeyRead(int ed,const uint8_t*s){
 if(ed<1||ed>3||!s)return (Journey){0};
 unsigned sum=0;for(int i=0x2598;i<=0x3523;i++)sum+=s[i];
 int n=s[0x2f2c];
 if((sum&255)!=255||n>6||s[0x2f2d+n]!=255||s[0x25c9]>20||s[0x25ca+2*s[0x25c9]]!=255)return (Journey){0};
 int b=s[0x2602],map=s[0x260a],count=__builtin_popcount(b);
 #define SUGGEST(i,why) return (Journey){ed,i,count,why}
 if(b==255){
  if(s[0x284e])SUGGEST(36,"HALL OF FAME");
  if(map==9)SUGGEST(34,"INDIGO PLATEAU");
  if(map==34)SUGGEST(33,"ROUTE 23");
  SUGGEST(32,"ALL EIGHT BADGES");
 }
 if(!n)SUGGEST(0,"BEFORE STARTER");
 if(journeyItem(s,0x46))SUGGEST(1,"OAK'S PARCEL");
 if(!(b&1)){
  if(map==2)SUGGEST(3,"PEWTER CITY");
  if(map==0||map==12||map==1)SUGGEST(1,"NEAR PALLET");
  SUGGEST(2,"BEFORE BOULDER");
 }
 if(!(b&2)){
  if(map==3||journeyItem(s,0x3f))SUGGEST(6,"BEFORE CASCADE");
  if(map==15)SUGGEST(5,"ROUTE 4");
  SUGGEST(4,"BOULDER BADGE");
 }
 if(!(b&4)){
  if(journeyItem(s,0xc4))SUGGEST(10,"HM01 CUT");
  if(map==5)SUGGEST(9,"VERMILION CITY");
  if(journeyItem(s,0x3f))SUGGEST(7,"SS TICKET");
  SUGGEST(6,"CHECK BILL FIRST");
 }
 if(!(b&8)){
  if(map==6||journeyItem(s,0x49)||journeyItem(s,0x48))SUGGEST(14,"BEFORE RAINBOW");
  if(map==4)SUGGEST(13,"LAVENDER TOWN");
  if(map==0x52||map==0x51)SUGGEST(12,"ROCK TUNNEL");
  SUGGEST(11,"THUNDER BADGE");
 }
 if(!(b&16)){
  if(map==7||journeyItem(s,0xc6))SUGGEST(journeyItem(s,0xc6)?21:20,"FUCHSIA ROUTE");
  if(journeyItem(s,0x49))SUGGEST(18,"POKE FLUTE");
  if(journeyItem(s,0x48))SUGGEST(17,"SILPH SCOPE");
  if(journeyItem(s,0x4a))SUGGEST(16,"LIFT KEY");
  SUGGEST(15,"RAINBOW BADGE");
 }
 if(!(b&32)){
  if(journeyItem(s,0x30))SUGGEST(24,"CARD KEY");
  if(map==10)SUGGEST(23,"SAFFRON CITY");
  SUGGEST(22,"BEFORE MARSH");
 }
 if(!(b&64)){
  if(journeyItem(s,0x2b))SUGGEST(29,"SECRET KEY");
  if(map==8)SUGGEST(28,"CINNABAR ISLAND");
  SUGGEST(27,"BEFORE VOLCANO");
 }
 SUGGEST(31,"BEFORE EARTH");
 #undef SUGGEST
}
static int hasJourney(void){return !reader.full&&game==lastJourney.edition&&game>0;}
