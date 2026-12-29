#pragma once
#include "park_cast.inc"
#include "lecture_frames.inc"
// All six postcards are read-only. Their timebase is the normal 25 Hz camp
// clock. Never draw outside the viewport or use game RNG for a preview.
static void campFront(const uint8_t *p,int x,int foot,int reveal,bool flip){
 int w=p[0],h=p[1];
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int a=j*w+i,b=p[32+a/2],ix=a&1?b&15:b>>4;
  if(!ix)continue;
  int y=foot+1-h+j;
  if(y<14||y>61)continue;
  rect(x-w/2+(flip?w-1-i:i),y,1,1,y>reveal?0x1009:word(p+2*ix));
 }
}
static void campOak(int x,int foot){
 // Crop the upper body of Oak from the provided opening sheet at 2/3.
 int pos=0;
 for(const uint8_t *s=introOak+2;pos<55*64;s+=2){
  int end=pos+s[0];
  for(;pos<end;pos++){
   int u=pos%55,v=pos/55;
   if(v<64&&s[1]&&u%3!=1&&v%3!=1)
    rect(x-18+u*2/3,foot-42+v*2/3,1,1,introPalette[s[1]]);
  }
 }
}
static void campWash(int top,int bottom){
 for(int y=14;y<62;y+=2)rect(0,y,128,2,blend565(top,bottom,(y-14)*2/3));
}
static void campRunHeader(int t){
 campWash(0x44dc,0xffad);
 orb(99,29,12,0xffcc);
 for(int j=0;j<4;j++){
  int x=139-((j*37+t/4)%158);
  rect(x-7,20+j*3,16,2,0xffff);rect(x-2,18+j*3,7,2,0xffff);
 }
 for(int j=0;j<11;j++){
  int x=138-((j*14+t/2)%154),h=31+(j*13%16);
  rect(x,h,13,55-h,0x3b50);rect(x+2,h-2,5,3,0x3b50);
  for(int k=h+3;k<50;k+=5)rect(x+2,k,6,2,0x7697);
 }
 rect(0,49,128,6,0x1190);
 for(int j=0;j<10;j++)rect(132-(t+j*15)%150,46,2,8,IVORY);
 rect(0,46,128,1,IVORY);rect(0,54,128,8,0x7a8a);rect(0,54,128,2,0xa788);
 for(int j=0;j<8;j++)rect(134-(j*18+t*3)%144,58,9,1,0xff8d);
 int x=67+waveTri(t/3,10),id=partnerSpecies();
 int c=t%56;int rise=c<18?c*(18-c)/9:0;
 rect(x-7,56,15,1,0x4187);rect(x-35,56,17,1,0x4187);
 runTrainer(x,55-rise,t/3,rise>0);
 runActor(id?id:25,x-28,55-waveTri(t/2,2),t/3,id&&partnerShiny());
 for(int j=0;j<3;j++)rect(x-43-j*5-t%4,53-j*2,3,1,IVORY);
 if(c>13||c<8)berryPickup((c>13?x+3*(56-c):x+12),34,false,t);
 else twinkle(x+10,28,3,SUN);
}
static void campDetectHeader(int t){
 static const uint8_t *const suspects[]={pkCast94,pkCast39,pkCast133,pkCast54};
 int f=t%88;
 campWash(0x2810,0x992f);
 for(int i=0;i<7;i++){
  int x=8+19*i;rect(x,14,2,48,0x38d2);
  rect(x+5,17+waveTri(t/3+i*7,15)*2,4,2,0xcbbf);
 }
 orb(63,38,23,0x4855);orb(63,38,21,0xef3f);
 int y=capi(f-28,0,24)*2+13;
 campFront(suspects[t/88%4],63,55,y,false);
 if(y>14&&y<59){rect(34,y,60,2,0xbfff);rect(40,y+2,48,1,0x745e);}
 for(int i=0;i<2;i++){
  int x=i?103:10;int a=(t/7+i)%3;
  if(f<47)text(x,28+2*a,"?",2,0xff5e);
  else twinkle(x+4,35,a+2,0xffff);
 }
}
static void campBlitzHeader(int t){
 static const uint8_t *const cast[]={pkCast1,pkCast7,pkCast4};
 static const int ink[]={0x470a,0x351e,0xfd03};
 static const char *const names[]={"GRASS","WATER","FIRE"};
 int q=(t/54)%3,r=(q+1)%3,f=t%54;
 for(int y=14;y<=61;y++){
  int split=67-(y-14)/4+((y/8)%2)*6;
  rect(0,y,split,1,blend565(ink[q],BG,7+(y-14)/4));
  rect(split,y,128-split,1,blend565(ink[r],BG,7+(y-14)/4));
  rect(split-1,y,3,1,IVORY);
 }
 for(int j=0;j<5;j++){
  int d=(t*4+j*17)%54;
  rect(d,25+6*j,6,1,ink[q]);rect(120-d,25+6*j,6,1,ink[r]);
 }
 int lunge=f>=12&&f<28?waveTri(f-12,8)*2:0;
 campFront(cast[q],28+lunge,57-waveTri(t/4,2),61,true);
 campFront(cast[r],99+(f>18&&f<28?f%3*2:0),57,61,false);
 rect(6,15,44,10,BG);rect(78,15,44,10,BG);
 text(10,17,names[q],1,ink[q]);text(83,17,names[r],1,ink[r]);
 if(f>=16&&f<25)twinkle(68,40,5+waveTri(f,4),SUN);
 else {orb(64,39,10,BG);text(59,36,"VS",1,IVORY);}
}
static void campFishHeader(int t){
 campWash(0x126f,0x8f5e);
 orb(107,27,9,0xffef);
 for(int i=0;i<128;i+=2){
  int h=waveTri(i+4,29)/3+waveTri(i,11)/2;
  rect(i,45-h,2,h,0x2695);
 }
 rect(0,45,128,17,0x1277);
 for(int j=0;j<19;j++)rect(128-(j*31+t/(j%3+2))%141,46+j*7%16,j%5+3,1,j%3?0x66de:0xcfff);
 for(int j=0;j<6;j++){
  rect(j*8,49,8,7,0x5145);rect(j*8,49,7,4,0xe4ca);rect(j*8,49,7,1,0xff94);
  if(j==1||j==5)rect(j*8,54,5,8,0x7a48);
 }
 int f=t%72,u=capi(f-24,0,30),lift=u*(30-u)/8;
 bool bite=lift>0;
 int x=94-u/3,y=52+waveTri(t/4,3)-lift;
 redSprite(bite?redFish1:redFish0,9,17);
 pierLine(bite?36:37,bite?28:39,x,y,bite?0:6);
 if(bite){campFront(pkCast129,x,y+11,61,false);pierWake(88,54,t,lift<17?5:1);}
 else{orb(94,53,4,0xffff);rect(91,50,7,3,RED);pierWake(94,54,t,0);}
}
static void campSafariHeader(int t){
 campWash(0x136f,0xb78a);
 for(int j=0;j<11;j++){
  int x=11*j;
  rect(x,14,3,37,0x23d0);orb(x,23,9,0x0b6b);orb(x-4,20,6,0x4629);
 }
 rect(0,48,128,14,0x4504);
 int f=t%96,x=53+waveTri(t/2,21);
 const uint8_t *const targets[]={pkCast152,pkCast35,pkCast143};
 campFront(targets[t/96%3],x,54-waveTri(t/3,3),61,false);
 for(int j=0;j<34;j++){
  int y=57-(j*13%7);
  rect(j*4,y,3,62-y,j%2?0x1b88:0x4d48);
  rect(j*4+waveTri(t/7+j,2),y-2,2,3,0xc744);
 }
 int cx=f<42?22+f*(x-22)/42:x;
 for(int j=0;j<4;j++){
  int dx=(j&1)?1:-1,dy=j<2?-1:1;
  int c=f<44?IVORY:SUN;
  rect(cx+dx*18-(dx>0?6:0),38+dy*18,7,2,c);
  rect(cx+dx*18,38+dy*18-(dy>0?6:0),2,8,c);
 }
 if(f>=56&&f<60){int h=waveTri(f-56,2)*10;rect(0,14,128,h,BG);rect(0,62-h,128,h,BG);}
 else if(f>=60)twinkle(110,33,2+waveTri(t,3),SUN);
 rect(7,17,22,9,BG);orb(12,21,2,RED);text(17,18,"01",1,IVORY);
}
static void campProfessorHeader(int t){
 campWash(0xf68a,0xfffa);
 rect(45,17,79,40,0x51e5);rect(47,19,75,36,0x11eb);
 for(int j=0;j<7;j++)rect(50+10*j,22,1,30,0x126c);
 int f=t%90;
 const uint8_t *const cast[]={pkCast25,pkCast7,pkCast143};
 const char *const stat[]={"SPD","DEF","HP"};
 int p=t/90%3;
 campFront(cast[p],65,54,61,false);
 text(91,23,stat[p],1,0xfef2);
 for(int j=0;j<3;j++){
  static const uint8_t bars[3][3]={{27,10,12},{24,16,17},{28,6,11}};
  int w=bars[p][j];
  rect(90,34+j*6,capi(f-j*3,0,w),4,j?0x7d3b:SUN);
 }
 campOak(23,59);rect(0,58,128,4,0xbac7);rect(0,58,128,1,0xff53);
 if(f>45)twinkle(115,26,2+waveTri(t/3,2),IVORY);
}
static void gameHeader(int m,int t){
 if(m==RUN)campRunHeader(t);
 else if(m==DETECT)campDetectHeader(t);
 else if(m==BLITZ)campBlitzHeader(t);
 else if(m==FISH)campFishHeader(t);
 else if(m==SAFARI)campSafariHeader(t);
 else if(m==PROF)campProfessorHeader(t);
}
