#pragma once
#include "egg_frames.inc"
// Anchor to the lowest occupied pixel. Hurt includes the original split
// and impact marks. Offset its two halves along a zigzag below those marks.
static void eggPoseDraw(int cx,int foot,int zoom,int frame,int split){
 const uint8_t *f=eggFrames[frame];int w=f[0],h=f[1];
 const int seam[]={1,1,0,0,-1,0,1,1,0,-1,0,0};
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int index=f[2+j*w+i];if(!index)continue;
  int x=cx+(i-w/2)*zoom,y=foot+1+(j-h)*zoom;
  if(split){
   if(j<8)continue;
   int top=j<h-7+seam[capi(i-6,0,11)];
   int dx=split*2+split*split/10;
   x+=top?-dx:dx;
   y+=(top?-split:split/2)+split*split/12+(i-12)*split/7;
  }
  if(y>=17&&y+zoom<=92)rect(x,y,zoom,zoom,eggPalette[index]);
 }
}
static void eggSprite(int x,int foot,int zoom,int tick){
 int phase=tick/6%5;
 eggPoseDraw(x,foot-(phase==1?zoom:0),zoom,phase,0);
}
static void eggHop(int x,int foot,int zoom,int tick){
 static const int lift[]={0,4,8,11,12,12,10,8,4,0};
 int phase=tick%36;
 if(phase<10)eggPoseDraw(x,foot-lift[phase]*zoom/2,zoom,5+phase,0);
 else eggSprite(x,foot,zoom,tick);
}
static void eggIcon(int x,int y){
 const uint8_t *p=eggFrames[0]+2;
 for(int i=0;i<9;i++)for(int j=0;j<10;j++){
  int c=p[(j*13/9)*12+i*11/8];if(c)rect(x+i,y+j,1,1,eggPalette[c]);
 }
}
