#pragma once
#include "scenery.h"
static void vista(int z,int t){
 if(z==0||z==4){
  const uint16_t *map=z==0?forestMap:islandMap;
  for(int j=0;j<84*128;j++)fb[128*14+j]=__builtin_bswap16(map[j]);
  return;
 }
 // Horizon, zenith, rear ridge, near ridge, shade, ground, fleck
 static const uint16_t sky[][7]={
 {0},{0x463a,0x0273,0x034f,0x0514,0x04f3,0x45f5,0xa737},
 {0xff9b,0xf4b0,0xe4ac,0xb347,0xc3ca,0xf5ce,0xfe52},
 {0xefbf,0x6cfd,0x8e3b,0x5496,0x9e5d,0xd75f,0xffff},
 {0},{0x9ad9,0x1850,0x422e,0x192a,0x21aa,0x32cf,0x54b2},
 {0xfcc8,0x404f,0x9128,0x5046,0x48c8,0x7149,0xca69},
 {0xffba,0x655e,0x766e,0x3369,0x460f,0xafe9,0xdfee}};
 const uint16_t *p=sky[z];
 for(int y=14;y<62;y+=3)rect(0,y,128,3,blend565(p[1],p[0],(y-14)*2/3));
 if(z==5||z==2){orb(93,28,9,z==5?IVORY:0xffeb);if(z==5)orb(88,25,8,p[1]);}
 for(int x=0;x<128;x+=2){
  int h=waveTri(x+z*23,31)*3/4+waveTri(x,7)/2;
  if(z==1)h/=3;
  rect(x,53-h,2,h+10,p[2]);
  if(z==3&&h>17)rect(x,53-h,2,h-16+waveTri(x,5),IVORY);
  if(z==6&&h>19)rect(x,53-h,2,3,0xfc43);
  if(z==2)rect(x,48-waveTri(x,18)/3,2,9,0xdbea);
  rect(x,56-waveTri(x+9,19)/2,2,10,p[3]);
 }
 rect(0,56,128,42,p[5]);
 if(z==7){
  rect(0,45,128,15,0x2cb6);
  for(int i=0;i<18;i++)rect((i*47+t/5)%128,46+(i*11)%12,3+i%10,1,0x87df);
 }
 for(int x=0;x<128;x+=2){
  int y=56+waveTri(x,25)/6;
  rect(x,y,2,3,p[4]);rect(x,y+3,2,2,p[6]);
 }
 for(int i=0;i<31;i++){
  int x=(i*79)%126,y=63+(i*23)%34;
  rect(x,y,2+i%5,1,i%2?p[4]:p[6]);
 }
 for(int j=0;j<2;j++){
  int x=j?119:9;
  if(z==5||z==3||z==7){
   rect(x-2,34,5,31,0x4126);
   for(int i=0;i<4;i++){orb(x,43-i*7,14-i*2,p[3]);orb(x-2,39-i*7,10-i*2,z==3?IVORY:p[2]);}
  }else if(z==1){
   for(int k=-1;k<2;k++){int a=x+6*k;rect(a-1,66-k*6,3,21+k*6,0xe28c);orb(a,66-k*6,3,0xfbae);}
  }else{
   orb(x,85,13,p[3]);orb(x-3,80,9,p[2]);
   if(z==6)rect(x-3,85,2,10,0xfc42);
  }
 }
 if(z==7||z==5){
  for(int j=0;j<14;j++){
   int x=2+j*9,h=3+(j*7)%8;
   rect(x,97-h,2,h,0x2387);rect(x+2,96-h/2,2,h/2,0x4d08);
   if(j%3==0){orb(x,96-h,2,z==7?0xfb4b:0xc4df);rect(x,95-h,1,1,IVORY);}
  }
 }
 if(z==3||z==6)for(int j=0;j<8;j++){
  int x=6+16*j,y=91+(j*11)%6;
  rect(x-4,y,9,2,p[4]);orb(x,y-1,3,p[3]);
  rect(x-2,y-4,5,2,z==3?IVORY:0xfba0);
 }
 for(int k=0;k<10;k++){
  int x=(k*43+13)%126,y=(k*23+t/4)%65;
  if(z==1){orb(x,84-y,2,0x971f);orb(x,84-y,1,0x2514);}
  if(z==3)rect(x,18+y,2,2,IVORY);
  if(z==6)rect(x,84-y,1,2,SUN);
  if(z==5&&k%3==0)twinkle(x,20+k*5,waveTri(t/8+k,2),SUN);
 }
}
// Berry, ball, sleep, heart, alarm, music, curiosity
static void thought(int x,int y,int symbol){
 static const unsigned char masks[][7]={
 {6,8,62,127,127,62,28},{28,34,65,127,65,34,28},{126,4,8,16,32,64,126},
 {54,127,127,62,28,8,0},{28,28,28,8,0,28,28},{15,9,9,9,57,59,3},{62,65,1,14,8,0,8},{34,20,99,0,99,20,34},{42,42,42,42,10,0,0}};
 for(int k=0;k<2;k++){int c=k?IVORY:BG;rect(x-7+k,y-5+k,15-2*k,11-2*k,c);rect(x-5+k,y-7+k,11-2*k,15-2*k,c);}
 rect(x-1,y+6,3,3,IVORY);rect(x,y+9,1,1,BG);
 for(int j=0;j<7;j++)for(int i=0;i<7;i++)if(masks[symbol][j]&(64>>i))rect(x-3+i,y-3+j,1,1,(symbol==0||symbol==3||symbol==4||symbol==7)?0xd126:BG);
}
static int meadowX(int k,int count,int dx){
 return 64+(2*k-count+1)*(count==3?15:16)+dx/2;
}
static int meadowY(int k,int count){
 return count==1?76:count==2?64: k==1?74:60;
}
static void traceResident(const uint8_t *p,int phase,int x,int foot){
 const uint8_t *a=p+38+word(p+30+2*(phase&3));
 int w=a[0],h=a[1];
 for(int i=0;i<w*h;i++){
  int b=a[2+i/2];if(!((i&1)?b&15:b>>4))continue;
  rect(x-w/2+i%w-1,foot-h+i/w,3,3,SUN);
 }
}
#include "decor_view.h"
#include "habitat_air.h"
#include "habitat_views.h"
#include "safari_mood.h"
#include "habitat_scenes.h"
static void gardenActors(int z,int t){
 int n=population(z),count=n?n:1;
 int item=decorAt(z),actor=n?(t/140+z)%n:0;
 PalScene social=palScene(z,n,t);
 int pulse=t%140;
 int anchor=decorX(z,count);
 if(item&&n)for(int i=0;i<n;i++){
  int candidate=(actor+i)%n;
  if(!wlAwaySlot(z,candidate)&&palDecor(atHome(z,candidate))==item&&t/140%2){actor=candidate;break;}
 }
 bool use=item&&n&&!social.kind&&garden.depth<=VISIT&&!wlAwaySlot(z,actor)&&attention[z][actor]<5&&!garden.wait;
 for(int k=0;k<count;k++){
  if(n&&wlAwaySlot(z,k))continue;
  int id=n?resident(z,k):guestOf(z);
  bool picked=garden.depth&&garden.focus==k;
  int phase=(t+37*k)%160,dx=waveTri(phase,40)/4-5;
  int x=64+(2*k-count+1)*19+(picked?0:dx);
  int foot=76+(k==1&&n==3?-9:4);
  int motion=ways[id],mood=attention[z][k];
  bool reacting=garden.flash&&garden.focus==k&&garden.reply<=3;
  int frame=phase<80&&!picked&&!reacting?2+t/6%2:t/13%2;
  if(z==4){x=meadowX(k,count,picked?0:dx);foot=meadowY(k,count);}
  bool playing=use&&k==actor&&pulse<80&&!picked&&!reacting;
  if(playing){
   int sway=waveTri(pulse,40);
   x+=capi(anchor-x,-8,8)*sway/40;
   if(!motion&&pulse>=28&&pulse<52)foot-=waveTri(pulse-28,6);
   if(!motion)frame=2+t/4%2;
  }
  int ground=foot;
  if(motion==1)foot=48+waveTri(t/3+7*k,6);
  if(motion==2)foot=58+waveTri(t/4+7*k,9)+k*4;
  if(motion==3)foot=84-k*3;
  if(motion==4)foot=53+waveTri(t/6,2);
  int pose=n&&!picked&&!reacting&&!playing?palPose(&social,k,z,count,t,&x,&foot,&frame):-1;
  social.x[k]=x;social.foot[k]=foot;
  if(motion==0||motion==1||motion==3){
   int base=motion==1?ground:foot;
   if(motion==1){rect(x-4,base,9,1,BG);rect(x-2,base-1,5,1,DIM);}
   else rect(x-5,base,11,1,z==1?0x04d4:z==4?0x6523:0x4ae6);
  }
  if(motion==2||motion==4){
   int y=foot-5-(t/2%12);
   rect(x+10,y,2,2,0xbfff);rect(x-10,foot,20,1,0xbfff);
  }
  if(picked){
   if(motion&&wing_start[id])traceResident(wing_data+wing_start[id]-1,t/(motion==1?4:7)%4,x,foot);
   else if(frame_start[id])traceResident(frames_data+frame_start[id]-1,frame,x,foot);
  }
  bool sparkling=n&&(atHome(z,k)->flags&1);
  if(motion&&wing_start[id]){
   const uint8_t *a=wing_data+wing_start[id]-1;
   if(!sparkling)paintActor(a,x,foot,t/(motion==1?4:7)%4,1);
   else{
    const uint8_t *b=a+38+word(a+30+2*(t/(motion==1?4:7)%4));
    int w=b[0],h=b[1];
    for(int j=0;j<w*h;j++){
     int packed=b[2+j/2],ix=j%2?packed&15:packed>>4;
     if(ix)rect(x-w/2+j%w,foot+1-h+j/w,1,1,shinyColor(id,ix,word(a+2*ix-2)));
    }
   }
  }else residentTint(id,x,foot,frame,1,sparkling);
  if(sparkling)twinkle(x-11,foot-17,2+waveTri(t/5,2),SUN);
  if(n&&colony.selected==colony.home[z][k]){rect(x+8,foot+1,5,3,BG);rect(x+9,foot+2,3,1,TEAL);}
  if(motion==4)rect(x-7,foot,14,1,0xcfff);
  if(picked){rect(x-11,foot+3,22,3,BG);rect(x-9,foot+4,18,1,SUN);rect(x-2,foot+6,5,2,BG);rect(x,foot+6,1,1,SUN);}
  int sym=-1;
  if(mood>=12)sym=4;
  else if(reacting)sym=garden.reply==2?2:3;
  else if(mood>=5)sym=desire(z,k);
  else if(garden.singing&&garden.singer==k)sym=5;
  else if(playing&&pulse>=36&&pulse<79)sym=item==2?5:item==5?0:3;
  else if(pose>=0)sym=pose;
  else if((t+k*73)%235<32)sym=k%2?3:6;
  if(reacting&&garden.reply==0&&garden.flash>25){
   int bx=x+11,by=foot-9-(garden.flash-25)/2;
   orb(bx,by,3,RED);rect(bx,by-5,3,2,TEAL);
  }
  if(sym>=0){
   int bx=x,by=foot-36-waveTri(t/6,2);
   if(by<22){bx+=x<49?-14:x>79?14:0;by=22;}
   thought(bx,by,sym);
  }
 }
 palParcel(&social);
 if(item)decorPlace(z,item,count,t,use&&pulse<80);
 int sign=habitatEvent(z);if(sign)signArt(z,sign-1,t,sign-1>=SIGN_GUEST?palVisitor(z):guestOf(z));
 if(garden.wait&&n>=2){
  int u=40-garden.wait;
  int gap=z==4?16:19;int x=64+(2*garden.singer-n+1)*gap+2*gap*(garden.answer-garden.singer)*u/40;
  int y=58-u*(40-u)/14;
  orb(x,y,4,BG);orb(x,y,3,SUN);rect(x-1,y-2,2,2,IVORY);
 }
}
static void clearing(int z,int t){gardenAir(z,t);gardenActors(z,t);}
#include "pc_view.h"
#include "inspect.h"
static void showLife(int z,int k){
 if(garden.depth==SUMMARY||garden.depth==GOALS){
  inspectDraw(colony.home[z][k],garden.depth==SUMMARY?0:garden.branch?garden.branch:1);return;
 }
 Individual *p=atHome(z,k);
 bool rare=p->flags&1;
 rect(0,0,128,128,BG);header(memberName(colony.home[z][k]));
 if(garden.depth==GRADUATE){
  raisedStar(23,26);raisedStar(96,26);residentTint(p->species,64,49,0,1,rare);
  pr(58,SUN,"FULLY RAISED");pr(72,TEAL,"TRAINER CARD +1");
  pr(87,IVORY,"XP COMPLETE");pr(101,IVORY,"MOVE TO PC?");
  keysBar("Keep","Deposit");return;
 }
 int id=garden.branch<8?growTo[p->species][garden.branch]:0;
 if(!id){pr(48,TEAL,"%s",garden.branch?"RETURN":"FINAL STAGE");keysBar("Next","Back");return;}
 char why[24]={0};bool ready=canAdvance(p,id,why);
 Rule r=growthRule[id];
 residentTint(p->species,26,49,0,1,rare);residentTint(id,100,49,0,1,rare);
 text(58,32,">",2,SUN);pr(55,SUN,"%s",species_name(id));
 pr(68,TEAL,"%s",gardenName[nativeArea[id]]);
 if(stoneRule(r))stoneStatus(r,78);
 else if(r.price)pr(80,IVORY,"%.11s %d C%s",r.item,evolutionPrice(r),extras.trail.log.stones?"+ORE":"");
 else pr(80,IVORY,"%s",r.games?"PARTNER TRAINING":"NATURAL GROWTH");
 if(garden.depth==CONFIRM_GROWTH){pr(103,SUN,"EVOLVE NOW?");keysBar("Cancel","Evolve");}
 else{pr(103,ready?TEAL:SUN,"%s",why);keysBar("Next",ready?"Review":"Back");}
}
static void drawGarden(void){
 int z=garden.z;
 if(z==8){rect(0,0,128,128,BG);header("SAFARI ZONE");pr(47,TEAL,"RETURN TO CAMP");pr(70,IVORY,"L CONTINUES TOUR");keysBar("Next","Back");return;}
 int n=population(z),m=n?n:1,k=garden.focus;
 if(garden.depth==ENCOUNTER){signDraw(z,tr.tick);return;}
 if(garden.depth==PERSONALITY||garden.depth==TASTING){palDraw(z,k);return;}
 if(garden.depth>=DECOR){decorDraw(z);return;}
 if(garden.depth>=PC_HOME&&garden.depth<=PC_CONFIRM){drawPC(z);return;}
 if(garden.depth>=GROWTH){showLife(z,k);return;}
 rect(0,0,128,128,BG);vista(z,tr.tick);clearing(z,tr.tick);
 text(3,3,gardenName[z],1,IVORY);char count[18];snprintf(count,sizeof count,"%d/8",z+1);text(105,3,count,1,TEAL);
 for(int j=0;j<8;j++)rect(2+16*j,12,13,2,j==z?SUN:DIM);
 rect(0,98,128,17,BG);
 if(garden.depth==BROWSE){
  if(garden.tour)rect(0,97,128*garden.clock/300,1,SUN);
  int away=0;for(int i=0;i<n;i++)away+=wlAwaySlot(z,i);
  int sign=habitatEvent(z);
  if(sign){pr(103,SUN,"%s",signName(sign-1));keysBar("Next","Explore");return;}
  if(away)pr(103,TEAL,"%d HOME / 1 TRAINING",n-away);
  else if(n)pr(103,IVORY,"%d HOME / LV %d",n,book.garden[z]);else pr(103,IVORY,"GUEST %.13s",species_name(guestOf(z)));
  keysBar("Next","Visit");return;
 }
 const char *action[]={"Feed","Play","Rest","Deposit","Partner","Status","Evolve","Train","Candy","Likes","Back"};
 if(garden.depth==CARE){
  int a=garden.action;
  if(!n){
   rect(9,43,110,54,BG);rect(9,43,110,1,TEAL);
   const char *guestActions[]={"Invite to stay","Say hello","Back"};
   for(int i=0;i<3;i++){
    if(i==a)rect(12,48+i*16,104,13,SUN);
    text(-1,51+i*16,guestActions[i],1,i==a?BG:IVORY);
   }
   pr(103,TEAL,"%s",garden.flash?"NO ROOM":species_name(guestOf(z)));keysBar("Next","Choose");return;
  }
  rect(2,17,124,81,0x1329);rect(3,18,122,79,BG);
  pr(21,TEAL,"%.14s LV %d",memberName(colony.home[z][k]),lifeLevel(atHome(z,k)));
  const char *items[]={"Feed berry","Play together","Take a nap","Deposit in PC","Pick as partner","Status","Evolution","Train on watch","Rare Candy","Likes and pals","Back to area"};
  bool talking=a==5||(attention[z][k]>=5&&a==desire(z,k));
  for(int i=talking?-1:-2;i<=(talking?1:2);i++){
   int y=60+i*13;
   if(!i)rect(6,y-2,116,11,SUN);
   text(-1,y,items[careOrder(a,i)],1,i?IVORY:BG);
  }
  
  if(talking){
   char first[22],second[22],hint[22];int sym=moodLines(z,k,first,second);
   thought(112,36,sym);snprintf(hint,sizeof hint,"L NEXT   R %s",a==5?"STATS":action[a]);
   introBox(first,second,hint);return;
  }
  if(!a&&!book.berry)pr(103,RED,"OUT OF BERRIES");
  else if(!a)pr(103,IVORY,"BERRIES %d",book.berry);
  else if(a==4)pr(103,TEAL,"BOND %u / LV %d", (unsigned)atHome(z,k)->bond,lifeLevel(atHome(z,k)));
  else if(a==3)pr(103,IVORY,"DEPOSIT IN PC");
  else if(a==9)pr(103,TEAL,"%s",palKind(atHome(z,k)));
  else if(a==8)pr(103,TEAL,"%d CANDY",candyCount());
  else pr(103,IVORY,"%s",memberName(colony.home[z][k]));
  keysBar("Next",action[a]);return;
 }
 if(garden.depth==SEND){pr(103,IVORY,"DEPOSIT IN PC?");keysBar("Next",garden.action?"Move":"Cancel");return;}
 if(garden.depth==RECALL){
  int id=reserveId(z,garden.recall);
  pr(103,IVORY,"%s",id?species_name(id):"RETURN");
  keysBar("Next",id?"Invite":"Back");return;
 }
 if(k<m){
  int id=n?resident(z,k):guestOf(z);
  if(n&&wlAwaySlot(z,k)){pr(103,TEAL,"%.10s TRAINING",species_name(id));keysBar("Next","Sync");return;}
  editionTag(126,18,id);
  if(n&&raised(atHome(z,k)))raisedStar(3,102);
  if(n&&garden.flash&&garden.reply==6)pr(103,TEAL,"PARTNER SET");
  else if(n&&attention[z][k]>=5)pr(103,SUN,"%.12s / %s",memberName(colony.home[z][k]),action[desire(z,k)]);
  else pr(103,IVORY,"%s",n?memberName(colony.home[z][k]):species_name(id));
  keysBar("Next",n?"Care":"Meet");return;
 }
 if(k==m){
  if(book.garden[z]<5)pr(103,SUN,"%u C / COST %d", (unsigned)book.coins,10*(book.garden[z]+1));
  else pr(103,SUN,"EGG +20 / 1 BERRY");
  keysBar("Next",book.garden[z]<5?"Plant":"Warm");
 }else if(k==m+1){pr(103,TEAL,"PC / %d OF 3 HOME",n);keysBar("Next","Open");}
 else if(k==m+2){int id=decorAt(z);pr(103,SUN,"%s",id?decorName(id):"SAFARI ZONE DECOR");keysBar("Next","Decor");}
 else if(k==m+3){pr(103,TEAL,"AUTO TOUR");keysBar("Next","Start");}
 else if(k==m+4&&habitatEvent(z)){pr(103,SUN,"%s",signName(habitatEvent(z)-1));keysBar("Next","Explore");}
 else{pr(103,IVORY,"ALL AREAS");keysBar("Next","Back");}
}
