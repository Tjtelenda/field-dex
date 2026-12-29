#pragma once
#include "lecture_frames.inc"
// Keep the supplied artwork at its original pixel scale. Only the floor
// discs and the dialogue frame are fitted to the square panel.
static void introBlit(const uint8_t *src,int x,int y,int dx,int dy){
 int w=src[0],n=w*src[1],i=0;src+=2;
 while(i<n){
  int run=*src++,col=*src++;
  if(!col){i+=run;continue;}
  for(;run;run--,i++)rect(x+dx*(i%w),y+dy*(i/w),1,1,introPalette[col]);
 }
}
static void introStamp(const uint8_t *s,int x,int y){introBlit(s,x-s[0]/2,y,1,1);}
static void introStage(void){
 rect(0,0,128,59,introSky[0]);
 for(int i=1;i<=6;i++)rect(0,56+3*i,128,3,introSky[i]);
 rect(0,77,128,51,introSky[7]);
}
static void introLine(int y,const char *s,uint16_t color){
 int len=(int)strlen(s),x=(129-len*6)/2;
 text(x,y,s,1,color);
 if(len&&s[len-1]=='!'){
  x+=6*(len-1)+1;rect(x,y,2,5,color);rect(x,y+6,2,1,color);
 }
}
static void introBox(const char *first,const char *second,const char *keys){
 rect(1,91,126,36,0xaebc);rect(4,94,120,30,0xffff);
 for(int j=0;j<2;j++)for(int i=0;i<2;i++)
  introBlit(introCorner,i?126:1,j?126:91,i?-1:1,j?-1:1);
 introLine(96,first,0x2966);introLine(106,second,0x2966);introLine(116,keys,0x124b);
}
static void introOakPage(int pos,int tick){
 introStage();introStamp(introWide,64,76);introStamp(introOak,64,1);
 if(pos)introStamp(introBall,43,38-waveTri(tick/2,3));
 if(!pos)introBox("PROF. OAK HERE!","SEARCH YOUR DEX.","R NEXT");
 else if(pos==1)introBox("HATCH EGGS AND","RAISE A TEAM!","L BACK    R NEXT");
 else if(pos==2)introBox("MEET YOUR PARTNER.","THEN I CAN HELP!","L BACK    R BEGIN");
 else if(pos==3)introBox("TAP R TWICE FOR","APP MENUS.","R NEXT");
 else introBox("TAKE MY INFO TOUR?","REPLAY FROM HOME.","L SKIP     R TOUR");
}
static void introTrainers(int pos,int tick){
 introStage();
 for(int i=0;i<2;i++){
  int x=32+64*i;
  introStamp(introDisc,x,75);
  introStamp(i?introLeaf:introRed,x,i?5:4);
  if(pos==i){
   int l=x-29+waveTri(tick/2,2);
   for(int k=-6;k<=6;k++){
    int h=k<0?-k:k;
    rect(l,34+k,7-h,1,0x2986);
    if(h<5)rect(l+1,34+k,5-h,1,0xf965);
   }
  }
 }
 introBox("PICK A TRAINER",pos?"LEAF":"RED","L NEXT   R CHOOSE");
}
static void introAdventure(int id,int tick){
 introStage();introStamp(introDisc,32,75);introStamp(introDisc,96,75);
 introStamp(trainerChoice?introLeaf:introRed,32,trainerChoice?5:4);
 if(id<1||id>1025||!frame_start[id])return;
 const uint8_t *p=frames_data+frame_start[id]-1;
 int phase=(tick/6)&1;
 int zoom=3;
 for(int i=0;i<2;i++){
  const uint8_t *a=p+38+word(p+30+2*i);
  while(zoom>1&&(a[0]*zoom>54||a[1]*zoom>58))zoom--;
 }
 residentTint(id,96,83,phase,zoom,false);
 introBox("YOUR POKEMON","ADVENTURE BEGINS!","R NEXT");
}
