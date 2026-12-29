#pragma once
#include "league_emblems.h"
// Results use the same 14 px title and two fixed key targets as the rest
// of the park. Leave the sky clear for sprites, never put text on scenery.
enum { PAPER_INK=0x1949, PAPER_SEA=0x032f, PAPER_RED=0x9948, PAPER=0xffdc };
static void prizePaper(int y,int accent){
 rect(0,y+2,128,113-y,PAPER_INK);rect(2,y,124,115-y,PAPER_INK);
 rect(2,y+3,124,109-y,PAPER);rect(4,y+1,120,113-y,PAPER);
 rect(4,y+1,120,12,accent);
 rect(4,y+13,120,1,PAPER_INK);
 rect(4,112,120,1,0xcdaf);
}
static void prizeSky(const char *title,int m){
 static const uint16_t sky[]={0x359c,0x8278,0x1253,0x2477,0x148f,0x555e};
 header(title);
 campWash(sky[m%6],0xe79d);
 for(int i=0;i<6;i++){
  int x=138-(tr.age/6+i*29)%158,y=18+(i*17)%12;
  rect(x-9,y,19,2,0xd73e);rect(x-4,y-2,9,2,0xd73e);
 }
 for(int i=0;i<128;i+=2){
  int y=31+waveTri(i+4,19)/2+waveTri(i,9)/2;
  rect(i,y,2,54-y,0x4df1);
 }
 rect(0,43,128,12,0xc7ab);rect(0,45,128,2,0x7d6b);
}
static void prizeSeal(int icon,int item){
 int t=tr.age,bob=waveTri(t/5,3);
 rect(20,43,18,2,0x64eb);rect(100,43,16,2,0x64eb);
 redSprite(redWalk1,20,13);
 int p=partnerSpecies();
 if(p)fieldFront(p,106,44-bob,32,25,false);
 else berryPickup(107,34-bob,false,t);
 if(item)decorSprite(item,64,45,2,t,true);
 else{
  orb(64,32-bob,15,0x82e5);orb(64,31-bob,14,SUN);
  orb(64,31-bob,12,0xfe74);orb(64,31-bob,10,0x198e);
  leagueEmblem(57,24-bob,icon,true);
 }
 for(int j=0;j<4;j++)twinkle(41+45*(j&1),21+18*(j>>1),1+waveTri(t/4+j,2),IVORY);

}
