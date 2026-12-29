#pragma once
#include "lecture.h"
// Original Safari Zone interactions. Pair biases are local story rules.
// The bond can soften rivalries. Drawing never mutates the save or game RNG.
enum {MOOD_NORMAL,MOOD_SPARK,MOOD_GRUMP,MOOD_DUET,MOOD_RACE,MOOD_SHELTER,MOOD_MIRROR};
typedef struct {int a,b,kind;const char*line;} SafariPair;
static const SafariPair pairLines[]={
 {335,336,MOOD_GRUMP,"IS STARING DOWN"},{25,52,MOOD_GRUMP,"IS SQUARING UP TO"},
 {311,312,MOOD_SPARK,"IS RECHARGING WITH"},{313,314,MOOD_DUET,"IS FLASHING WITH"},
 {39,143,MOOD_DUET,"IS HUMMING WITH"},{25,172,MOOD_SPARK,"IS SPARKING WITH"},
 {25,26,MOOD_RACE,"WANTS TO RACE"},{23,19,MOOD_GRUMP,"IS WARY AROUND"},
 {10,13,MOOD_GRUMP,"GUARDS A LEAF FROM"},{113,440,MOOD_SHELTER,"FEELS SAFE WITH"},
 {29,32,MOOD_SPARK,"IS NUZZLING"},{30,33,MOOD_SPARK,"IS SNUGGLING WITH"},
 {196,197,MOOD_DUET,"IS STARGAZING WITH"},{143,446,MOOD_SHELTER,"IS DOZING BESIDE"},
 {125,25,MOOD_SPARK,"TRADES SPARKS WITH"},{39,174,MOOD_DUET,"SINGS ALONG WITH"},
 {129,130,MOOD_RACE,"SPLASHES ALONGSIDE"},{98,99,MOOD_MIRROR,"CLICKS CLAWS WITH"},
 {116,117,MOOD_DUET,"BLOWS BUBBLES WITH"},{138,140,MOOD_GRUMP,"GUARDS A ROCK FROM"},
 {106,107,MOOD_RACE,"WANTS TO SPAR WITH"},{50,51,MOOD_MIRROR,"DIGS TUNNELS WITH"},
 {31,34,MOOD_SHELTER,"STANDS GUARD WITH"},{104,105,MOOD_SHELTER,"FEELS BRAVER WITH"},
 {215,461,MOOD_RACE,"SKATES ALONGSIDE"},{87,131,MOOD_DUET,"HUMS SOFTLY WITH"},
 {16,21,MOOD_GRUMP,"DEFENDS A PERCH FROM"},{35,36,MOOD_DUET,"DANCES BESIDE"},
 {41,42,MOOD_MIRROR,"ECHOES CALLS FROM"},{337,338,MOOD_DUET,"ORBITS AROUND"},
 {150,151,MOOD_GRUMP,"KEEPS AN EYE ON"},{92,94,MOOD_MIRROR,"MAKES FACES AT"},
 {280,282,MOOD_SHELTER,"FEELS CALMER WITH"},{63,96,MOOD_DUET,"SHARES DREAMS WITH"},
 {4,37,MOOD_SPARK,"SHARES WARMTH WITH"},{58,77,MOOD_RACE,"WANTS TO CHASE"},
 {77,78,MOOD_RACE,"GALLOPS ALONGSIDE"},{7,54,MOOD_RACE,"SPLASHES WATER AT"},
 {54,79,MOOD_MIRROR,"STARES BLANKLY AT"},{60,61,MOOD_DUET,"KEEPS TIME WITH"},
 {183,184,MOOD_SHELTER,"FLOATS BESIDE"}
};
static SafariPair safariPair(int z,int a,int b){
 int x=resident(z,a),y=resident(z,b);
 int trust=palScore(colony.home[z][a],colony.home[z][b]);
 for(unsigned i=0;i<sizeof pairLines/sizeof *pairLines;i++){
  SafariPair r=pairLines[i];
  if((x==r.a&&y==r.b)||(x==r.b&&y==r.a)){
   if(r.kind==MOOD_GRUMP&&trust>=36)return (SafariPair){x,y,MOOD_RACE,"IS NOW PALS WITH"};
   return r;
  }
 }
 int u=natureOf(atHome(z,a)),v=natureOf(atHome(z,b));
 if(x==132||y==132)return (SafariPair){x,y,MOOD_MIRROR,"IS COPYING"};
 if(trust>=36)return (SafariPair){x,y,MOOD_SPARK,"SAVES A SEAT FOR"};
 if(x==y)return (SafariPair){x,y,MOOD_MIRROR,"MATCHES STEPS WITH"};
 if(u>v){int tmp=u;u=v;v=tmp;}
 if(trust<6&&((u==PAL_LAZY&&v==PAL_PLAYFUL)||(u==PAL_PLAYFUL&&v==PAL_TIMID)))return (SafariPair){x,y,MOOD_GRUMP,"NEEDS SPACE FROM"};
 if(v==PAL_HUNGRY)return (SafariPair){x,y,MOOD_SHELTER,"SHARES A BERRY WITH"};
 if(v==PAL_ADVENTURE)return (SafariPair){x,y,MOOD_RACE,"EXPLORES WITH"};
 if(v==PAL_TIMID)return (SafariPair){x,y,MOOD_SHELTER,"SITS QUIETLY WITH"};
 if(v==PAL_PLAYFUL)return (SafariPair){x,y,MOOD_RACE,"PLAYS TAG WITH"};
 return (SafariPair){x,y,MOOD_DUET,"CHATS HAPPILY WITH"};
}
static int moodLines(int z,int k,char one[22],char two[22]){
 Individual*p=atHome(z,k);int n=natureOf(p),w=desire(z,k);
 unsigned seed=palRoll(p)+book.tides/3;
 static const char*const needs[][3]={{"TUMMY IS RUMBLING","SNIFFS FOR BERRIES","LOOKS AT YOUR BAG"},{"WANTS TO PLAY","FEELS LEFT OUT","IS GETTING BORED"},{"CAN BARELY BLINK","IS YAWNING","NEEDS A REST"}};
 static const char*const why[]={"A BERRY WOULD HELP.","TIME FOR A GAME!","FIND A QUIET SPOT."};
 if(attention[z][k]>=5||wellness(p,w)<40){
  strcpy(one,needs[w][seed%3]);strcpy(two,why[w]);return attention[z][k]>=12?4:w;
 }
 for(int i=0;i<2;i++){
  int j=(k+1+(seed+i)%2)%3;
  if(!colony.home[z][j]||wlAwaySlot(z,j))continue;
  SafariPair r=safariPair(z,k,j);

  if(seed%4==0&&r.kind!=MOOD_GRUMP&&p->bond>160)break;
  strcpy(one,r.line);snprintf(two,22,"%.12s%s",memberName(colony.home[z][j]),r.kind==MOOD_GRUMP?"...":"!");
  const int icons[]={6,3,7,5,1,3,6};return icons[r.kind];
 }
 static const char*const moods[][3]={
 {"IS CURLED UP","FOUND A SOFT SPOT","YAWNS CONTENTEDLY"},
 {"FOUND TINY TRACKS","HEARS A RUSTLE","IS STUDYING A ROCK"},
 {"WAVES AT YOU","CALLS OUT SOFTLY","WANTS COMPANY"},
 {"IS READY TO POUNCE","CHASES A SHADOW","IS HOPPING AROUND"},
 {"PEEKS OUT AT YOU","HIDES FOR A MOMENT","TAKES A SMALL STEP"},
 {"IS SCOUTING A PATH","LOOKS FAR AHEAD","WANTS AN OUTING"},
 {"IS SNIFFING THE AIR","CHECKS THE BUSHES","IS LICKING ITS LIPS"}};
 static const char*const causes[]={"IT LOVES A NAP.","WHAT LEFT THAT?","IT MISSED YOU!","READY FOR A GAME?","GO SLOWLY.","TRY A WATCH WALK!","ANY BERRIES LEFT?"};
 strcpy(one,moods[n][seed%3]);strcpy(two,causes[n]);
 if(p->flags&64)strcpy(two,"ON A TRAINING TRIP.");
 else if(decorAt(z)==palDecor(p))strcpy(two,"LOVES THE DECOR!");
 else if(dayPart()==palHour(p))strcpy(two,"ITS FAVORITE HOUR!");
 else if(p->bond>=200)strcpy(two,"IT TRUSTS YOU!");
 return (int[]){2,6,3,1,8,5,0}[n];
}
