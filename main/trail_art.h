#pragma once
#include "egg_sprite.h"
#include "link_badge.h"
// Palette rows: sky, horizon, distant terrain, hill, shadow, light, soil.
static const uint16_t terrain[][7]={
 {0x1231,0x772f,0x252e,0x138d,0x09a8,0xcfe7,0x29c7},
 {0x2214,0x85ff,0x4c3b,0x2395,0x1290,0x9ffb,0x1a11},
 {0x9131,0xff68,0xea88,0xb949,0x70e9,0xff69,0x6147},
 {0x2997,0xbdff,0x749e,0x4adc,0x2a53,0xefff,0x3211},
 {0x282e,0xfc39,0x6176,0x3132,0x180a,0x4ffd,0x200d},
 {0x192d,0x968f,0x3432,0x2271,0x0929,0xa7ed,0x118b},
 {0x400b,0xfaa4,0xa888,0x5827,0x2806,0xff45,0x4005},
 {0x100b,0xb2be,0x6815,0x3911,0x18ad,0xff3b,0x190a}
};
static void pr(int y,int c,const char *fmt,...){
 char v[64];va_list ap;va_start(ap,fmt);vsnprintf(v,sizeof v,fmt,ap);va_end(ap);
 v[21]=0;text(-1,y,v,1,c);
}
static void gauge(int x,int y,int w,int amount,int max,uint16_t c){
 rect(x,y,w,5,DIM);rect(x,y,capi(amount,0,max)*w/max,5,c);
 for(int i=10;i<w;i+=10)rect(x+i,y,1,5,BG);
}
static void orb(int x,int y,int r,int c){
 for(int j=-r;j<=r;j++){int i=r;while(i*i+j*j>r*r)i--;rect(x-i,y+j,2*i+1,1,c);}
}
static void twinkle(int x,int y,int a,int color){
 rect(x-a,y,a*2+1,1,color);rect(x,y-a,1,a*2+1,color);rect(x,y,1,1,IVORY);
}
static int blend565(int a,int b,int f){
 return (((((a>>11)*(32-f)+(b>>11)*f)>>5)<<11)|
 ((((a>>5&63)*(32-f)+(b>>5&63)*f)>>5)<<5)|
 (((a&31)*(32-f)+(b&31)*f)>>5));
}
static void land(int z,int scroll,int floor,int tick){
 const uint16_t *p=terrain[z];
 uint16_t light[7];
 if(tr.mode==SAFARI&&progress.tier[SAFARI]){
  // Grade seven palette entries instead of tinting the whole frame.
  int tier=progress.tier[SAFARI];
  static const uint16_t sky[]={0,0xc8b1,0x080a,0x4124};
  for(int j=0;j<7;j++)light[j]=blend565(p[j],sky[tier],tier==2?24:16);
  light[5]=tier==2?0xcfff:tier==3?0xff4b:0xfbcf;
  p=light;
 }
 for(int y=0;y<floor;y+=3)rect(0,y,128,3,blend565(p[0],p[1],32*y/floor));
 int sx=94-(scroll/28)%52;
 orb(sx,floor-48,13,p[5]);
 for(int j=0;j<4;j++)rect(sx-13,floor-47+j*3,27,1,blend565(p[0],p[1],14));
 for(int i=0;i<11;i++)twinkle(128-((scroll/10+i*37)%132),16+i*29%28,((tick/6+i)%8==0),p[5]);
 for(int i=0;i<128;i+=2){
  int u=i+scroll/6,h=waveTri(u+47,37)*3/5+waveTri(u,11)/2+19;
  rect(i,floor-h,2,h,p[2]);
  if(z==3&&h>36)rect(i,floor-h,2,h-36,p[5]);
  h=9+waveTri(i+scroll/3,21)*2/3;
  rect(i,floor-h,2,h,p[3]);
 }
 for(int j=0;j<8;j++){
  int k=scroll/2+19*j,x=140-k%152,h=10+((k/152+j)*7)%22;
  if(z==4){
   rect(x,floor-h-8,14,h+8,p[4]);rect(x+2,floor-h-12,3,5,p[4]);
   for(int i=0;i<h;i+=6)rect(x+2+(i%4),floor-h+i,6,2,i%3?RED:p[5]);
  }else if(z==2||z==6){
   rect(x,floor-h,9,h,p[4]);rect(x+2,floor-h-3,6,3,p[4]);rect(x,floor-h,2,h,p[3]);
  }else if(z==1||z==5){
   for(int i=0;i<3;i++)rect(x+i*4,floor-15+i*5,7,1,i==1?p[5]:p[4]);
  }else{
   rect(x,floor-h,3,h,p[4]);
   for(int i=0;i<5;i++)rect(x-i*2,floor-h-4+i*4,3+i*4,5,p[4]);
   if(z==7)orb(x+1,floor-h,3,p[5]);
  }
 }
 rect(0,floor,128,128-floor,p[6]);rect(0,floor,128,3,p[5]);rect(0,floor+3,128,3,p[4]);
 for(int i=0;i<10;i++)rect(128-(scroll+17*i)%140,floor+7+(i*7)%13,4+i%5,2,p[3]);
 if(z==3||z==6||z==7)for(int j=0;j<13;j++)rect((j*37+tick/2)%128,15+(j*17+(z==6?99999-tick%99998:tick))%(floor-15),2,2,p[5]);
}
static const uint16_t coat[]={0xfe84,0x674e,0xf9ca,0x9f5f,0xba7f,0xfc65,0x37bf,0xfc9a};
#include "habitat_frames.h"
#include "sky_frames.h"
static void paintActor(const uint8_t *p,int x,int foot,int phase,int zoom){
 const uint8_t *a=p+38+word(p+30+2*(phase&3));
 int w=a[0],h=a[1];
 for(int j=0;j<w*h;j++){
  int b=a[2+j/2],ix=(j&1)?b&15:b>>4;
  if(ix)rect(x-zoom*w/2+zoom*(j%w),foot+1-zoom*h+zoom*(j/w),zoom,zoom,word(p+2*ix-2));
 }
}
static void residentDraw(int id,int x,int foot,int phase,int zoom){
 if(id<1||id>1025||!frame_start[id])return;
 paintActor(frames_data+frame_start[id]-1,x,foot,phase,zoom);
}
#include "game_art.h"
#include "runner_ui.h"
#include "garden_view.h"
static void runnerDraw(void){
 int z=tr.region;
 land(z,tr.courseOffset,95,tr.tick);
 int course=progress.tier[RUN];
 if(course==1){
  for(int i=0;i<8;i++){int x=132-(tr.courseOffset+i*31)%164,y=22+i*17%37;
   rect(x,y,14,1,IVORY);rect(x+7,y+2,10,1,terrain[z][5]);}
 }else if(course==2){
  for(int i=0;i<8;i++)orb(133-(tr.courseOffset/6+i*19)%150,20+i%3*2,10,0x294d);
  for(int i=0;i<24;i++){int x=(i*47+tr.tick)%128,y=25+(i*19+tr.tick*3)%60;
   for(int k=0;k<4;k++)rect(x-k,y+k,1,1,0x953f);}
 }else if(course==3){
  for(int i=0;i<6;i++){
   int t=(tr.tick+i*57)%65,x=129-t*2,y=12+t*3/4;
   for(int j=0;j<6;j++)rect(x+2*j,y-j,3,2,j>2?RED:SUN);
   orb(x,y,2,IVORY);
  }
 }
 wildField(z,tr.courseOffset,tr.tick);
 for(int i=0;i<5;i++){
  int x=tr.ox[i],k=tr.shape[i],h=tr.oy[i];if(x>130||k<0)continue;
  if(tr.kindRun[i]==3)h+=waveTri(tr.tick+i*3,10);
  if(k<3){
   int cy=94-jumpScreen(tr.kindRun[i]==2?71:h+15)-6;
   berryPickup(x+5,cy,tr.bonus[i],tr.tick);
   if(tr.kindRun[i]==2)twinkle(x+14,cy,3,SUN);
  }
  bool wide=k%3==2&&tr.kindRun[i]!=1&&tr.kindRun[i]!=3;
  if(tr.kindRun[i]==4){
   rect(x,95-h,12,h,BG);
   for(int k=0;k<h;k+=5)rect(x+1,95-h+k,10,3,((k+tr.tick/3)&1)?RED:0xfd28);
   rect(x,95-h,12,2,SUN);
  }else if(tr.kindRun[i]==0&&!wide)trailBlocker(z,x,h,tr.tick);
  else wildBarrier(z,x,h,wide,tr.tick);
 }
 if(tr.burst)for(int j=0;j<5;j++)twinkle(tr.flareX+(j-2)*(10-tr.burst),88-jumpScreen(95-tr.flareY)-((j%3)+1)*(10-tr.burst),tr.burst/4,SUN);
 int lift=jumpScreen(tr.height);
 rect(20,94,15,2,BG);rect(4,94,12,1,BG);
 if(tr.shield)orb(27,83-lift,13,0x138f);
 if(!tr.inv||tr.inv%4<2){
  int f=(tr.tick/(tr.speed==2?4:3))%4;
  int bob=tr.height?capi(lift-tr.vy,0,51):0;
  trailBuddy(tr.target?tr.target:25,94-bob,(f+3)%4,partnerShiny());
  runTrainer(28,94-lift,f,tr.height>0);
  if(partnerShiny())twinkle(9,73-bob,waveTri(tr.tick/2,3),SUN);
  if(!tr.height)for(int n=0;n<3;n++)rect(18-((n*5+tr.tick)%15),96+n,2,1,IVORY);
 }
 rect(0,0,128,13,BG);
 int need=outdoorTimeGoal(course);
 if(tr.runTicks<need*25)pr(3,IVORY,"%dM %d/%dS +%d",tr.meters,tr.runTicks/25,need,tr.coins);
 else if(tr.meters<1000000&&tr.coins<100000)pr(3,SUN,"%d M   +%d",tr.meters,tr.coins);
 else pr(3,SUN,"%d KM",tr.meters/1000);
 rect(0,13,128,2,DIM);rect(0,13,128*capi(tr.runTicks,0,need*25)/(need*25),2,tr.runTicks>=need*25?SUN:TEAL);
 rect(0,102,128,13,BG);
 if(tr.visitBanner)pr(105,SUN,"%s %.13s",tr.reserve?"TO PC":"CAUGHT",quizName(tr.guest));
 else if(tr.runTicks>=need*25&&tr.runTicks<need*25+50)pr(105,SUN,"TIME GOAL MET");
 else if(tr.regionBanner)pr(105,SUN,"%s",zone[z]);
 else if(tr.bonusTime)pr(105,SUN,"BONUS / %d",tr.coins);
 else if(tr.buff)pr(105,SUN,"DOUBLE LOOT %d",tr.chain);
 else pr(105,TEAL,"%d S / CHAIN %d",tr.runTicks/25,tr.chain);
 keysBar("Pause",tr.jumps==2?"-":tr.jumps?"Double":"Jump");
}
#include "school_view.h"
#include "pier.h"
#include "catch_view.h"
static void tideDraw(void){pierDraw();}
static void trailDraw(void){
 if(tr.stage){
  land(book.biome,0,93,tr.tick);
  int tier=progress.tier[SAFARI];
  if(tier==2){
   for(int i=0;i<19;i++)twinkle((i*47+3)%128,20+(i*13)%52,waveTri(tr.tick/5+i*3,2),0xcfff);
  }else if(tier==3){
   for(int i=0;i<12;i++)rect(133-(tr.tick*3+i*17)%155,23+i*19%61,8+i%10,1,0xfdaa);
  }else for(int s=0;s<3;s++){
   int x=28+32*s;rect(x,62-s*3,3,31+s*3,TEAL);orb(x,60-s*3,6,tier?0xfba6:SUN);
  }
  fieldFront(tr.target,tier==3?52+waveTri(tr.tick,24):64,86-waveTri(tr.tick/4,3),57,52,false);
  for(int j=0;j<4;j++){
   int u=j%2?94:33,v=j/2?89:30;
   rect(u-(j%2?7:0),v,8,2,IVORY);rect(u,v-(j/2?7:0),2,8,IVORY);
  }
  int a=safariWindow();
  rect(16,98,96,9,BG);rect(64-a,99,2*a,7,TEAL);rect(15+safariSweep(),96,3,13,IVORY);
  rect(0,0,128,15,BG);pr(4,SUN,"%s / %d SHOT%s",tr.rarely?"RARE":"FOCUS",tr.lives,tr.lives==1?"":"S");
  keysBar("Shoot","Shoot");return;
 }
 header(outdoorLabel(SAFARI,progress.tier[SAFARI]));
 for(int i=0;i<49;i++){
  int x=i%7,y=i/7,u=6+12*x,v=23+12*y;
  rect(u,v,11,11,terrain[book.biome][2+(i*7+i/7+progress.tier[SAFARI])%3]);
  if((i+book.biome)%4==0)rect(u+4,v+2,2,5,terrain[book.biome][5]);
  if(i==tr.cursor)twinkle(u+5,v+5,4,SUN);
  if(tr.x==x&&tr.y==y){rect(u,v,11,11,SUN);rect(u+3,v+3,5,5,BG);}
 }
 text(94,24,"DIST",1,TEAL);
 char b[12];snprintf(b,sizeof b,"%d",distanceToTrail());text(95,32,b,2,SUN);
 const char *dirs[]={"N","E","S","W"};text(94,59,dirs[tr.dir],2,IVORY);trailTrainer(tr.dir);
 snprintf(b,sizeof b,"%d",tr.steps);text(95,89,b,1,TEAL);text(94,79,"STEPS",1,IVORY);
 keysBar("Turn","Step");
}
#include "game_headers.h"
#include "prize_art.h"
static void reportDraw(void){
 if(tr.mode==PROF||tr.mode==BLITZ||tr.mode==DETECT){schoolFeedback();return;}
 if(tr.mode==FISH&&tr.good){catchReport();return;}
 int m=tr.mode;
 if(m==EGG){
  header(tr.newFind?"NEW DISCOVERY":"HATCH LAB");
  int id=tr.catchId;
  if(tr.age<12)eggPoseDraw(64,72,2,15+tr.age%2,tr.age);
  else {residentTint(id,64,76,(tr.tick/9)%2,2,hatchedShiny());if(hatchedShiny())twinkle(25,49,5,SUN);for(int i=0;i<7;i++)twinkle(16+(i*37)%96,29+(i*11)%40,waveTri(tr.age+i,3),SUN);}
  pr(80,hatchedShiny()?SUN:TEAL,"%s%s",hatchedShiny()?"SHINY ":"",quizName(id));
  pr(100,SUN,"RANK %d",rankNo());keysBar("Camp","Lab");return;
 }
 const char *title=tr.prize?"TOUR COMPLETE":tr.stamp?"LEG COMPLETE":tr.contract?"CONTRACT CLEAR":tr.newFind?"NEW DISCOVERY":tr.record?"PERSONAL BEST":tr.good?"NICE WORK":"FIELD NOTES";
 prizeSky(title,m);
 if(m==RUN){
  runTrainer(73,44,tr.age/4,false);
  int id=tr.recruits?tr.guest:partnerSpecies();
  if(id)fieldFront(id,46,44-waveTri(tr.age/4,2),34,25,false);
  prizePaper(48,0x97f3);
  pr(52,PAPER_INK,"%d METERS",tr.meters);
  pr(66,PAPER_INK,"%d OBSTACLES",tr.progress);
  pr(77,PAPER_SEA,"+%d COINS",tr.coins);
  if(tr.recruits)pr(88,PAPER_RED,"+%d %.13s",tr.recruits,quizName(tr.guest));
  else if(tr.coins>=5)pr(88,PAPER_RED,"+%d SAFARI FRUIT",capi(tr.coins/5,0,6));
  else pr(88,PAPER_RED,"BEST SCORE %u",(unsigned)book.score[m]);
 }else if(m==SAFARI&&tr.good){
  fieldFront(tr.target,64,45,50,30,false);prizePaper(48,SUN);
  pr(52,PAPER_INK,"%s",species_name(tr.target));
  pr(66,PAPER_SEA,"%s",zone[book.biome]);
  pr(77,PAPER_RED,"%s",tr.rarely?"RARE / +15 COINS":tr.bonusTime?"PERFECT / +5 COINS":"TRAIL IDENTIFIED");
  pr(88,PAPER_INK,"SCORE %d",tr.score);
 }else{
  redSprite(m==FISH?redFish0:redWalk2,56,12);
  prizePaper(48,0xfe73);
  pr(52,PAPER_INK,"%s",tr.title);pr(67,PAPER_RED,"%s",tr.detail);pr(82,PAPER_INK,"%s",tr.hint);
 }
 const char *note=tr.labPrize?(tr.labPrize==2?"+3 INCUBATOR USES":"NEW EGG / HATCH LAB"):tr.prize?"CAMP COLOR EARNED":tr.stamp?"+15 COINS / +20 XP":tr.medal?"MEDAL +10 COINS":tr.note==1?"NEW AREA OPEN":tr.contract?"SEE RESULTS":book.heat>=eggNeed()?"EGG READY":"";
 if(*note)pr(101,PAPER_SEA,"%s",note);else pr(101,PAPER_SEA,"TRAINER RANK %d",rankNo());
 keysBar("Camp","Results");
}
static void journalDraw(void){
 if(tr.sel==2){catchJournal(tr.stage);return;}
 header("FIELD JOURNAL");
 int i=tr.stage;
 if(!tr.sel){
  pr(21,SUN,"%s %d",grade[capi((rankNo()-1)/4,0,7)],rankNo());
  gauge(9,34,110,book.xp%120,120,TEAL);
  pr(45,IVORY,"LOGGED %d/1025",indexed(1));pr(57,TEAL,"MASTERED %d",indexed(3));
  int hatched=0;for(int j=0;j<442;j++)hatched+=labDiscovered(j);
  pr(69,IVORY,"MEDALS %d/24",badgeSum());pr(81,TEAL,"HATCHED %d/442",hatched);
  pr(93,IVORY,"CONTRACTS %u",(unsigned)book.missions);
 }else if(tr.sel==1){
  bool got=book.badges[i/8]&(1<<(i%8));
  pr(23,SUN,"MEDAL %d / 24",i+1);orb(64,57,19,got?SUN:DIM);orb(64,57,14,BG);
  twinkle(64,57,got?10:2,got?SUN:DIM);
  static const char *const goals[]={"1 obstacle","1000 run score","500 obstacles","10 cases","250 cases","10 type wins","300 type wins","1 fish","48 fish types","1 photo","100 photos","10 stat wins","250 stat wins","Hatch once","All 64 egg patterns","5 plantings","Open 8 areas","50 species","500 species","1025 species","1 contract","100 contracts","10 tool levels","40 plantings"};
  pr(86,IVORY,"%s",awards[i]);pr(99,got?TEAL:RED,"%s",got?"EARNED":goals[i]);
 }else if(tr.sel==3){
  pr(24,SUN,"HATCH %d / 442",i+1);
  if(labDiscovered(i)){
   residentDraw(eggSpecies(i),64,85,(tr.tick/9)%2,2);
   pr(89,TEAL,"%s",species_name(eggSpecies(i)));
  }else{pr(54,DIM,"? ? ?");pr(87,IVORY,"HATCH MORE EGGS");}
 }else if(tr.sel==4){
  pr(25,SUN,"AREA %d / 8",i+1);pr(42,IVORY,"%s",zone[i]);pr(63,TEAL,"%d XP NEEDED",i*220>(int)book.xp?i*220-book.xp:0);
  pr(84,IVORY,"AREA LV %d",book.garden[i]);pr(97,TEAL,"RARE SHOTS %d",book.rare[i]);
 }else if(tr.sel==6){
  pr(21,TEAL,"SURVEY %d / 1025",i+1);encounter(i+1,64,60,tr.tick,1);
  pr(67,SUN,"%s",species_name(i+1));gauge(10,81,108,marks(i+1),3,TEAL);
  pr(95,IVORY,"STUDIES %d / 3",marks(i+1));
 }else{
  pr(28,SUN,"%s",sign[i]);pr(50,TEAL,"BEST %u",(unsigned)book.score[i]);
  pr(68,IVORY,"TOTAL %u",(unsigned)book.wins[i]);pr(88,TEAL,"%s",job[i]);
 }
 keysBar(tr.sel?"Item":"-","Page");
}
#include "lab_view.h"
static void nurseryDraw(void){
 if(tr.mode==EGG)labDraw();else drawGarden();
}
#include "camp_view.h"
#include "league_view.h"
static void researchDraw(void){
 int m=tr.mode;
 if(tr.scene==CAMP){campDraw();return;}
 if(tr.scene==REPORT){
  if(tr.endPage){resultDraw();return;}
  reportDraw();
  if(tr.labPrize&&(schoolGame(m)||(m==FISH&&tr.good))&&tr.age%100<56){
   rect(0,97,128,16,BG);pr(101,SUN,"%s",tr.labPrize==2?"+ INCUBATOR / 3 USES":"+ EGG / HATCH LAB");
  }
  return;
 }
 if(tr.scene==PAUSE){
  header("PAUSED");const char *a[]={"Resume","Restart","Camp"};
  for(int i=0;i<3;i++){rect(6,29+i*24,116,18,tr.pauseSel==i?TEAL:DIM);pr(34+i*24,tr.pauseSel==i?BG:IVORY,"%s",a[i]);}
  if(schoolGame(m))pr(101,TEAL,"Q %d/%d   %d RIGHT",tr.round+1,examLength(),tr.progress);
  keysBar("Next","Select");return;
 }
 if(tr.scene==LIVE){
  if(m==RUN)runnerDraw();else if(m==FISH)tideDraw();else if(m==SAFARI)trailDraw();else quizDraw();
  return;
 }
 if(tr.choosing){levelDraw();return;}
 if(tr.records){fishRecordsDraw();return;}
 if(m==EGG||m==GARDEN)nurseryDraw();
 else if(m==ATLAS)journalDraw();
 else if(m==TOUR){
  int leg=book.tourLeg%6;header("GRAND TOUR");
  pr(22,SUN,"TOUR %u / LEG %d",1+(unsigned)book.journeys,leg+1);
  for(int j=0;j<6;j++){rect(8+19*j,36,14,5,j<leg?TEAL:j==leg?SUN:DIM);}
  if(!tr.sel){
   pr(50,TEAL,"%s",sign[tourMode()]);pr(64,IVORY,"%s",job[tourMode()]);
   gauge(10,80,108,book.tourProgress,tourTarget(),TEAL);
   pr(96,SUN,"%d / %d",book.tourProgress,tourTarget());
  }else if(tr.sel==1){
   pr(49,IVORY,"EACH LEG +15 C");pr(64,TEAL,"FINISH ALL SIX");pr(78,SUN,"+70 C / +100 XP");pr(93,IVORY,"NEW CAMP COLOR");
  }else{
   pr(50,TEAL,"BEST CHAIN %u",(unsigned)book.bestChain);pr(67,SUN,"SKY PICKS %u",(unsigned)book.highFlights);
   pr(84,IVORY,"PERFECT SHOTS %u",(unsigned)book.perfectShots);
  }
  keysBar("Info","Play");
 }
 else if(m==QUEST){
  boardDraw();
 }else if(m==TOOLS){
  header("WORKSHOP");pr(22,SUN,"%u COINS",(unsigned)book.coins);
  for(int i=0;i<4;i++){rect(4,34+i*15,120,14,i==tr.sel?TEAL:DIM);pr(37+i*15,i==tr.sel?BG:IVORY,"%-14s %d",toolNames[i],book.tools[i]);}
  if(book.tools[tr.sel]==(tr.sel?3:1))pr(101,SUN,"COMPLETE");else pr(101,SUN,"COST %d",30*(1+book.tools[tr.sel]));
  keysBar("Next",book.tools[tr.sel]==(tr.sel?3:1)?"Max":"Buy");
 }else if(m<6&&tr.picking){
  teamCard();
 }else if(m==RUN){
  header(sign[m]);briefLevel(m);
  runActor(partnerSpecies()?partnerSpecies():25,45,58,tr.tick/4,partnerShiny());
  runTrainer(79,58,tr.tick/4,false);
  if(partnerShiny())twinkle(26,42,waveTri(tr.tick/2,4),SUN);
  if(partnerSpecies())pr(61,SUN,"%.13s +%d PCT",quizName(partnerSpecies()),partnerBonus());
  else pr(61,SUN,"PIKACHU / NO BONUS");
  pr(74,TEAL,"%s",tr.sel==1?"CHOOSE A PARTNER":roomForGuest()?"CATCH EVERY 1 KM":"CATCH LIMIT");
  pr(88,IVORY,"R JUMP / R AGAIN");pr(100,IVORY,"L PAUSE IN RUN");
  gameKeys();
 }else if(m<6){
  static const char *const tips[][3]={
   {"L pause / R jump","R again midair","Chain 5 for boost"},
   {"Shadow / cry / clues","L next / R guess",NULL},
   {"Read the matchup","L next / R guess",NULL},
   {"Wait for splash","L pause / R hook","R reel into gold"},
   {"L turn / R walk","Reach distance 0","Time the shot"},
   {"Dex knowledge","L next / R guess",NULL}};
  header(sign[m]);briefLevel(m);
  char threshold[28];int k=progress.tier[m];
  if(schoolGame(m)&&!examReady(m,k))snprintf(threshold,sizeof threshold,"PREP %u/%d",studiedNow(m,k),studyQuota(k));
  else if(schoolGame(m)&&tr.sel==4)strcpy(threshold,"PRACTICE 7/10");
  else snprintf(threshold,sizeof threshold,"PASS %d/%d",passScore(k),schoolSize(k));
  if(m==PROF){
   rect(2,31,33,44,0xbef9);labLecturer(18,74);
   text(39,34,"OAK ASKS",1,SUN);text(39,45,"DEX KNOWLEDGE",1,IVORY);
   text(39,56,"PICK ONE OF 3",1,IVORY);text(39,67,threshold,1,IVORY);
  }else for(int j=0;j<3;j++)pr(39+j*13,IVORY,"%s",tips[m][j]?tips[m][j]:threshold);
  if(tr.sel==1)pr(77,TEAL,"CHOOSE A PARTNER");
  else if(partnerSpecies())pr(77,TEAL,"%.13s +%d PCT",quizName(partnerSpecies()),partnerBonus());
  else pr(77,TEAL,"SOLO TRAINER");
  if(m==FISH)pr(94,SUN,"%s",tr.sel==4?"BROWSE YOUR CATCHES":outdoorHint(m,progress.tier[m]));
  else if(m==DETECT||m==PROF){if(book.filter)pr(94,SUN,"GEN %d",book.filter);else pr(94,SUN,"ALL 1025");}
  else pr(94,SUN,"%s",m==BLITZ?(book.blitzFree?"UNTIMED":"TIMED"):zone[book.biome]);
  gameKeys();
 }
 if(tr.note&&tr.age<36){
  if(m==EGG&&tr.note==7){footer("COLLECTION FULL");return;}
  static const char *const note[]={"","AREA OPEN","EGG WARMED","PLAY FOR FRUIT","UPGRADED","NEED COINS","MAX LEVEL","AREA FULL","WALK ACTIVE"};
  footer(note[tr.note]);
 }
}
