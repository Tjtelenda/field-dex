#pragma once
#include "lecture_frames.inc"
// Sample from the same full-body archive as the Dex. Decode only as far as
// each requested texel, avoiding an 80x80 work buffer on the ESP stack.
static void fieldFront(int id,int cx,int foot,int boxW,int boxH,bool silhouette){
 if(id<1||id>1025)return;
 const uint8_t *p=body_pixels+body_offset[id-1],*stream=p+32;
 int w=p[0],h=p[1];if(!w||!h)return;
 int ww=boxW,hh=h*boxW/w;
 if(hh>boxH){hh=boxH;ww=w*hh/h;}
 if(ww<1)ww=1;
 if(hh<1)hh=1;
 int limit=0,ink=0,prior=-1,startLimit=0,startInk=0;const uint8_t *startStream=stream;
 for(int j=0;j<hh;j++){
  int src=(2*j+1)*h/(2*hh)*w;
  if(src==prior){limit=startLimit;ink=startInk;stream=startStream;}
  else{prior=src;startLimit=limit;startInk=ink;startStream=stream;}
  for(int k=0;k<ww;k++){
   int pos=src+(2*k+1)*w/(2*ww);
   while(limit<=pos){int code=*stream++;limit+=1+(code>>4);ink=code&15;}
   if(ink)rect(cx-ww/2+k,foot+1-hh+j,1,1,silhouette?BG:word(p+2*ink));
  }
 }
}
// Sample Oak at half scale, anchored to his feet on the briefing page.
static void labLecturer(int x,int foot){
 const uint8_t *p=introOak+2;int w=introOak[0],h=introOak[1],i=0;
 while(i<w*h){
  int n=*p++,ix=*p++;
  if(!ix){i+=n;continue;}
  for(;n;n--,i++)if(!(i%w&1)&&!(i/w&1))
   rect(x-w/4+i%w/2,foot-h/2+1+i/w/2,1,1,introPalette[ix]);
 }
}
// The trainer's feet are the only collision point. Keep the trailing
// companion inside the already-cleared left margin, even for large species.
static void trailBuddy(int id,int foot,int phase,bool shiny){
 if(id<1||id>1025||!runner_start[id]||!frame_start[id])return;
 const uint8_t *p=runner_pixels+runner_start[id]-1;
 const uint8_t *a=p+8+word(p+2*(phase&3));
 int w=a[0],h=a[1],dim=w>h?w:h;
 if(dim<=17){runActor(id,10,foot,phase,shiny);return;}
 const uint8_t *pal=frames_data+frame_start[id]-1;
 int ww=capi(w*17/dim,1,17),hh=capi(h*17/dim,1,17);
 uint16_t colors[16]={0};
 for(int k=1;k<16;k++){int c=word(pal+2*k-2);colors[k]=shiny?shinyColor(id,k,c):c;}
 for(int j=0;j<hh;j++)for(int k=0;k<ww;k++){
  int pos=(2*j+1)*h/(2*hh)*w+w-1-(2*k+1)*w/(2*ww);
  int b=a[2+pos/2],ix=pos&1?b&15:b>>4;
  if(ix)rect(10-ww/2+k,foot+1-hh+j,1,1,colors[ix]);
 }
}
// Horizontal motion and landing stay exact. Compress only the high part
// of a double jump so the trainer's head never goes behind the score HUD.
static int jumpScreen(int height){return height<=38?height:38+(height-38)*12/32;}
