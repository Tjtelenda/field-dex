#pragma once
// TelendaLabs, Artemis. RGB565 scenes shared by LVGL and the desktop proof renderer.
#include "DeckText.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cstdio>
namespace TL {
enum {Ink,Deep,Steel,Ash,Ice,Paper,Gold,Tangerine,Rust,Peach,Blue,Cyan,Jade,Mint,Bone,Lime,
      Plum,Violet,Indigo,Orchid,Rose,Berry,Smoke,Sand,Sea,Pine,Sage,Frost,Sun,Flame,Pool,Haze};
constexpr unsigned rgb[]={
 0x080e1b,0x101d31,0x223952,0x42607d,0x96baca,0xffebbf,0xffb342,0xf56631,
 0xa0362f,0xff955f,0x4078bb,0x78d6e6,0x21ae9f,0x86ffd2,0xfff6de,0xdcf56d,
 0x2c1739,0x613c85,0x282450,0xc39aff,0xf483ab,0x9b386e,0x504054,0xb19874,
 0x11526a,0x0f373e,0x468376,0xb8f3ef,0xffdc76,0xf44838,0x25c3e6,0x644052};
constexpr uint16_t to565(unsigned c){
 unsigned v=((c>>8)&0xf800)|((c>>5)&0x7e0)|((c>>3)&31);
 return uint16_t((v<<8)|(v>>8));
}
constexpr unsigned accent[]={Pool,Peach,Mint,Rose,Cyan,Sun,Gold,Orchid,Sun,Frost,Mint,Gold,Lime,Peach,Cyan,Rose,Mint,Gold,Peach};
struct Scene {
 uint16_t *buf; int w,h,t;
 uint16_t colors[32];
 Scene(void* pixels,int width,int height,int tick):buf(static_cast<uint16_t*>(pixels)),w(width),h(height),t(tick){
   for(int i=0;i<32;i++)colors[i]=to565(rgb[i]);
 }
 void px(int x,int y,int c){if(unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h))buf[w*y+x]=colors[c];}
 void box(int x,int y,int a,int b,int c){
   int l=std::max(0,x),r=std::min(x+a,w);if(r<=l)return;
   for(int j=std::max(0,y);j<std::min(y+b,h);j++)std::fill(buf+j*w+l,buf+j*w+r,colors[c]);
 }
 void clear(int c=Ink){box(0,0,w,h,c);}
 void frame(int x,int y,int a,int b,int c){
   box(x,y,a,1,c);box(x,y+b-1,a,1,c);box(x,y,1,b,c);box(x+a-1,y,1,b,c);
 }
 void disk(int x,int y,int r,int c){
   for(int dy=-r;dy<=r;dy++){int v=int(sqrtf(float(r*r-dy*dy)));box(x-v,y+dy,v*2+1,1,c);}
 }
 void stroke(int x,int y,int u,int v,int c,int thick=1){
   int n=std::max(1,std::max(abs(x-u),abs(y-v)));
   for(int i=0;i<=n;i++)box(x+i*(u-x)/n,y+i*(v-y)/n,thick,thick,c);
 }
 void type(int x,int y,const char* s,int c,int z=1){
   while(*s && x<w){
     int k=*s++;
     if(k>=32&&k<=90)for(int i=0;i<9;i++)for(int a=0;a<6;a++)
       if(DeckText::glyphs[k-32][i]&(1<<a))box(x+z*a,y+z*i,z,z,c);
     x+=6*z;
   }
 }
 void center(int y,const char* s,int c,int z=1){type((w-(int)strlen(s)*6*z)/2,y,s,c,z);}
 void star(int x,int y,int r,int c){box(x-r,y,r*2+1,1,c);box(x,y-r,1,r*2+1,c);}
 void stars(int top,int bottom,int n=40){
   unsigned seed=4607;
   for(int i=0;i<n;i++){
     seed=seed*1664525u+1013904223u;int x=(seed>>16)%w;
     seed=seed*1664525u+1013904223u;int y=top+(seed>>16)%(bottom-top);
     int v=(t/2+i*7)%42;
     star(x,y,v==1,v<4?Paper:i%3==0?Ash:Steel);
   }
 }
 void solar(int x,int y,int r,bool cool=false){
   for(int i=-r;i<=r;i++){
     int a=(i+r)*100/(2*r);
     int c=cool?(a<30?Frost:a<58?Cyan:a<74?Pool:Blue):(a<23?Sun:a<45?Gold:a<61?Peach:a<78?Tangerine:a<90?Rose:Berry);
     if(a>44 && (i+r)%5<(a>85?3:a>68?2:1))continue;
     int z=(int)sqrtf(float(r*r-i*i));box(x-z,y+i,2*z+1,1,c);
   }
 }
 void ridges(int horizon,int depth,int c,int seed,int shift=0){
   for(int x=0;x<w;x++){
     int u=(x+seed+shift)%94;
     int a=(abs(u-47)*2+abs((u+seed)%26-13)*3+abs(u%8-4)*2)*depth/136;
     box(x,horizon-a,1,h,c);
   }
 }
 void boot(){
   clear();for(int y=0;y<93;y++){
     int c=y<37?Ink:y<56?Indigo:y<67?Violet:y<73?Berry:Tangerine;
     if(y<73 && y>27 && (y%2==0))c=y<57?Deep:Plum;
     box(0,y,w,1,c);
   }
   stars(2,67,55);int z=std::min(32,6+t*2);
   solar(64,41,z);ridges(85,23,Indigo,34);ridges(91,29,Ink,78);
   for(int i=0;i<18;i++){
     int v=std::max(0,std::min(32,3*t-i*2));
     box(64-v,88+i,2*v,1,Ink);
   }
   box(0,91,128,37,Ink);
   // Interlocked, oblique TL stencil cut into the disk.
   int cut=std::min(34,std::max(0,3*t-18));
   for(int i=0;i<cut;i++){
     int x=42+(33-i)/6,y=25+i;
     box(x+6,y,8,1,Ink);box(x+24,y,8,1,Ink);
     if(i<8)box(x-4,y,27,1,Ink);
     if(i>=26)box(x+24,y,18,1,Ink);
     
   }
   if(t>11){
     int offset=std::max(0,18-t);
     center(88+offset,"TELENDALABS",Paper);
     box(21,100,86,1,Steel);
     center(104,"ARTEMIS",Cyan);
     for(int j=0;j<17;j++)box(22+5*j,118,4,2,j<(t-11)?j<6?Tangerine:j<12?Gold:Paper:Steel);
   }
   if(t>20){int q=(t-20)%13;star(84,20,q<6?3-abs(q-3):0,Bone);}
 }
 void city(bool night){
   clear(night?Indigo:Violet);
   for(int y=4;y<20;y+=2)box(0,y,w,1,night?Steel:y<10?Berry:Rust);
   stars(0,12,28);
   int cx=night?96:83;
   if(night){disk(cx,10,8,Cyan);disk(cx-3,7,7,Indigo);}else solar(cx,12,11);
   ridges(21,10,Smoke,22);ridges(25,11,Plum,48);
   for(int x=-3;x<135;x+=7){
      int k=(x+3)/7,g=3+(k*73+9)%12;
      if(k>=9&&k<=14)g=4;
      box(x,23-g,6,g,Deep);box(x,23-g,1,g,Steel);
      for(int i=1;i<g;i+=3)if((i+k+t/16)%4)box(x+2,23-g+i,2,1,(i+k)%2?Peach:Ice);
   }
   for(int i=0;i<2;i++){
     int x=16+i*20,y=6+i*3;
     stroke(x,20,x+5,y,Ink,2);stroke(x+10,20,x+5,y,Ink,2);box(x+5,y-5,1,10,Paper);
     if(((t/4+i)&1)==0)star(x+5,y-5,1,Flame);
   }
   int x=144-(t*2)%168;
   box(x,3,8,1,Frost);box(x+8,3,5,1,Ice);box(x+13,3,8,1,Ash);px(x+3,2,Paper);
   box(0,22,w,h-22,Ink);
   for(int i=0;i<45;i++){
     int y=23+(i*7)%6;box((i*31+t*(y-22)/6)%128,y,2+i%5,1,i%4==0?(night?Blue:Berry):Steel);
   }
 }
 void grid(int y,int c){
   box(0,y,w,h-y,Deep);
   for(int x=-170;x<w+170;x+=24)stroke(w/2,y-10,x,h,c);
   for(int i=0;i<6;i++){int j=(i*6+t%6);box(0,y+j*j/40,w,1,c);}
 }
 void dial(int x,int y,int r,int c){
   for(int j=0;j<48;j++){
      float a=j*.13089969f;
      int p=j%6?1:4;
      stroke(x+int(cosf(a)*r),y+int(sinf(a)*r),x+int(cosf(a)*(r-p)),y+int(sinf(a)*(r-p)),j%6?Ash:c);
   }
 }
 void beacon(int x,int y,int c){
   int r=4+t%18;
   for(int d:{-1,1})for(int i=-r/2;i<=r/2;i++)box(x+d*int(sqrtf(float(r*r-i*i))),y+i,2,1,c);
 }
 void planet(int x,int y,int r){
   disk(x,y,r,Sea);disk(x-2,y-2,r-2,Cyan);
   for(int j=-r+1;j<r;j++){
     int u=int(sqrtf(float(r*r-j*j)));
     for(int i=-u+2;i<u-2;i++)if(((i+j*2+40+t/2)%13<4 && j<0)||(j>0 && (i*3+j+60+t/2)%18<7))px(x+i,y+j,Blue);
   }
   for(int i=-r*2;i<=r*2;i++){
     int v=int(4*sqrtf(float(4*r*r-i*i))/r);
     if(abs(i)>r)px(x+i,y-v-i/3,Violet);
     box(x+i,y+v-i/3,1,2,Paper);
   }
 }
 void rover(int x,int y){
   int dy=(t/3)%2;
   box(x+3,y,48,13,Ink);box(x+4,y+1,46,7,Paper);box(x+6,y+3,35,4,Tangerine);
   box(x+43,y+3,6,4,Mint);box(x+12,y-11,4,12,Sand);box(x+9,y-14,21,7,Paper);
   for(int u:{13,24}){disk(x+u,y-11,3,Ink);px(x+u+dy,y-11,Pool);}
   stroke(x+41,y,x+46,y-15,Sand,2);disk(x+47,y-16,2,t%9<4?Rose:Flame);
   for(int u:{5,26,47}){
      disk(x+u,y+14,9,Ink);disk(x+u,y+14,7,Ash);disk(x+u,y+14,5,Steel);
      int a=int(4*cosf(t*.5f)),b=int(4*sinf(t*.5f));
      stroke(x+u-a,y+14-b,x+u+a,y+14+b,Ice,2);disk(x+u,y+14,2,Gold);
   }
 }
 void power(int p,bool failed){
   clear();center(5,"POWER OFF",Paper);box(0,16,128,1,Rust);
   for(int j=0;j<28;j++){
     float a=(j+1)*6.283185f/29.f;
     int x=64+int(30*sinf(a)),y=52-int(30*cosf(a));
     box(x-1,y-1,3,3,j*100<28*p?Gold:Steel);
   }
   disk(64,52,21,Flame);disk(64,52,16,Ink);box(56,28,17,16,Ink);box(62,27,5,24,Paper);
   for(int j=0;j<7;j++)for(int x:{10,105})box(x,32+j*6,13,3,(j+t/2)%7<2?Peach:Rust);
   center(88,"HOLD BACK TO BOOT",Gold);center(100,"BACK TO CANCEL",Ice);
   box(1,112,126,16,failed?Rust:Peach);
   center(116,failed?"WAKE KEY ERROR":"HOLD SELECT 1.6S",Ink);
 }
 void cinema(int p,bool entering){
   clear(Plum);
   int q=entering?p:100-p;
   for(int j=0;j<10;j++){
      box(0,j*14,128,10,Indigo);
      box(3,j*14+1,5,7,Sand);box(120,j*14+1,5,7,Sand);
   }
   for(int i=0;i<34;i++)star(11+(i*43)%105,16+(i*71)%83,(t+i*11)%31<3?2:0,Orchid);
   for(int y=12;y<99;y++){
      int w=4+q*59/100+(y-58)*(y-58)/350;
      for(int x=0;x<w;x++){
         int f=(x+(y-58)*(y-58)/480)%11;
         int c=x==w-1?Gold:f<2?Plum:f<6?Berry:f<8?Rust:Rose;
         px(x,y,c);px(127-x,y,c);
      }
   }
   for(int i=0;i<12;i++)disk(i*12,3,10,Berry);
   for(int i=0;i<13;i++)disk(4+i*10,8,1,(i+t/3)%4?Gold:Paper);
   box(11,31,106,48,Ink);frame(11,31,106,48,Gold);
   center(38,"THEATER",Paper,2);center(61,p<100?(entering?"HOLD TO ENTER":"HOLD TO EXIT"):(entering?"LIGHTS DOWN":"LIGHTS UP"),Peach);
   box(11,103,106,4,Steel);box(11,103,106*p/100,4,Gold);
   center(113,p<100?"KEEP HOLDING":entering?"THEATER ON":"THEATER OFF",Paper);
 }
 void menu(int k){
   int c=accent[k];clear();stars(0,55);
   switch(k){
   case 0:case 4:{
     for(int r=12;r<=30;r+=6){disk(55,31,r,k?Sea:Violet);disk(55,31,r-1,Ink);}
     dial(55,31,27,c);
     for(int j=0;j<4;j++){int z=15+(t+j*7)%28;for(int i=-10;i<11;i++)for(int u:{-1,1})px(55+u*(z-abs(i*i/35)),30+i,j?Ash:c);}
     box(43,8,25,46,Paper);box(45,12,21,35,Deep);box(52,49,7,2,Sand);
     if(k){for(int d:{-1,1}){stroke(48,29+d*8,62,29-d*6,Mint,2);stroke(62,29-d*6,55,29-d*13,Mint,2);}box(55,17,2,26,Mint);}
     else{disk(53,26,7,Pool);disk(53,26,5,Deep);stroke(57,31,62,36,Pool,2);}
     break;
   }
   case 1:{
     planet(85,18,10);ridges(64,18,Violet,53);ridges(69,23,Steel,74);
     int y=24+int(sinf(t*.2f)*4);
     for(int j=0;j<20;j++){int q=(20-j)/4;box(51-q,y+10+j,1+2*q,1,j<6?Paper:j<14?Gold:Tangerine);}
     for(int d:{-1,1}){stroke(51+d*10,y+2,51+d*19,y+17,Paper,2);box(47+d*19,y+17,10,2,Tangerine);}
     for(int j=0;j<14;j++)box(43-j/2,y-12+j,17+j,1,j<2?Paper:Sand);
     box(39,y+2,25,8,Paper);box(42,y+4,19,4,Tangerine);box(45,y-8,13,7,Ink);box(46,y-7,9,3,Pool);
     box(51,y-17,1,6,Paper);px(51,y-18,Rose);break;
   }
   case 2:{
     for(int x=0;x<112;x+=8)box(x,15,1,33,Pine);
     for(int y=15;y<49;y+=8)box(0,y,112,1,Pine);
     disk(56,30,30,Steel);disk(56,30,29,Ink);dial(56,30,27,Mint);
     disk(56,30,19,Sea);disk(56,30,18,Pine);disk(56,30,10,Jade);disk(56,30,9,Ink);
     box(21,30,70,1,Sage);box(56,8,1,44,Sage);
     int x=56+int(sinf(t*.17f)*11),y=30+int(sinf(t*.34f)*6);
     disk(x,y,7,Jade);disk(x,y,6,Lime);disk(x-2,y-2,2,Bone);break;
   }
   case 3:{
     for(int y=14;y<38;y+=6)box(14,y,82,1,Plum);
     box(14,39,81,15,Sand);box(15,40,79,12,Paper);box(17,41,39,2,Berry);
     for(int x=22;x<55;x+=12){disk(x,47,4,Ink);px(x+1,45,Paper);}
     box(61,42,27,7,Ink);
     for(int i=0;i<8;i++)box(63+3*i,44,2,3,(i+t)%9<6?Rose:Plum);
     for(int i=0;i<71;i++){int y=int((10+sinf(t*.3f)*5)*sinf(i*.22f+t*.27f));box(16+i,22+y,1,4,Violet);box(16+i,23+y,1,2,Rose);}
     box(90,8,3,32,Ice);disk(91,7,3,Gold);break;
   }
   case 5:
     solar(74,21,15);ridges(46,21,Rust,27,t/3);ridges(53,18,Smoke,17,t);
     box(0,48,112,15,Sand);for(int i=0;i<30;i++)box(125-(i*43+2*t)%132,49+(i*3)%13,3+i%8,1,Rust);
     rover(28,30+(t/2)%2);break;
   case 6:{
     clear(Indigo);stars(0,50);disk(84,16,10,Paper);disk(87,14,9,Indigo);
     ridges(57,31,Violet,23);ridges(65,30,Plum,49);
     box(28,31,55,20,Sand);box(29,32,53,18,Deep);box(37,21,7,16,Rust);
     for(int i=0;i<6;i++)box(22+i*3,32-i*3,67-i*6,3,i<1?Gold:i%2?Tangerine:Rust);
     box(50,34,10,17,Gold);box(52,36,6,15,Rust);px(57,44,Paper);
     for(int j:{33,65})for(int i=0;i<2;i++)for(int q=0;q<2;q++)box(j+i*6,35+q*5,5,4,(t/12+i+j+q)%4?Sun:Peach);
     for(int i=0;i<5;i++)box(50-i*2,51+i*2,10+i*4,1,i==t/3%5?Paper:Sand);
     for(int x:{16,91,101}){for(int i=0;i<16;i++)box(x-i/3,33+i,1+2*(i/3),1,Pine);box(x,49,1,4,Steel);}break;
   }
   case 7:{
     box(9,10,94,42,Steel);box(11,12,90,38,Plum);
     for(int i=0;i<18;i++){
        int n=1+int((sinf(t*.25f+i*.78f)+1)*3);
        for(int j=0;j<n;j++)box(15+i*5,42-j*4,4,3,j<4?Mint:j<6?Gold:Rose);
     }
     for(int i=0;i<9;i++)box(14+i*10,54,7,2,i==t/3%9?Gold:Orchid);
     break;
   }
   case 8:{
     clear(Sea);for(int i=0;i<5;i++)box(0,i*6,112,3,Blue);
     solar(49,26,22);
     for(int i=0;i<3;i++){
       int x=(t*(i+1)/2+32*i+8)%171-30,y=28+8*i;
       disk(x,y,8,Ice);disk(x+11,y-5,13,i==1?Paper:Frost);disk(x+25,y,7,Frost);box(x-5,y,34,7,i==1?Paper:Ice);
     }
     ridges(64,23,Sea,72);ridges(66,15,Deep,52);break;
   }
   case 9:{
     planet(56,30,23);
     for(int d=0;d<3;d++){float a=t*.08f+d*2.094f;int x=56+int(47*cosf(a)),y=31+int(15*sinf(a))-int(13*cosf(a));disk(x,y,3,d?Orchid:Gold);px(x-1,y-1,Bone);}break;
   }
   case 10:{
     for(int i=2;i>=0;i--){box(24+i*3,11-i*2,61,48,i?Ash:Paper);frame(24+i*3,11-i*2,61,48,Ink);}
     box(25,12,59,11,Jade);for(int x=31;x<82;x+=10)box(x,7,3,10,Ink);
     for(int i=0;i<21;i++){int x=29+i%7*8,y=27+i/7*10;box(x,y,5,5,i==t/3%21?Flame:Sage);}
     disk(86,42,17,Deep);dial(86,42,15,Mint);stroke(86,42,86+int(10*cosf(t*.13f)),42+int(10*sinf(t*.13f)),Paper,2);stroke(86,42,81,36,Paper,2);break;
   }
   case 11:{
     dial(56,30,29,Gold);
     for(int d:{-1,1})for(int i=0;i<4;i++)box(54+d*(34+i*6),25-i*4,3,10+i*8,(t/3+i)%4?Rust:Sun);
     disk(56,25,14,Sand);disk(56,25,10,Ink);box(36,25,41,25,Gold);box(36,46,41,4,Tangerine);disk(56,35,5,Ink);box(54,35,5,9,Ink);box(38,28+t%17,37,1,Paper);break;
   }
   case 13:{
     disk(56,33,24,Rust);dial(56,33,22,Peach);
     stroke(56,33,56+int(17*sinf(t*.14f)),33-int(17*cosf(t*.14f)),Paper,2);
     box(50,3,13,5,Gold);disk(56,33,3,Gold);break;
   }
   case 14:{
     for(int x=12;x<100;x++){
       int y=30+int((x-56)*.36f*sinf(t*.11f));
       box(x,y,1,60-y,Sea);px(x,y,Cyan);
     }
     dial(56,31,26,Paper);box(32,31,18,2,Gold);box(62,31,18,2,Gold);break;
   }
   case 15:{
     for(int i=0;i<12;i++)box(9+i*8,5+(i*29+t)%49,2,2,Orchid);
     int x=56+int(23*sinf(t*.14f));for(int j=0;j<14;j++)box(x-j,31+j,j*2+1,1,j<9?Paper:Rose);
     box(x-2,45,5,5+t%6,Gold);box(x,26-t%25,2,5,Mint);planet(83,18,9);break;
   }
   case 16:{
     for(int i=0;i<3;i++){int x=27+29*i;disk(x,31,13,Steel);disk(x,31,10,Deep);
       float a=t*.09f+i*2;stroke(x,31,x+int(8*cosf(a)),31+int(8*sinf(a)),Mint,2);
       box(x-9,48,18,3,i==t/6%3?Gold:Pool);}
     break;
   }
   case 18:{
     dial(56,31,27,Rust);disk(56,31,21,Flame);disk(56,31,16,Ink);
     box(48,8,17,15,Ink);box(54,6,5,23,Paper);
     for(int i=0;i<5;i++)for(int x:{12,94})box(x,16+i*7,6,4,i==(t/3)%5?Gold:Berry);
     break;
   }
   case 17:{
     box(23,7,66,42,Sand);box(27,11,58,32,Deep);box(48,49,16,4,Paper);box(36,53,40,3,Sand);
     for(int i=0;i<4;i++)box(32,16+i*6,10+i*7,2,Pool);
     int x=61+int(13*sinf(t*.18f));for(int i=0;i<11;i++)box(x,21+i,i+1,1,Gold);break;
   }
   default:
     box(17,10,79,45,Sand);box(18,11,77,42,Paper);box(20,13,72,6,Pine);
     for(int i=0;i<16;i++)box(23+4*i,14,3,4,(i+t)%16<7?Lime:Sea);
     for(int i=0;i<6;i++){
       int x=25+i*12,y=32+int(sinf(t*.15f+i*1.4f)*8);box(x,22,3,27,Deep);
       box(x-3,y,9,8,Steel);box(x-3,y+1,9,3,i%2?Jade:Flame);
     }
   }
   for(int i=0;i<3;i++)for(int j=0;j<5;j++)box(5+i*5-j/2,j+3,3,1,i<2?c:Paper);
   for(int i=0;i<19;i++)box(109,5+i*3,2,2,i==k?c:Ash);
 }
 void bubble(int x,int y,int r,int c){
   disk(x,y,r,Ink);disk(x,y,r-1,Jade);disk(x,y,r-2,c);disk(x-2,y-2,2,Bone);
 }
 void level(int x,int y){
   clear();bool center=abs(x)<2&&abs(y)<2;
   int a=center?Lime:Cyan;
   box(0,0,128,13,a);type(5,2,"LEVEL",Ink);type(72,2,center?"ON AXIS":"X / Y",Ink);
   for(int r=43;r>0;r-=2)disk(51,63,r,r>40?Steel:r>34?Deep:Pine);
   dial(51,63,40,a);disk(51,63,30,Sage);disk(51,63,29,Pine);
   for(int i=-24;i<=24;i+=8){
     int d=int(sqrtf(float(28*28-i*i)));box(51-d,63+i,d*2,1,Sea);box(51+i,63-d,1,d*2,Sea);
   }
   disk(51,63,13,Jade);disk(51,63,12,Ink);
   box(51,21,1,85,Sage);box(9,63,85,1,Sage);box(110,24,12,79,Steel);box(12,111,79,12,Steel);
   for(int i=-32;i<=32;i+=8){box(113,63+i,6,1,i?Ash:Mint);box(51+i,114,1,6,i?Ash:Mint);}
   bubble(116,63+y,6,a);bubble(51+x,117,6,a);
   int d=std::max(29,int(ceilf(sqrtf(float(x*x+y*y)))));
   bubble(51+x*29/d,63+y*29/d,9,center?Lime:Mint);
   for(int i=0;i<4;i++)box(108+4*i,114-i*2,2,6+i*2,(center||i<t%5)?a:Steel);
 }
 void instrument(int note,int steps,int hz){
   clear();box(0,0,128,14,Rose);type(5,3,"THEREMIN",Ink);type(90,3,"VCO-1",Ink);
   box(5,21,118,66,Plum);frame(4,20,120,68,Violet);
   for(int x=9;x<124;x+=8)box(x,21,1,65,Smoke);
   for(int y=25;y<87;y+=8)box(5,y,118,1,Smoke);
   for(int i=0;i<4;i++){
      int p=40+i*7;
      for(int x=7;x<121;x++){
         float a=x*(.04f+note*.006f)+.25f*t+i*.32f;
         int y=40+i*7+int((5+steps*1.9f)*sinf(a)+4*cosf(1.5f*a));
         stroke(x-1,p,x,y,i==0?Violet:i==1?Orchid:i==2?Rose:Sun,i==3?2:1);p=y;
      }
   }
   for(int x=0;x<30;x++)box(5+x*4,92,3,6,x*38<note*30?Rose:Steel);
   for(int i=0;i<6;i++)box(6+11*i,105,9,16,i<steps?i==t/2%steps?Paper:Cyan:Steel);
   char b[12];snprintf(b,12,"%d HZ",hz);type(76,109,b,Paper);
 }
 void incoming(){
   clear(Deep);stars(0,h,28);
   for(int d:{-1,1}){
      for(int j=0;j<3;j++)for(int i=-11;i<=11;i++)box(59+d*(21+7*j-i*i/28),17+i,3,1,(j+t/3)%3==0?Mint:Sea);
   }
   disk(60,17,16,Jade);disk(60,17,14,Pine);
   for(int j=-9;j<10;j++)box(60+j,12+j*j/12,1,4,Paper);
   box(50,17,6,6,Paper);box(65,17,6,6,Paper);
 }
 void low(){
   clear();stars(0,50);
   for(int i=0;i<13;i++)stroke(i*11-6,0,i*11,7,Tangerine,5);
   frame(25,29,73,37,Peach);frame(26,30,71,35,Peach);box(98,39,6,16,Peach);
   box(30,34,8,27,Flame);type(59,40,"!",Gold,2);
   center(79,"LOW BATTERY",Paper);center(95,"POWER DOWN",Tangerine);
   for(int i=0;i<13;i++)stroke(i*11-6,120,i*11,127,Tangerine,5);
 }
 void media(){
   clear(Deep);
   for(int x=0;x<22;x++){
     int a=2+int((6+6*sinf(.28f*x+.8f*t))*(.3f+.7f*fabsf(sinf(x*2+.7f*t))));
     for(int j=0;j<a;j+=3){box(8+x*5,14-j,4,2,j>=9?Rose:j>=6?Sun:Mint);box(8+x*5,17+j,4,2,j>=9?Berry:j>=6?Rust:Sea);}
   }
 }
 void lunar(){
   clear();stars(9,111,94);planet(93,41,12);
   for(int x=0;x<128;x++){
     int y=69+int(sinf(x*.12f)*5)+abs((x+19)%28-14)/3;
     box(x,y,1,128-y,Indigo);box(x,y,1,1,Violet);
     int j=79+abs((x+5)%43-21)/2+abs((x+2)%13-6);
     box(x,j,1,128-j,Deep);
   }
 }
};
}
