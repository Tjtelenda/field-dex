#pragma once
#include "practice_room.inc"
// The lesson owns separate volatile SRAM. No journal, quick resume, player
// save, party or write callback can be reached from this loop.
static void roomSeed(uint8_t*ram,bool yellow){
 memset(ram,0,CART_SAVE);
 const uint16_t (*row)[2]=yellow?roomy:roomb;
 unsigned n=yellow?sizeof roomy/sizeof roomy[0]:sizeof roomb/sizeof roomb[0];
 for(unsigned i=0;i<n;i++)ram[row[i][0]]=row[i][1];
}
static int roomBootKey(int frame){
 return frame>=660&&frame<665?8:frame>=960&&frame<965?8:frame>=1160&&frame<1165?1:frame>=1240&&frame<1245?1:0;
}
static int roomPractice(uint8_t*cart,uint8_t*ram){
 roomSeed(ram,isYellow);
 if(!pocketInit(cart,ram,fb))return TRY_MISS;
 header("PRACTICE ROOM");text(-1,36,"GETTING READY",1,SUN);text(-1,82,"BOTH TO SKIP",1,TEAL);
 for(int i=0;i<1540;i++){
  if(!(i%44)){
   if(left_key()&&button())return TRY_NONE;
   rect(8,60,112,5,DIM);rect(8,60,i*112/1540,5,TEAL);flush();WAIT(1);
  }
  if(!pocketFrame(roomBootKey(i),false))return TRY_MISS;
 }
 if(pocketLessonState()!=1)return TRY_MISS;
 PocketKeys controls={0};
 int settle=0,startFrames=0;
 unsigned tick=0;uint32_t lastInput=now();
 for(;;){
  unsigned ms=now();int key=left_key()+2*button();
  if(key)lastInput=ms;
  if(ms-lastInput>=90000||key==3)return TRY_NONE;
  int mask=pocketPoll(&controls,key,ms);
  int state=pocketLessonState();
  if(!state)return TRY_MISS;
  if(controls.menu){
   if(state!=2){controls.menu=0;controls.skip=true;continue;}
   if(controls.choice>1)controls.choice=0;
   header("GAME BOY");text(-1,30,"CHOOSE START",1,TEAL);
   for(int i=0;i<2;i++){
    if(i==controls.choice)rect(8,47+i*18,112,14,SUN);
    text(-1,50+i*18,i?"START":"RESUME",1,i==controls.choice?BG:IVORY);
   }
   keysBar("Next","Pick");flush();WAIT(12);continue;
  }
  if(state==1)mask=mask==16?16:0;
  else{
   settle++;
   if(mask==8&&!startFrames&&settle>22)startFrames=1;
   mask=startFrames&&startFrames<=5?8:0;
  }
  if(startFrames>180){startFrames=0;controls=(PocketKeys){0};}
  if(!pocketFrame(mask,true))return TRY_MISS;
  if(startFrames)startFrames++;
  int result=pocketLessonState();
  if(startFrames>45&&result==4){footer("START OPENED!");flush();WAIT(1000);return TRY_DONE;}
  if(!(tick++%2)){
   const char*directions[]={"UP","RIGHT","DOWN","LEFT"};
   char line[22];snprintf(line,sizeof line,"%s / L TO TURN",directions[controls.dir]);
   footer(startFrames?"OPENING START":result==2?"HOLD L FOR START":controls.dir==1?"RIGHT / HOLD R":line);
   flush();
  }
  int dt=(int)(now()-ms);WAIT(dt<16?16-dt:1);
 }
}
