#pragma once
static int studyLane(int m){return m==DETECT?0:m==BLITZ?1:2;}
static int studyQuota(int k){
 static const uint8_t quota[]={30,60,100,150,200};return quota[k];
}
static bool examReady(int m,int k){
 return progress.studied[studyLane(m)][k]>=studyQuota(k);
}
// Only the short log changes within a ten-question practice block.
// Its last byte holds lane*10 + partial answers. Flush on switch or at ten.
static void studyAnswer(void){
 int m=tr.mode,k=progress.tier[m],lane=studyLane(m)*5+k;
 if(examReady(m,k))return;
 int v=book.charge[2],other=v/10,n=v%10;
 if(other>=15)n=0;
 if(n&&other!=lane){
  progress.studied[other/5][other%5]+=n;n=0;
 }
 if(++n>=10||progress.studied[lane/5][k]+n>=studyQuota(k)){
  progress.studied[lane/5][k]+=n;n=0;
 }
 book.charge[2]=n?lane*10+n:0;pending=true;
}
static unsigned studiedNow(int m,int k){
 int lane=studyLane(m);
 return progress.studied[lane][k]+(book.charge[2]/10==lane*5+k?book.charge[2]%10:0);
}
static void prestigeReward(void){
 memset(progress.studied,0,sizeof progress.studied);book.charge[2]=0;
 int room=9-eggStore.uses;
 if(room>3)room=3;
 eggStore.uses+=room;book.coins+=(3-room)*50;
}
