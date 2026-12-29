#pragma once
#include "trade.h"
static void stationLine(int y,const char*s){
 rect(5,y-4,118,15,SUN);text(-1,y,s,1,BG);
}
static int stationAsk(const char*title,const char*a,const char*b,const char*d){
 header(title);text(-1,30,a,1,TEAL);text(-1,48,b,1,IVORY);
 stationLine(81,d);keysBar("Back","OK");flush();return cartEvent();
}
static int stationMove(uint8_t*m,int move){
 if(!teamData)return -1;
 int row=0;
 for(;;){
  header("NEW MOVE");pr(23,SUN,"%.19s",tmMove(move));
  for(int j=0;j<5;j++){
   int y=43+j*14;
   if(row==j)rect(4,y-3,120,13,TEAL);
   pr(y,row==j?BG:IVORY,"%.19s",j?tmMove(m[7+j]):"SKIP MOVE");
  }
  keysBar("Next",row?"Forget":"Skip");flush();
  int key=cartEvent();if(key==1){row=(row+1)%5;continue;}
  if(key!=2)return -1;
  if(!row)return 4;
  int id=m[7+row];if(id==15||id==19||id==57||id==70||id==148){
   stationAsk("KEEP HM","HM MOVES STAY","PICK ANOTHER MOVE","BACK");continue;
  }
  int a=stationAsk("FORGET MOVE?",tmMove(id),tmMove(move),"REPLACE MOVE?");
  if(a==2)return row-1;
  if(a!=1)return -1;
 }
}
static int stationNext(int dir,int from,int n){
 for(int i=from+1;i<=n;i++){
  if(dir==TO_ZONE)return i;
  if(dir==SUPPLIES){if(extras.trade.gift[i])return i;continue;}
  Individual*p=&colony.member[i];
  if(i&&i!=pendingHatch&&p->species&&p->species<=151&&!(((p->flags&224)==32||(p->flags&224)==96)))return i;
 }
 return -1;
}
static void stationMenu(int row){
 static const char*const labels[]={"Visit Safari Zone","Join my team","Pick up supplies","Stamp card"};
 header("PARTNER STATION");
 for(int i=0;i<4;i++){
  int y=25+15*i;
  if(row==i)stationLine(y,labels[i]);else text(-1,y,labels[i],1,IVORY);
 }
 text(-1,87,"TAP BOTH / BACK",1,TEAL);
 int n=0;for(int i=0;i<7;i++)n+=extras.trade.gift[i];
 pr(102,TEAL,"%d STAMPS / %d PKG",extras.trade.stamps,n);keysBar("Next","Pick");
}
static void stampCard(void){
 header("STAMP CARD");
 pr(22,SUN,"GIFT IN %d WINS",4-extras.trade.tick);
 for(int i=0;i<6;i++){
  int y=35+i*11;text(5,y,sign[i],1,IVORY);
  for(int j=0;j<5;j++)rect(94+6*j,y,5,6,extras.trade.wins[i]>j?TEAL:DIM);
 }
 pr(103,TEAL,"FILL FOR RARE CANDY");keysBar("Back","OK");
}
static void stationCard(const uint8_t*c,const uint8_t*s,int dir,int k,int id,const char*why){
 header(dir==TO_ZONE?"TO SAFARI ZONE":dir==TO_BLUE?"TO GAME":"SUPPLY BOX");
 if(dir==SUPPLIES){
  rect(43,32,42,25,0xb186);rect(40,30,48,7,SUN);rect(61,30,6,27,TEAL);
  pr(63,IVORY,"%s X%d",supply[k],extras.trade.gift[k]);pr(79,TEAL,"ADD ONE TO BAG");
 }else{
  encounter(id,64,56,0,1);
  editionTag(49,21,id);
  if(dir==TO_BLUE)text(87,24,bluePrice(s,id)==4?"OWNED":bluePrice(s,id)==8?"SEEN":"NEW",1,SUN);
  int lv=dir==TO_ZONE?s[BParty+41+k*44]:travelLevel(s,k);
  const char*name=dir==TO_BLUE&&*nickname(k)?nickname(k):species_name(id);
  pr(60,IVORY,"%d %.10s LV%d",dir==TO_ZONE?k+1:k,name,lv);
  if(dir==TO_ZONE)pr(74,TEAL,"FREE / %.12s",homeIndex[nativeArea[id]][2]?"PC":gardenName[nativeArea[id]]);
  else if(guestAt(k)>=0)pr(74,TEAL,"RETURN FOR FREE");
  else pr(74,TEAL,"LV%d > %d / %d STAMPS",lifeLevel(&colony.member[k]),lv,bluePrice(s,id));
 }
 stationLine(96,why?why:"CHECK TRANSFER");
 keysBar("Next",why?"Back":"Review");
}
static void stationArrival(int dir,int id){
 for(int i=0;i<=16;i++){
  header("PARTNER STATION");int x=dir==TO_ZONE?112-i*6:16+i*6;
  for(int j=0;j<3;j++)rect(8,50+j*5,112,1,j==1?SUN:DIM);
  rect(x-6,49,13,6,0xf904);rect(x-6,56,13,6,IVORY);rect(x-2,53,5,5,BG);rect(x-1,54,3,3,SUN);
  pr(87,TEAL,"%s",dir==TO_ZONE?"TO SAFARI ZONE":dir==SUPPLIES?"BAG DELIVERY":"JOINING THE TEAM");
  flush();WAIT(26);
 }
 header("ARRIVED");
 if(id)encounter(id,64,72,0,2);
 pr(84,SUN,"%s",id?species_name(id):"ITEM IN BAG");pr(100,TEAL,"SAVED");flush();WAIT(900);
}
static void tradeView(const uint8_t*c,uint8_t*s,bool resume){
 int row=0;
 for(;;){
  stationMenu(row);flush();int key=cartEvent();
  if(key==1){row=(row+1)%4;continue;}
  if(key!=2)return;
  if(row==3){stampCard();flush();if(cartEvent()<0)return;continue;}
  if(storageFault||!blueOK(c,s)){
   stationAsk("GAME SAVE","SAVE IN THE GAME","THEN COME BACK","NO CHANGES");return;
  }
  int max=row==TO_ZONE?s[BParty]-1:row==TO_BLUE?colony.used:6;
  int k=stationNext(row,-1,max);
  if(k<0){stationAsk("PARTNER STATION",row==SUPPLIES?"NO GIFTS YET":"NO KANTO PALS",row==SUPPLIES?"CHECK STAMP CARD":"RAISE ONE FIRST","BACK");continue;}
  for(;;){
   int id=row==TO_ZONE?dexNo(c,s[BParty+1+k]):row==TO_BLUE?colony.member[k].species:0;
   const char*why=tradeBlock(c,s,row,k);
   stationCard(c,s,row,k,id,why);flush();key=cartEvent();
   if(key<0)return;
   if(key==1){k=stationNext(row,k,max);if(k<0)k=stationNext(row,-1,max);continue;}
   if(key!=2||why)break;
   key=stationAsk("EDIT GAME SAVE?",row==TO_ZONE?"LEAVES GAME PARTY":row==SUPPLIES?supply[k]:"LEAVES SAFARI ZONE",resume?"RESUME WILL CLEAR":"USES IN-GAME SAVE",row==SUPPLIES?"ADD ITEM?":"MOVE PARTNER?");
   if(key<0)return;
   if(key!=2)continue;
   if(!tradeApply(c,s,row,k,stationMove))return;
   footer("SAVING / KEEP ON");flush();
   if(!tradeCommit(s)){
    header("CHECK STORAGE");pr(48,SUN,"RELOADING SAVES");flush();WAIT(1600);
#ifdef ESP_PLATFORM
    esp_restart();
#endif
    return;
   }
   stationArrival(row,id);return;
  }
 }
}
