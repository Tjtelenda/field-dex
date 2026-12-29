#pragma once
#include "red_frames.inc"
static void rawTrainer(const uint8_t *p,int x,int y){
 for(;*p!=255;p+=5)rect(x+p[0],y+p[1],p[2],1,word(p+3));
}
static void redSprite(const uint8_t *p,int x,int y){
 if(trainerChoice==1){
  static const uint8_t *const red[]={redBack,redFull,redRun0,redRun1,redRun2,redWalk0,redWalk1,redWalk2,redWalk3,redFish0,redFish1,redFish2,redFish3};
  static const uint8_t *const leaf[]={leafBack,leafFull,leafRun0,leafRun1,leafRun2,leafWalk0,leafWalk1,leafWalk2,leafWalk3,leafFish0,leafFish1,leafFish2,leafFish3};
  for(int i=0;i<13;i++)if(p==red[i]){p=leaf[i];break;}
 }
 rawTrainer(p,x,y);
}
static void trainerPortrait(int x,int y,int tick){
 (void)tick;redSprite(redBack,x+4,y);
}
static void runTrainer(int x,int foot,int phase,bool air){
 static const uint8_t *const pose[]={redRun1,redRun0,redRun2,redRun0};
 int i=air?2:phase&3;
 redSprite(pose[i],x-8,foot-(i==2?30:29));
}
static void trailTrainer(int dir){
 static const uint8_t *const pose[]={redWalk0,redWalk1,redWalk2,redWalk3};
 redSprite(pose[dir&3],108,43);
}
