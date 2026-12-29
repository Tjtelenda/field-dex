#pragma once
#include "game_headers.h"
#include "park_headers.h"
static void campDraw(void){
 static const uint16_t inks[]={0x77f2,0xfdb8,0x5edf,0xff24,0x679e,0x97aa,0xd59f,0xfe4a,0xe6b5,0xff4a,0xfe9a,0xadde,0x67b9,0xafff,0xfed4};
 int m=tr.mode,t=tr.tick,pos=campIndex(m),g=campGroup(pos),start=groupFirst[g];
 uint16_t ink=inks[pos];char tag[22];
 rect(0,0,128,128,BG);
 if(m==LEGENDS){
  int d=7+(t/45)%GUEST_TOTAL;
  for(int j=0;j<11;j++)twinkle(6+j*11,19+(j*13)%37,waveTri(t/3+j,3),TEAL);
  fieldFront(legendaryDecorSpecies(d),42,60,60,41,false);
  decorSprite(d,96,53,2,t,true);
 }else if(m<=PROF)gameHeader(m,t);else parkHeader(m,t);
 rect(0,0,128,14,BG);rect(0,12,128,2,ink);
 text(4,3,groupName[g],1,ink);
 snprintf(tag,sizeof tag,"%d/%d",pos-start+1,groupFirst[g+1]-start);
 text(106,3,tag,1,IVORY);
 for(int i=0;i<5;i++)rect(61+8*i,5,6,4,i==g?ink:DIM);
 rect(0,62,128,53,BG);rect(0,62,128,1,ink);
 pr(66,0x9cfc,"%s",sign[parkOrder[(pos+STATIONS-1)%STATIONS]]);
 rect(3,77,122,16,ink);text(6,82,">",1,BG);pr(82,BG,"%s",sign[m]);
 pr(97,0x9cfc,"%s",sign[campNext(m,false)]);
 for(int i=0;i<STATIONS;i++)rect(4+i*8,109,6,3,i==pos?ink:campGroup(i)==g?0x53cf:DIM);
#ifdef MAC_FIELD
 footer(storageFault?"RAM ONLY / NO SAVE":"SPACE NEXT / ENTER");
#else
 if(storageFault)footer("RAM ONLY / NO SAVE");else keysBar("Next","Open");
#endif
}
