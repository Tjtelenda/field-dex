#pragma once
// User-supplied score at 150 BPM. 16 samples/ms, centihertz, 50% pulse.
enum { FXS=640 };
static int framesFor(bool off){return off?16:48;}
typedef struct { int start,length,hz100; } Tone;
static const Tone launch[]={
 {0,100,29366},{115,100,29366},{230,100,29366},{345,400,39200},
 {775,130,36999},{905,130,39200},{1035,130,44000},{1165,130,49388},{1295,600,52325}};
static const Tone park[]={{0,80,52325},{80,80,44000},{160,80,36999},{240,120,29366},{410,220,14683}};
static bool audible(bool muted,bool held){return !muted&&!held;}
static void cue(bool off,int frame,int16_t *pcm){
 const Tone *a=off?park:launch;
 int count=off?sizeof park/sizeof *park:sizeof launch/sizeof *launch;
 memset(pcm,0,FXS*4);
 for(int i=0;i<count;i++){
  int base=frame*FXS-a[i].start*16,len=a[i].length*16;
  if(base>=len||base+FXS<=0)continue;
  bool drop=off&&i==4;
  int fade=drop?len:(!off&&i==8?4000:160);
  for(int j=base<0?-base:0;j<FXS&&base+j<len;j++){
   int n=base+j,r=len-1-n;
   int env=n<80?4096*n/80:4096;
   if(r<fade)env=env*r/(fade-1);
   int64_t phase=(int64_t)n*a[i].hz100;
   // Integral of a linear frequency ramp, including phase across DMA blocks.
   if(drop)phase-=(int64_t)(14683-5500)*n*n/(2*(len-1));
   int wave=phase%1600000<800000?1:-1;
   pcm[2*j]=pcm[2*j+1]=(int16_t)(wave*env*(off?3:4)/4);
  }
 }
}
static void signature(bool off,int f){
 rect(0,0,128,128,BG);
 if(off){
  if(f<10){
   badge(35);
   text(-1,92,"POWER DOWN",1,IVORY);
   for(int i=0;i<3;i++)if(f<9-3*i)rect(36+20*i,106,16,3,i==0?0xfa27:i==1?SUN:TEAL);
   if(f<5)return;
   int edge=11*(f-5);
   rect(0,0,128,edge,0);rect(0,104-edge,128,24+edge,0);
   rect(0,edge,128,1,TEAL);rect(0,103-edge,128,1,SUN);
  }else{
   rect(0,0,128,128,0);
   int w=2*(15-f)*(15-f);
   if(w)rect(64-w,51,2*w,f==10?3:1,f<13?IVORY:TEAL);
  }
  return;
 }
 int t=f*35/47;
 if(t<0){rect(0,0,128,128,0);return;}
 int radius=t<16?t*2:32;
 badge(t+5);
 rect(29,18,70,34-radius,BG);
 rect(29,52+radius,70,35-radius,BG);
 if(t<16){
  int w=4+(t<9?t:16-t)*4;
  rect(64-w,51-radius,2*w,1,0xfa27);
  rect(64-w,52+radius,2*w,1,0xffdf);
 }
 int span=t<9?t*7:58;
 for(int i=0;i<3;i++){
  int len=span-34-5*i;
  if(len<=0)continue;
  for(int side=0;side<2;side++){
   int x=side?98:30-len;
   rect(x,46-i*5,len,2,i?0xc108:0xfa27);
   rect(x,56+i*5,len,2,i?0x8cbb:0xffdf);
  }
 }
 if(t>=14){
  for(int k=0;k<3;k++){
   int x=k==0?21:k==1?106:92,y=k==0?29:k==1?76:17;
   int a=5-abs((t+3*k)%12-6);
   if(a>0){rect(x-a,y,a*2+1,1,0xffdf);rect(x,y-a,1,a*2+1,0xffdf);}
  }
 }
 if(t>=17){
  text(-1,88,"TELENDA",2,IVORY);
  text(-1,109,off?"LABS / SIGN OFF":"LABS / FIELD DEX",1,0xbbde);
  int mask=t<26?(26-t)*7:0;
  rect(0,86,mask,34,BG);rect(128-mask,86,mask,34,BG);
 }
}
