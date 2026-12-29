#pragma once
#include "atlas.inc"
static int step,locationIndex,gameCursor,gameOrigin;
#include "reader.h"
static int optionsId[3],optionCount,optionIndex;
static int areaRow(void){
 int lo=0,hi=sizeof ranges/sizeof *ranges;
 while(lo<hi){int i=(lo+hi)/2;
  if(ranges[i].game<game||(ranges[i].game==game&&ranges[i].species<number))lo=i+1;else hi=i;}
 return lo<sizeof ranges/sizeof *ranges&&ranges[lo].game==game&&ranges[lo].species==number?lo:-1;
}
static int routeLength(void){
 int n=0,g=games[game-1].route;
 if(g>=0)while(n<10&&routes[g][n].town)n++;
 return n;
}
static void chooseTitle(int title){
 if(game!=title){game=title;locationIndex=step=0;}
 if(playing!=title){playing=title;prefDirty=true;}
}
static void rememberHint(void){
 chooseTitle(game);
 if(routeLength()&&(lastGame!=game||lastStep!=step)){
  lastGame=game;lastStep=step%routeLength();prefDirty=true;
 }
}
static void describe(int id,char *buf){
 if(id>2000&&id<=3025)snprintf(buf,30,"VS %.15s",species_name(id-2000));
 else if(id>0&&id<=1025)snprintf(buf,30,"%.18s",species_name(id));
 else if(id>=4000&&id<4324){int a=(id-4000)/18,b=(id-4000)%18;snprintf(buf,30,"%s%s%s",types[a],a==b?"":"/",a==b?"":types[b]);}
 else if(id>6100&&id<=6153)snprintf(buf,30,"%.18s",games[id-6101].name);
 else if(id>=7010&&id<7540){int n=(id-7000)/10;snprintf(buf,30,"%.7s %.10s",games[n-1].name,routes[games[n-1].route][id%10].town);}
 else if(id>=9000){snprintf(buf,30,"Team");for(int i=0;i<sizeof vocabulary/sizeof *vocabulary;i++)if(vocabulary[i].id==id){snprintf(buf,30,"%.20s",vocabulary[i].text);break;}}
 else if(id>=8000)snprintf(buf,30,"Emerald %.10s",routes[2][id==8010?3:id%10].town);
 else if(id>=6000&&id<=6004){const char *o[]={"Where to catch","Game guide","Choose game","Next step","Previous step"};snprintf(buf,30,"%s",o[id-6000]);}
 else {snprintf(buf,30,"Type mode");for(int i=0;i<sizeof vocabulary/sizeof *vocabulary;i++)if(vocabulary[i].id==id){snprintf(buf,30,"%.18s",vocabulary[i].text);break;}}
}
static void linepair(const char *s,int y,int color){
 char a[22];snprintf(a,sizeof a,"%.20s",s);text(-1,y,a,1,color);
 if(strlen(s)>20)text(-1,y+10,s+20,1,color);
}
static void guideDraw(void){
 char b[50];
 if(page==READER){readerDraw();return;}
 if(page==17){
  header("GUIDE / RESUME");
  text(-1,26,games[lastGame-1].name,1,SUN);
  text(-1,41,routes[games[lastGame-1].route][lastStep].town,1,IVORY);
  rect(5,60+queryCursor*21,118,17,TEAL);
  text(-1,65,"CONTINUE",1,queryCursor?IVORY:BG);
  text(-1,86,"NEW INQUIRY",1,queryCursor?BG:IVORY);
  keysBar("Next","Select");return;
 }
 if(page==18){
  header("GUIDE / LAST");
  text(-1,22,"LAST MILESTONE?",1,SUN);
  int n=routeLength();
  for(int k=-1;k<=1;k++){
   if(!k)rect(2,58,124,16,TEAL);
   text(-1,62+k*20,routes[games[game-1].route][(queryCursor+n+k)%n].town,1,k?IVORY:BG);
  }
  keysBar("Next","Select");return;
 }
 if(page==14){
  header("DID YOU MEAN");
  for(int j=0;j<optionCount;j++){
   int y=32+j*25;describe(optionsId[j],b);
   if(j==optionIndex)rect(3,y-6,122,20,TEAL);
   text(-1,y,b,1,j==optionIndex?BG:IVORY);
  }
  text(-1,103,"3X R CANCEL",1,SUN);keysBar("Next","Choose");return;
 }
 if(page==13){
  header((gameOrigin==7||gameOrigin==HOME||gameOrigin==22)?"SETTINGS":gameOrigin==17?"WHICH GAME?":gameOrigin==12?"GUIDE / GAME":"FIND / GAME");
  if(gameOrigin==7||gameOrigin==HOME||gameOrigin==22)text(-1,18,"CURRENTLY PLAYING",1,SUN);
  if(gameOrigin==17){
   int g=nextEdition(nextEdition(gameCursor,-1),-1);
   for(int i=-2;i<=2;i++){
    int y=58+i*17;if(!i)rect(2,y-4,124,15,TEAL);
    text(-1,y,games[g-1].name,1,i?IVORY:BG);g=nextEdition(g,1);
   }
   text(-1,105,lastJourney.edition==gameCursor?"GAME SAVE FOUND":"HOLD L TO SCROLL",1,SUN);keysBar("Next","Open");return;
  }
  for(int i=-2;i<=2;i++){int y=60+i*17;
   if(!i)rect(2,y-4,124,15,TEAL);
   text(-1,y,games[(gameCursor-1+i+53)%53].name,1,i?IVORY:BG);}
  snprintf(b,sizeof b,"%d/53  3X R CANCEL",gameCursor);text(-1,103,b,1,SUN);
  keysBar("Next",(gameOrigin==7||gameOrigin==HOME||gameOrigin==22)?"Set":"Choose");return;
 }
 header(page==11?"FIND / LOCAL":"NEXT / LOCAL");
 text(-1,21,games[game-1].name,1,SUN);
 if(page==11){
  int r=areaRow();text(-1,34,species_name(number),1,TEAL);
  if(r<0){text(-1,58,games[game-1].covered?"NO RECORD":"NO DATA FOR GAME",1,IVORY);text(-1,79,"CHECK OTHER SOURCE",1,TEAL);}
  else{
   int k=ranges[r].start+locationIndex%ranges[r].count;
   linepair(labels[spots[k][0]],47,IVORY);linepair(labels[spots[k][1]],70,SUN);
   snprintf(b,sizeof b,"%d/%d  2R MENU",locationIndex+1,ranges[r].count);text(-1,100,b,1,TEAL);
  }
 }else{
  int g=games[game-1].route;
  if(g<0)text(-1,56,"NO GUIDE FOR GAME",1,IVORY);
  else{
   int k=step%routeLength();
   text(-1,36,"AFTER",1,TEAL);text(-1,48,routes[g][k].town,1,IVORY);
   text(-1,64,"NEXT",1,TEAL);linepair(routes[g][k].hint,76,SUN);
   if((g==2||g==12||g==15)&&k==3)text(-1,99,"TOWN / NO GYM",1,IVORY);
   else{snprintf(b,sizeof b,"%d/%d  2X R EXIT",k+1,routeLength());text(-1,99,b,1,TEAL);}
  }
 }
 if((page==11&&(areaRow()<0||ranges[areaRow()].count<=1))||(page==12&&!routeLength()))keysBar("Exit","Game");
 else keysBar("Next","Game");
}
