#pragma once
static unsigned foilColor(int rank){
 static const uint16_t palette[]={TEAL,0xfe68,0x75ff,0xd4ff,0xfb55,0x77ef,0xff81,0xffbc};
 return palette[rank%8];
}
static void foilFrame(int x,int y,int w,int h,int rank){
 int c=foilColor(rank);
 rect(x,y,w,2,c);rect(x,y+h-2,w,2,c);rect(x,y,2,h,c);rect(x+w-2,y,2,h,c);
 for(int j=0;j<4;j++){
  int ox=x+(j&1?w-4:0),oy=y+(j&2?h-4:0);
  rect(ox,oy,4,4,IVORY);rect(ox+1,oy+1,2,2,c);
 }
 int i=(cardPulse*3)%w;
 rect(x+i,y,2,2,0xffff);rect(x+w-1-i,y+h-2,2,2,0xffff);
}
#include "constellation.h"
static void trainerCard(int tab){
 if(tab==19){legendBook();return;}
 if(tab==18){skyRecord();return;}
 if(tab==17){
  int p=progress.prestige;
  static const char *const titles[]={"Challenger","Champion","Veteran","Elite","Vanguard","Legend","Luminary","Paragon"};
  header("HALL OF FAME");
  trainerPortrait(8,24,0);foilFrame(5,21,50,54,p);
  text(60,23,titles[capi(p,0,7)],1,foilColor(p));
  char line[32];snprintf(line,sizeof line,"STARS %d",p);text(60,36,line,1,SUN);
  snprintf(line,sizeof line,"%u JOBS",(unsigned)book.missions);text(60,48,line,1,IVORY);
  for(int j=0;j<3;j++)leagueEmblem(60+j*20,60,(p+j)%8,p>0);
  pr(80,p?TEAL:DIM,"%s",p?"STONE CASE / OWNED":"P1 / STONE CASE");
  pr(92,p>=2?TEAL:IVORY,"%s",p>=2?"4X INCUBATOR / OWNED":"P2 / 4X INCUBATOR");
  pr(104,SUN,"+3 USES PER PRESTIGE");keysBar("Stars","Back");return;
 }
 if(tab==16){leagueCard();keysBar("Hall","Back");return;}
 if(tab>=4&&partnerSpecies()){inspectDraw(colony.selected,tab-4);return;}
 if(tab==3){
  header("FIELD PROFILE");rawTrainer(redFull,5,15);rawTrainer(leafFull,61,15);
  pr(82,SUN,"TRAINER / %s",trainerChoice?"LEAF":"RED");
  pr(99,TEAL,"%s",starterIndex?"CHANGE TRAINER":"FIND A PARTNER");
  keysBar("Next","Open");return;
 }
 header(tab==0?"TRAINER CARD":tab==1?"FIELD SKILLS":"TEAM RECORD");
 for(int i=0;i<3;i++)rect(5+40*i,17,38,1,tab==i?SUN:DIM);
 char s[32];
 if(!tab){
  int rank=rankNo();
  rect(4,20,46,50,TEAL);rect(5,21,44,48,DIM);
  trainerPortrait(5,21,0);if(progress.prestige)foilFrame(3,19,48,52,keeper()?cardPulse/2:progress.prestige);
  text(55,23,trainerName,1,IVORY);
  text(55,35,keeper()?"KEEPER":grade[capi((rank-1)/4,0,7)],1,SUN);
  snprintf(s,sizeof s,"RANK %d",rank);text(55,46,s,1,IVORY);
  snprintf(s,sizeof s,"%u XP",(unsigned)book.xp);text(55,57,s,1,TEAL);
  rect(5,70,118,3,DIM);rect(5,70,118*(book.xp%120)/120,3,SUN);
  pr(78,IVORY,"%d MEDALS  +%d XP",tally(book.badges,4),120-(int)(book.xp%120));
  pr(89,SUN,"%u COINS",(unsigned)book.coins);
  pr(103,TEAL,"STUDY %d FULL %d",indexed(1),indexed(3));
 }else if(tab==1){
  const char *names[]={"Hurdles","Cases","Type wins","Catches","Photos","Answers"};
  for(int i=0;i<6;i++){
   int y=22+i*15;
   text(5,y,names[i],1,IVORY);
   snprintf(s,sizeof s,"%u",(unsigned)book.wins[i]);text(123-6*strlen(s),y,s,1,SUN);
   rect(5,y+9,118,2,DIM);rect(5,y+9,book.wins[i]>=100?118:118*book.wins[i]/100,2,i%2?TEAL:SUN);
  }
 }else{
  int active=0;
  for(int z=0;z<8;z++)for(int k=0;k<3;k++)active+=!!colony.home[z][k];
  pr(24,TEAL,"%d/%d RESIDENTS",colony.used,MAX_PARTNERS);
  pr(37,IVORY,"%d IN PC",colony.used-active);
  pr(50,SUN,"%d RAISED",raisedCount());raisedStar(8,49);
  rect(9,62,110,1,DIM);
  pr(69,SUN,"%s",wlTraining()?"TRAINING ACTIVE":"PARTNER");
  if(partnerSpecies()){pr(83,TEAL,"%.16s",memberName(colony.selected));pr(98,IVORY,"%u GAMES / %u BOND",partner()->games,partner()->bond);}
  else pr(89,IVORY,"SOLO");
 }
 keysBar("Next",tab==1?"Badges":tab==2&&partnerSpecies()?"Inspect":"Home");
}
