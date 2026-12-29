#pragma once
static void dexActor(int id,bool egg,bool shiny,int foot,int t){
 if(egg){eggSprite(64,foot,2,t);return;}
 if(id<1||id>1025||!frame_start[id])return;
 const uint8_t *base=frames_data+frame_start[id]-1;
 int phase=(t/6)&1;
 const uint8_t *f=base+38+word(base+30+phase*2);
 int size=f[0]<=24&&f[1]<=22?2:1;
 residentTint(id,64,foot,phase,size,shiny);
 if(shiny)raisedStar(91,43);
}
