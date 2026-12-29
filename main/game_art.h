#pragma once
// Habitat, expedition and quiz frames are from the user's SpriteCollab archive.
// The separate 96 px Dex reference art never enters these game screens.
static void residentTint(int id,int x,int foot,int phase,int zoom,bool shiny){
 if(id<1||id>1025||!frame_start[id])return;
 if(!shiny){residentDraw(id,x,foot,phase,zoom);return;}
 const uint8_t *p=frames_data+frame_start[id]-1;
 const uint8_t *a=p+38+word(p+30+2*(phase&3));
 int w=a[0],h=a[1];
 uint16_t palette[16]={0};
 for(int ix=1;ix<=15;ix++)palette[ix]=shinyColor(id,ix,word(p+2*ix-2));
 for(int j=0;j<w*h;j++){
  int b=a[2+j/2],ix=(j&1)?b&15:b>>4;
  if(ix)rect(x-zoom*w/2+zoom*(j%w),foot+1-zoom*h+zoom*(j/w),zoom,zoom,palette[ix]);
 }
}
static void fieldFront(int id,int cx,int foot,int boxW,int boxH,bool silhouette);
static void encounter(int id,int x,int foot,int t,int zoom){
 if(id<1||id>1025)return;
 if(wing_start[id])paintActor(wing_data+wing_start[id]-1,x,foot,t/5%4,zoom);
 else if(frame_start[id])residentDraw(id,x,foot,t/10%2,zoom);
 else {
  fieldFront(id,x,foot,22*zoom,22*zoom,false);
 }
}
static void runActor(int id,int x,int foot,int phase,bool shiny);
#include "runner_frames.h"
#include "activity_art.h"
static void shadowActor(int id,int x,int foot,int t){
 fieldFront(id,x,foot-waveTri(t/5,2),39,33,true);
}
static inline void fishArt(int x,int y,int slot,int t){
 int id=shoalDex[slot];
 encounter(id,x,y+10,t,1);
 for(int j=0;j<3;j++){
  int phase=(t+j*11)%31;
  if(phase<19)rect(x+11+waveTri(t/3+j*3,4),y+6-phase,2,2,TEAL);
 }
}
static void wildField(int z,int scroll,int t){
 // The background walkers are guides. All hazards are fixed to the bright trail.
 static const int guides[]={12,278,207,225,227,93,146,166};
 int id=guides[z],xx=145-(scroll/7)%185;
 if(z==1){ // Sea route is a boardwalk.
  rect(0,77,128,18,0x1413);
  for(int j=0;j<12;j++)rect(129-((scroll/2+j*21)%140),78+j*11%16,7,1,0x465a);
 }
 if(z==6){
  for(int j=0;j<8;j++){
   int x=130-(scroll/4+28*j)%160;
   rect(x,84,8,3,0xfbe1);rect(x+3,82,4,3,RED);
  }
 }
 if(z==0||z==5){
  for(int j=0;j<5;j++){
   int x=144-(scroll/2+37*j)%185,y=84-j%3*5;
   rect(x-1,y,3,95-y,0x2424);orb(x,y-1,4,0x4666);
   orb(x-3,y,2,RED);orb(x+2,y-4,2,SUN);
  }
 }
 if(xx>-15&&xx<143)encounter(id,xx,48+waveTri(t/3,7),t,1);
}
static void wildBarrier(int z,int x,int h,int wide,int t){
 // Naturally occurring obstacles share the collision rectangle, including
 // the moving geysers. Fresh berries always appear above the hazard.
 static const uint16_t face[]={0x4d65,0xf48c,0xf526,0xa77f,0x5d3f,0xca59,0xec05,0xbccf};
 int w=wide?23:12,c=face[z],y=95-h;
 rect(x,y+2,w,h-2,BG);rect(x+2,y,w-4,2,BG);
 rect(x+2,y+2,w-4,h-2,blend565(c,BG,14));
 if(z==0||z==5){
  for(int r=y+5;r<94;r+=6){
   int a=wide?6:4;orb(x+a+1,r,3,c);rect(x+3,r-2,3,1,IVORY);
   if(wide)orb(x+16,r-1,3,c);
  }
  rect(x+3,y+2,w-6,3,z==5?0xff6a:0xabe7);
  if(z==5){rect(x+4,y+4,2,2,IVORY);rect(x+w-5,y+3,2,2,IVORY);}
 }else if(z==1||z==6){
  for(int j=y+2;j<=93;j+=3){
   int u=(j+t)%3;rect(x+2+u,j,w-5-u,2,c);
  }
  rect(x+2,y+2,w-4,2,z==6?SUN:IVORY);
  rect(x+3,y+6,2,3,IVORY);
 }else{
  rect(x+2,y+2,w-5,3,c);rect(x+2,y+5,3,h-6,c);
  if(h>12)rect(x+5,y+7,3,h/3,c);
  rect(x+3,y+2,4,2,IVORY);
  if(z==4)for(int r=y+6;r<94;r+=5)rect(x+5,r,w-7,2,TEAL);
  if(z==7)twinkle(x+w/2,y+h/2,2,IVORY);
 }
}
static void berryPickup(int x,int y,bool mint,int t){
 int c=mint?TEAL:SUN;
 orb(x,y,5,BG);orb(x,y+1,4,c);rect(x-2,y-1,2,2,IVORY);
 rect(x-1,y-6,2,3,BG);rect(x+1,y-7,4,2,0x5f49);
 if(t%16<5)twinkle(x+6,y-4,1,IVORY);
}
static void quizPrompt(void){
 int id=tr.target,clock=tr.age,clueTime=70+schoolTier()*30;
 const uint8_t *r=record(id);
 if(tr.clueKind==SILHOUETTE&&frame_start[id]){
  rect(5,18,43,40,0xbfd5);shadowActor(id,26,55,clock);
  text(51,21,"WHO AM I?",1,SUN);
  char s[16];snprintf(s,sizeof s,"GEN %d",chart(id)[18]);text(51,34,s,1,TEAL);
  text(51,47,clock<clueTime?"SILHOUETTE":types[r[3]],1,IVORY);
 }else if(tr.clueKind==EAR_TEST&&!quiet&&clock<clueTime+150){
  pr(21,SUN,"WHOSE CRY?");
  for(int j=0;j<21;j++){
   int h=clock%125<16?2+waveTri(clock*3+j*11,10):1;
   rect(13+j*5,39-h,3,2*h+1,j%3?TEAL:IVORY);
  }
  if(clock>=clueTime)pr(50,IVORY,"GEN %d / %s",chart(id)[18],types[r[3]]);
 }else{
  pr(21,SUN,"GEN %d / CASE %d",chart(id)[18],tr.round+1);
  pr(33,IVORY,"%s%s%s",types[r[3]],r[4]<18?"/":"",r[4]<18?types[r[4]]:"");
  int hint=(clock/clueTime)%5;
  if(hint==1)pr(45,TEAL,"%.20s",r+50);
  else if(hint==2&&tr.snap)pr(45,TEAL,"KIN %.16s",quizName(tr.snap));
  else if(hint==3&&tr.track>=0)pr(45,TEAL,"AT %.17s",labels[tr.track]);
  else if(hint==4)pr(45,TEAL,"NO. %04d",tr.target);
  else pr(45,TEAL,"HP %d / SPEED %d",r[10],r[15]);
 }
}
static void runActor(int id,int x,int foot,int phase,bool shiny){
 if(id<1||id>1025||!runner_start[id])return;
 const uint8_t *palette=frames_data+frame_start[id]-1;
 const uint8_t *p=runner_pixels+runner_start[id]-1;
 const uint8_t *a=p+8+word(p+2*(phase&3));
 int w=a[0],h=a[1];
 uint16_t colors[16]={0};
 for(int k=1;k<=15;k++){
  uint16_t c=word(palette+2*k-2);
  colors[k]=shiny?shinyColor(id,k,c):c;
 }
 for(int j=0;j<w*h;j++){
  int b=a[2+j/2],ix=(j&1)?b&15:b>>4;
  // PMD row six faces left. Mirror only in the companion lane.
  if(ix)rect(x-w/2+(w-1-j%w),foot+1-h+j/w,1,1,colors[ix]);
 }
}
// Regional encounters share the low and tall jump envelopes. Native side
// poses face the player; the bright strip marks the entire collision width.
static void trailBlocker(int z,int x,int h,int tick){
 static const uint16_t local[8][2]={{10,143},{98,99},{50,75},{220,460},{100,82},{316,89},{218,324},{173,36}};
 static const uint16_t challengers[3][8]={
  {15,222,27,225,81,92,218,173},{127,342,232,221,125,93,324,35},{143,130,248,460,462,94,6,36}
 };
 int route=progress.tier[RUN];
 int id=route?challengers[route-1][z]:local[z][h>15];
 if(!runner_start[id]){wildBarrier(z,x,h,0,tick);return;}
 const uint8_t *p=runner_pixels+runner_start[id]-1;
 const uint8_t *a=p+8+word(p+2*(tick/7%4));
 const uint8_t *pal=frames_data+frame_start[id]-1;
 int w=a[0],rows=a[1],dw=capi((w*(h-2)+rows/2)/rows,9,21);
 rect(x-1,92,14,3,BG);rect(x,93,12,1,RED);
 for(int y=0;y<h-2;y++)for(int i=0;i<dw;i++){
  int j=(rows*y/(h-2))*w+(i*w/dw),v=a[2+j/2],ix=j%2?v&15:v>>4;
  if(ix)rect(x+6-dw/2+i,95-h+y,1,1,word(pal+ix*2-2));
 }
}
