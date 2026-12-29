#pragma once
#include <stdint.h>
#include "bodies.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
static uint16_t *fb;
static const uint8_t *rom;
static int number=1,page=0,gen=1,place=0,choice=0,volume=32;
static int digits[4];
static bool quiet=false;
static const char *types[]={"Normal","Fire","Water","Electric","Grass","Ice","Fighting","Poison","Ground","Flying","Psychic","Bug","Rock","Ghost","Dragon","Dark","Steel","Fairy"};
static const uint8_t glyph[][5]={
{126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},{127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},{65,65,127,65,65},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},{127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},{62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},{63,64,64,64,63},{31,32,64,32,31},{63,64,56,64,63},{99,20,8,20,99},{7,8,112,8,7},{97,81,73,69,67},
{62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},{24,20,18,127,16},{39,69,69,69,57},{62,73,73,73,48},{1,113,9,5,3},{54,73,73,73,54},{6,73,73,73,62},{8,8,8,8,8},{64,32,28,2,1},{0,96,96,0,0},{0,54,54,0,0},{20,127,20,127,20},{0,0,3,0,0},{0,64,32,0,0},{0,65,34,20,8},{2,1,81,9,6},{8,8,62,8,8},{0}};
#define BG 0x0863
#define TEAL 0x4f7b
#define SUN 0xff09
#define RED 0xfb27
#define IVORY 0xffbc
#define DIM 0x21e9
static const uint8_t *record(int n){return rom+64+256*(n-1);}
static const char *species_name(int id){return id==669?"Flabebe":(const char*)record(id)+30;}
static const uint8_t *chart(int n){return rom+1312064+40*(n-1);}
static int word(const uint8_t *s){return s[0]+256*s[1];}
static void rect(int x,int y,int w,int h,uint16_t c){
 for(int j=y;j<y+h&&j<128;j++)for(int i=x;i<x+w&&i<128;i++)if(i>=0&&j>=0)fb[128*j+i]=__builtin_bswap16(c);
}
static void text(int x,int y,const char *s,int z,int col){
 const char *abc="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-/.:#',>?+ ";
 if(x<0)x=(128-(int)strlen(s)*6*z+z)/2;
 for(;*s && x<128;s++,x+=6*z){
  const char *at=strchr(abc,toupper((unsigned char)*s));if(!at)continue;
  for(int i=0;i<5;i++)for(int j=0;j<7;j++)if(glyph[at-abc][i]&(1<<j))rect(x+i*z,y+j*z,z,z,col);
 }
}
#include "battery.h"
#include "era.h"
static int game=9,playing,lastGame,lastStep,queryCursor;
static bool prefDirty;
static bool (*dexRaised)(int);
static void raisedStar(int x,int y){
 static const unsigned bits[]={16,16,56,511,254,124,108,198,130};
 for(int j=0;j<9;j++)for(int i=0;i<9;i++)if(bits[j]&(1u<<i))rect(x+i,y+j,1,1,SUN);
}
#include "link_badge.h"
static void header(const char *s){
 rect(0,0,128,128,BG);rect(0,0,128,3,0xe926);
 text(5,6,s,1,IVORY);
 int pct=batteryPercent();
 for(int j=0;j<3;j++)for(int i=0;i<7;i++)rect(104+7*j-i/2,6+i,5,1,pct<0||((j*7+6-i)*100>=pct*21)?DIM:j==0?0xf904:j==1?0xffe0:0x17c8);
 rect(4,16,120,1,DIM);rect(4,16,27,1,0xfac6);
}
static void footer(const char *s){rect(0,115,128,13,DIM);text(-1,118,s,1,IVORY);}
static void scan(int t,int amp){
 header("VOICE / LOCAL");
 for(int i=-13;i<=13;i++){
  int h=2+(amp+2)*(1+((t+i*i+100)%9))/7;
  rect(63+i*4,54-h,3,h*2,i%3?TEAL:SUN);
 }
 text(-1,87,"LISTENING",2,IVORY);footer("RELEASE TO SEARCH");
}
static void badge(int t){
 // Two-pixel grid, pearl lower shell and red enamel upper shell.
 for(int y=-15;y<=15;y++)for(int x=-15;x<=15;x++){
  int r=x*x+y*y;
  if(r>230)continue;
  int c=0x1083;
  if(r>204)c=0x74ba;
  else if(r<=175&&abs(y)>1){
   if(y<0)c=x-y/2>11||x>9?0xb88a:x>5?0xdb09:0xfa27;
   else c=x+y>12||y>10?0x7c78:x+y>8||y>8?0xb637:0xffdf;
  }
  if(y%3==0&&abs(y)>1&&r<=175)c=y<0?0xc108:0xb63b;
  if(r<=23)c=0x1083;
  if(r<=12)c=x+y>2?0x9d39:0xffff;
  if(r<=4)c=t?0x76bf:0xddff;
  if(t>1&&r<170&&abs(y)>2&&abs(x-y/2-((t%42)-21))<2)c=y<0?0xfbf0:0xffff;
  rect(63+x*2,51+y*2,2,2,c);
 }
 rect(47,35,6,4,0xffdf);rect(51,31,8,4,0xffdf);rect(45,39,4,4,0xffdf);
 for(int y=-12;y<=12;y++)for(int x=-12;x<=12;x++){
  int r=x*x+y*y;
  if(r<=144)rect(64+x,52+y,1,1,r>115?BG:r>90?0xbbde:0xffff);
 }
 rect(57,48,8,2,BG);rect(60,48,2,9,BG);rect(66,48,2,9,BG);rect(66,55,6,2,BG);
}
static void stripe(int t){
 header("TELENDA LABS");
 badge(t);
 for(int i=0;i<3;i++){
  int x=i==0?20:i==1?106:99,y=i==0?39:i==1?57:30;
  int arm=2+abs(((t+5*i)%12)-6)/2;rect(x-arm,y,2*arm+2,2,SUN);rect(x,y-arm,2,2*arm+2,SUN);rect(x,y,2,2,IVORY);
 }
 if(t>1){rect(9,15,110,2,0x7805);rect(9+abs(t%100-50)*2,15,10,2,0xffdf);}
 rect(42,86,44,2,DIM);rect(51,88,26,1,DIM);
 rect(1,93,126,18,BG);text(-1,94,"FIELD DEX",2,IVORY);footer(t?"LOADING VOICE":"OFFLINE / 1025");
}
static const char *options[]={"Entry","Next page","Play cry","Number search","Generation +","Generation -","Next entry","Previous entry","Sound","Help","Sleep","Power Down","Type mode","Settings","Where to catch","Game guide","Find by name","Home index","Trainer Park"};
static void power_screen(int pct){
 header("POWER DOWN");
 for(int y=-20;y<=20;y++)for(int x=-20;x<=20;x++){
  int r=x*x+y*y;
  if(r<=400 && r>=220 && (y>=0||abs(x)>7))rect(64+x,46+y,1,1,pct?RED:IVORY);
 }
 rect(62,23,5,26,SUN);
 text(-1,73,pct?"KEEP HOLDING":"HOLD L OR R 3 SEC",1,IVORY);
 rect(12,88,104,7,DIM);rect(14,90,pct,3,pct<80?SUN:RED);
 text(-1,102,"LEFT TO POWER ON",1,TEAL);
 footer(pct?"RELEASE TO CANCEL":"TAP TO CANCEL");
}
static int ta,tb;
static inline void matchup(int a,int b,uint8_t *out){
 const uint8_t *x=NULL,*y=NULL;
 for(int i=1;i<=1025&&(!x||!y);i++){
  const uint8_t *r=record(i);if(r[4]!=255)continue;
  if(r[3]==a)x=chart(i);
  if(r[3]==b)y=chart(i);
 }
 for(int i=0;i<18;i++)out[i]=a==b?x[i]:(!x[i]||!y[i]?0:x[i]+y[i]-3);
}
// PokeAPI pokemon_species.csv, National IDs 1..1025. Only filter suggested attackers.
static bool excludedAttacker(int id){
 static const uint8_t special[]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,199,0,0,0,0,0,0,0,0,0,0,0,56,14,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,254,7,0,0,0,0,0,0,0,0,0,0,0,255,127,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,192,255,3,0,0,0,0,0,0,0,240,3,0,0,0,0,0,48,0,254,1,135,3,0,0,0,0,0,0,0,0,0,255,7,2,0,0,0,0,0,0,0,0,0,0,0,158,193,3,3};
 return id<1||id>1025||(special[id/8]&(1u<<(id%8)));
}
static int suggest(const uint8_t *ch,int g,int *attack){
 int best=0,score=0;
 for(int i=1;i<=1025;i++){
  if(excludedAttacker(i))continue;
  const uint8_t *r=record(i);
  for(int k=3;k<=4;k++){
   int a,b;if(!eraSpecies(playing,i,&a,&b))continue;int t=k==3?a:b;if(t>=18||ch[t]<4||ch[t]>5)continue;
   int v=1000*ch[t]+(chart(i)[18]==g?300:0)+(r[11]>r[13]?r[11]:r[13]);
   if(v>score){score=v;best=i;*attack=t;}
  }
 }
 return best;
}
#include "index_ui.h"
#include "name_ui.h"
#include "trainer_store.h"
enum { STORY=21 };
static void (*storyRender)(int);
static void (*storyInput)(int);
static void (*profileOpen)(void);
static void (*storyHome)(void);
#include "guide.h"
static bool standby;
enum {VOICE_LAB=27,QUICK=28,INFO_TOUR=29,APP_MENU=31,TEAM_VIEW=34,PIN_VIEW=35};
static void (*drawTeam)(int),(*keyTeam)(int),(*openTeam)(int),(*invokeTeam)(int);
static bool (*pinCurrent)(int,bool);
static void (*openPins)(void),(*drawPins)(int),(*keyPins)(int);
static int dexShift(int choice,int delta){
 // Action IDs are stable. Keep name and pin first, then search, entry,
 // reference, navigation and device controls in one shared ordering.
 static const uint8_t ids[]={16,17,3,14,12,2,0,1,6,7,4,5,15,19,18,9,8,13,10,11};
 for(int i=0;i<20;i++)if(ids[i]==choice)return ids[(i+20+delta)%20];
 return 16;
}
static int dexOption(int i){return i==17?19:i>17?i-1:i;}
static void (*optionsDraw)(void),(*optionsPress)(int),(*optionsOpen)(void);
static bool (*optionsAllowed)(void);
static void (*infoStart)(void);
static void (*infoDraw)(int),(*infoKey)(int);
static int powerFrom,quickRow,legendFrom=18;
static bool fromLegend;
static void (*dropTakes)(void);
static bool (*labRepeats)(void);

static void (*voiceLabDraw)(int);
static void (*voiceLabKey)(int);
static void (*voiceLabOpen)(int);
static bool (*jumpHabitat)(void);
static void (*parkResume)(void);
#include "preferences_ui.h"
static void render(int t,const char *notice){
 if(page==PIN_VIEW&&drawPins){drawPins(t);if(notice)footer(notice);return;}
 if(page==TEAM_VIEW&&drawTeam){drawTeam(t);if(notice)footer(notice);return;}
 if(page==VOICE_LAB&&voiceLabDraw){voiceLabDraw(t);if(notice)footer(notice);return;}
 if(page==APP_MENU&&optionsDraw){optionsDraw();return;}
 if(page==DEX_MATCH){drawMatches();return;}
 if(page==INFO_TOUR&&infoDraw){infoDraw(t);return;}
 if(page==QUICK){drawQuick();return;}
 if(page==SETTINGS){drawSettings();return;}
 if(page==STORY&&storyRender){storyRender(t);return;}
 if(page==NAME_ENTRY){drawName();return;}
 if(page==CARD&&cardDraw){cardPulse=t;cardDraw(cardPage);return;}
 if(page==HOME){drawIndex(t,notice);return;}
 if(page>=11){guideDraw();if(notice)footer(notice);return;}
 if(page==8){power_screen(0);return;}
 const uint8_t *r=record(number),*ch=chart(number);
 char buf[64];snprintf(buf,sizeof buf,"#%04d   GEN %d",number,gen);if(!page&&gameAvailability(number))snprintf(buf,sizeof buf,"#%04d G1",number);
 header(buf);
 if(page==0){
  editionTag(101,4,number);
  const uint8_t *art=body_pixels+body_offset[number-1];
  // A single 5:6 conversion for all 96 px source canvases. Feet at y=96.
  rect(24,17,80,80,0xbef9);
  for(int k=0;k<80;k+=10){rect(24+k,17,1,80,0xa696);rect(24,96-k,80,1,0xa696);}
  int w=art[0],h=art[1],x=64-w/2,y=97-h;
  const uint8_t *run=art+32;
  for(int pos=0;pos<w*h;){
   unsigned code=*run++,idx=code&15,len=1+(code>>4);
   if(idx)for(unsigned j=0;j<len;j++){
    int u=pos+j;
    rect(x+u%w,y+u/w,1,1,word(art+2*idx));
   }
   pos+=len;
  }
  // Both gauges share a linear scale. Left is the recorded Dex dimension.
  int dm=word(r+6),span=dm>20?dm:20;
  int measure=(dm*56+span/2)/span,person=(18*56+span/2)/span;
  if(measure<1)measure=1;
  if(person<1)person=1;
  snprintf(buf,sizeof buf,"%d.%d",dm/10,dm%10);
  text((24-6*(int)strlen(buf))/2,20,buf,1,SUN);text(9,29,"M",1,SUN);
  text(107,20,"1.8",1,TEAL);text(113,29,"M",1,TEAL);
  for(int j=0;j<=56;j+=7){rect(3,96-j,3,1,DIM);rect(122,96-j,3,1,DIM);}
  rect(9,97-measure,6,measure,SUN);
  if(person>=12){
   int head=person/6,leg=person*2/5,top=97-person;
   rect(113,top,6,head,TEAL);rect(111,top+head+1,10,person-head-leg-1,TEAL);
   rect(111,97-leg,4,leg,TEAL);rect(117,97-leg,4,leg,TEAL);
  }else rect(113,97-person,6,person,TEAL);
  rect(2,97,124,1,TEAL);
  text(-1,99,species_name(number),1,IVORY);if(dexRaised&&dexRaised(number))raisedStar(5,98);
  snprintf(buf,sizeof buf,"%s%s%s",types[r[3]],r[4]<18?" / ":"",r[4]<18?types[r[4]]:"");text(-1,107,buf,1,SUN);
 }else if(page==1){
  text(-1,21,species_name(number),1,SUN);
  const char *stats[]={"HP","ATK","DEF","SPA","SPD","SPE"};
  for(int i=0;i<6;i++){int y=35+13*i;text(5,y,stats[i],1,IVORY);snprintf(buf,sizeof buf,"%3d",r[10+i]);text(102,y,buf,1,IVORY);
   rect(28,y,69,6,DIM);rect(28,y,(r[10+i]*69+254)/255,6,i<3?TEAL:SUN);}
 }else if(page==2){
  snprintf(buf,sizeof buf,"%.20s",r+50);text(-1,23,buf,1,SUN);
  int h=word(r+6),w=word(r+8);snprintf(buf,sizeof buf,"%d.%d M / %d.%d KG",h/10,h%10,w/10,w%10);text(-1,40,buf,1,IVORY);
  text(-1,58,"ABILITIES",1,TEAL);
  snprintf(buf,sizeof buf,"%.48s",r+82);
  char *at=buf;
  for(int i=0;i<4&&*at;i++){
   int n=strlen(at);
   if(n>20){n=20;while(n>0&&at[n]!=' ')n--;if(!n)n=20;}
   char saved=at[n];at[n]=0;text(-1,71+10*i,at,1,IVORY);at[n]=saved;
   at+=n;while(*at==' ')at++;
  }
 }else if(page==3){
  text(-1,22,"FAMILY / INDEX",1,SUN);
  for(int i=0;i<ch[19]&&i<10;i++){int id=word(ch+20+2*i);if(id<1||id>1025)continue;
   snprintf(buf,sizeof buf,"%04d %.13s",id,species_name(id));text(9,33+i*8,buf,1,id==number?TEAL:IVORY);}
 }else if(page==9){
  header("TYPE LAB");text(-1,27,"HOLD AND ASK",1,TEAL);
  text(-1,46,"WHAT IS GOOD",1,IVORY);text(-1,57,"AGAINST",1,IVORY);
  text(-1,71,"ROCK NORMAL",1,SUN);text(-1,89,"OR ONE TYPE",1,IVORY);
  if(notice)footer(notice);else keysBar("Exit","Hold mic");return;
 }else if(page==4||page==10){
  uint8_t m[18];
  if(page==10){
   header("TYPE LAB");
   snprintf(buf,sizeof buf,"%s%s%s",types[ta],ta==tb?"":"/",ta==tb?"":types[tb]);
  }else snprintf(buf,sizeof buf,"VS %.16s",species_name(number));
  header(playing?games[playing-1].name:"MODERN TYPES");
  text(-1,20,buf,1,SUN);int j=0;
  if(!(page==10?eraMatch(playing,ta,tb,m):eraChart(playing,number,m))){
   text(-1,53,"NOT IN THIS ERA",1,SUN);footer("CHANGE GAME IN MENU");return;
  }
  ch=m;
  for(int v=5;v>=4;v--)for(int i=0;i<18;i++)if(ch[i]==v){
   snprintf(buf,sizeof buf,"%s %s",eraWeakLabel(playing,v),types[i]);text(-1,31+8*j++,buf,1,v==5?RED:IVORY);}
  int attack=0,pick=suggest(ch,playing?eraGeneration(playing):gen,&attack);
  if(pick){
   snprintf(buf,sizeof buf,"TRY %.16s",species_name(pick));text(-1,90,buf,1,TEAL);
   snprintf(buf,sizeof buf,"%s MOVE",types[attack]);text(-1,101,buf,1,SUN);
  }else text(-1,j?90:52,j?"NO MATCH":"NONE",1,IVORY);
  if(notice)footer(notice);else if(page==10)keysBar("Exit","Hold mic");else keysBar("Next","Entry");return;
 }else if(page==5){
  text(-1,30,"NATIONAL NUMBER",1,TEAL);
  for(int i=0;i<4;i++){snprintf(buf,sizeof buf,"%d",digits[i]);text(18+25*i,53,buf,3,i==place?SUN:IVORY);}
  text(-1,87,"3X R CANCEL",1,IVORY);text(-1,100,"OR SAY ONE DIGIT",1,TEAL);
 }else if(page==6){
  const char *help[]={"L     NEXT ENTRY","R     NEXT PAGE","2X R  MENU","3X R  MENU / BACK","R HOLD  SAY NAME","L 2 SEC  POWER","SAY GENERATION TWO","SAY PLAY CRY"};
  for(int i=0;i<8;i++)text(6,23+i*11,help[i],1,i==3?SUN:IVORY);
 }else{
  for(int i=-2;i<=2;i++){int y=59+18*i;int k=dexOption(dexShift(choice,i));
   if(!i)rect(4,y-4,120,15,TEAL);
   text(-1,y,k==19?(pinCurrent&&pinCurrent(0,false)?"Unpin Pokemon":"Pin Pokemon"):k==8?soundRowLabel():options[k],1,!i?BG:IVORY);}
  text(-1,105,"2R CLOSE",1,SUN);
 }
 if(notice)footer(notice);
 else if(page==7)keysBar("Next","Select");
 else if(page==5)keysBar("Digit +","Set");
 else if(page==6)keysBar("Next","Entry");
 else keysBar("Next","Page");
}
