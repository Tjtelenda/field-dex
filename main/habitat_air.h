#pragma once
// Fixed-point time, no NTP, heap or battery polling. Keep the air behind
// sprites, outlines, thought bubbles, and decorations. The sky is shared by
// the idle panorama, visits and encounter cards.
static void gardenAir(int z,int t){
 int part=dayPart(),wind=(int)(birthMix(book.seed^(book.tides/6)^z)%3);
 bool rain=wind==2&&(z==0||z==7||z==4||z==5);
 static const uint16_t hue[]={0xfc49,0x87ff,0xd92f,0x1010};
 static const int mix[]={5,0,10,15};
 int haze=rain&&part==1?5:mix[part];
 if(haze)for(int j=14;j<98;j++){
  uint16_t *px=fb+j*128;
  int f=haze-(j>=56?haze/3:0);
  for(int i=0;i<128;i++)px[i]=__builtin_bswap16(blend565(__builtin_bswap16(px[i]),rain?0x1851:hue[part],f));
 }
 if(z==1){
  // Refracted bands and air pearls, distinct from surface weather.
  for(int k=0;k<4;k++)for(int j=14;j<54;j++){
   int x=27+34*k-j/2+waveTri(t/6+k*5,10);
   for(int i=x;i<x+8-j/9;i++)if((unsigned)i<128){
    uint16_t *c=fb+j*128+i;*c=__builtin_bswap16(blend565(__builtin_bswap16(*c),0x8fff,5));
   }
  }
  for(int i=0;i<16;i++)rect((17*i+waveTri(t/8+i,5))%127,87-(11*i+t/3)%69,1,1,0xafff);
  return;
 }
 if(part==3){
  for(int i=0;i<10;i++)if((t/13+i)%4)rect((23*i+4*z)%127,17+(i*9)%17,1,1,IVORY);
  int f=(t+z*37)%(habitatEvent(z)?62:240);
  if(f<32)for(int j=0;j<7;j++)if(f>=j)rect(116-3*(f-j),17+(f-j)/2,3,1,j?0xc63f:IVORY);
  if(z==0||z==7||z==5)for(int i=0;i<8;i++){
   int r=waveTri(t/3+5*i,12);
   if(r>5){
    int x=6+15*i+waveTri(t/9+i,4),y=42+(i*7)%32+waveTri(t/6+i,4);
    if(r>9)orb(x,y,2,0x9667);
    rect(x,y,1,1,0xffed);
   }
  }
 }
 if(rain){
  for(int i=0;i<29;i++){
   int dy=(t*3+17*i)%76,x=(i*41+158-dy/3)%128,y=15+dy;
   if(dy<66){rect(x,y,1,2,0x9e1e);rect(x-1,y+2,1,2,0xbedf);}
   else if(dy<71){
    int u=(dy-66)/2;y=62+(i*19)%31;
    rect(x-u-1,y-u,1,1,IVORY);rect(x+u+1,y-u,1,1,IVORY);rect(x-u,y+1,2*u+1,1,0xbbbf);
   }
  }
 }else if(z==0||z==4||z==7){
  // A broken strip of shade crossing the path on clear days.
  int x=(t/3+z*31)%218-76;
  for(int k=0;k<3;k++)for(int j=0;j<5;j++){
   int y=67+k*5+j,start=x+6*k-2*waveTri(j,3);
   for(int i=start;i<start+34+5*k;i++)if((unsigned)i<128){
    uint16_t *c=fb+y*128+i;*c=__builtin_bswap16(blend565(__builtin_bswap16(*c),0x180c,6));
   }
  }
  if(wind)for(int i=0;i<7;i++){
   int dx=waveTri(8*i+t/2,15);
   int x=(i*17+dx+t/5)%128,y=18+(i*13+t/4)%73;
   rect(x,y,2,1,0xecc4);rect(x+1,y+(dx<8?1:-1),2,1,0x9b65);
  }
 }else if(z==3||z==2||z==6){
  for(int i=0;i<6+6*wind;i++){
   int x=(i*41+t/(z==2?1:7)+waveTri(i+t/3,9))%127;
   int h=(i*13+t/2)%68;
   if(z==3)rect(x,17+h,2,2,IVORY);
   else if(z==2)rect(x,66+h/3,3+i%5,1,0xff11);
   else rect(x,88-h,1,2,h>40?SUN:0xfa60);
  }
 }
}
static void signArt(int z,int type,int t,int id){
 int x=id?(z==4?90:15):64,y=id?77:56;
 if(type==SIGN_RUSTLE){
  int j=waveTri(t/2,4)-2;
  rect(x-9,y+3,19,3,BG);
  for(int i=-1;i<=1;i++){
   int u=x+i*6+j,v=y+(i?-1:-5);
   orb(u,v,6,0x08e4);orb(u,v-1,5,0x2b64);orb(u-1,v-2,3,0x6586);
   rect(u-3,v-4,3,1,0xe7c8);rect(u+1,v+2,3,1,0x1a64);
  }
  rect(x-7+j,y+1,2,2,RED);rect(x+4+j,y-4,2,2,RED);
  if(j!=0)for(int i=-1;i<=1;i+=2){
   rect(x+i*14,y-7,1,3,SUN);rect(x+i*15,y-8,1,2,SUN);
  }
 }else if(type==SIGN_TRACKS){
  for(int i=0;i<3;i++){
   int cx=x+i*3,cy=y-8*i;
   int ink=t/6%3==i?SUN:BG;
   orb(cx,cy,2,ink);for(int j=-1;j<=1;j++)rect(cx+j*2,cy-4+abs(j),1,1,ink);
  }
 }else if(type==SIGN_GLINT){
  twinkle(x,y,2+waveTri(t/2,4),SUN);twinkle(x+7,y-7,1+waveTri(t/3,2),IVORY);
 }else{
  int a=x+waveTri(t/4,6)-3;
  if(id)fieldFront(id,a,y,22,22,type==SIGN_SHADE);
  else{orb(a,y-6,6,BG);rect(a-5,y-12,3,4,BG);rect(a+3,y-12,3,4,BG);rect(a-3,y-7,2,1,SUN);rect(a+2,y-7,2,1,SUN);}
 }
 twinkle(x,y-29,1+waveTri(t/4,3),SUN);
}
