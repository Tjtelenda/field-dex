#pragma once
#include "decor_tiles.inc"
static int decorX(int z,int n){return n==1?85:z==4&&n==3?80:64;}
static void decorSprite(int id,int x,int foot,int scale,int t,bool active){
 if(id<1||id>LAST_RELIC+1)return;
 const __typeof__(decorTiles[0]) *tile=decorTiles+(id-1);
 int lift=id>=7||id==3?waveTri(t/6,3):0;
 if(id==1&&active){int u=t%24;lift+=u*(24-u)/19;}
 if(id==2||id==8||id==11||id==16)x+=waveTri(t/3,2)-1;
 if(id==4||id==5||id==6)lift=active&&t%18<6?1:0;
 int base=foot-lift;
 for(int n=0;n<169;n++){
  int a=tile->data[n/2],c=n&1?a&15:a>>4;
  if(c)rect(x+scale*(n%13-6),base+scale*(n/13-13)+1,scale,scale,c==1?BG:tile->pal[c-2]);
 }
 if(id==4){
  for(int j=0;j<3;j++){
   int b=(t/3+j*6)%18;
   int xx=x+(j-1)*scale*4+waveTri(t/4+j,4)-2;
   orb(xx,base-8*scale-b,2,0x977f);orb(xx,base-8*scale-b,1,0x2579);rect(xx-1,base-8*scale-b,1,1,IVORY);
  }
 }else if(id==2||id==12||id==16||id==20){
  int a=t/3%14;int u=x+6*scale,v=base-10*scale-a;
  if(a<10){rect(u,v,2,3,IVORY);rect(u-2,v+3,4,2,SUN);rect(u,v-1,5,2,SUN);}
 }else if(id==3||id>=7){
  twinkle(x-8*scale,base-9*scale,1+waveTri(t/4,2),SUN);
  twinkle(x+7*scale,base-4*scale,1+waveTri(t/4+2,2),TEAL);
 }
}
static void decorPlace(int z,int id,int count,int t,bool active){
 int x=decorX(z,count),foot=z==4?78:95;
 rect(x-8,foot-1,17,2,BG);rect(x-5,foot-1,11,1,DIM);
 decorSprite(id,x,foot-1,1,t,active);
}
static void decorArrival(int id){
 int age=(tr.tick-shelf.arrival+1000000)%1000000;
 int s=legendaryDecorSpecies(id);
 bool ok=shelf.status>0;
 header(ok?"A VISITOR":"RELIC");
 vista(garden.z,tr.tick);
 int f=ok?capi(age,0,43):43;
 int x=64+(43-f)*2,bob=f*(43-f)/37;
 if(f<42)for(int i=0;i<7;i++){
  int d=(f+i*11)%33;
  twinkle(63+(i-3)*d/2,72-d,1+(d%3),i%2?SUN:IVORY);
 }
 decorSprite(id,27,80,1,tr.tick,true);
 residentTint(s,x,79-bob,tr.tick/5%2,1,false);
 if(ok&&f>=30)thought(64,40,3);
 rect(1,83,126,30,BG);
 pr(86,SUN,"%s",species_name(s));
 const char *note=shelf.status==1?"MOVED IN":shelf.status==2?"SENT TO PC":shelf.status==-1?"ALREADY IN TEAM":shelf.status==-2?"UNAVAILABLE":"COLLECTION FULL";
 pr(100,TEAL,"%s",note);keysBar("Back","Done");
}
static void decorDraw(int z){
 int id=shelf.pick;
 if(garden.depth==CANDY){
  Individual *p=atHome(z,garden.focus);
  bool ok=candyCount()&&lifeNext(p)&&!storageFault;
  header("RARE CANDY");pr(21,IVORY,"%.15s",memberName(colony.home[z][garden.focus]));
  residentTint(p->species,40,65,tr.tick/5%2,1,p->flags&1);decorSprite(LAST_RELIC+1,89,65,2,tr.tick,true);
  pr(74,TEAL,"%d LEFT",candyCount());
  if(ok)pr(89,SUN,"LV %d TO LV %d",lifeLevel(p),lifeLevel(p)+1);
  else pr(89,SUN,"%s",storageFault?"SAVE ERROR":!lifeNext(p)?"GROWTH COMPLETE":"EARN FROM CONTRACTS");
  pr(102,IVORY,"%s",ok?"USE ONE?":"NO CANDY USED");keysBar("Cancel",ok?"Use":"Back");return;
 }
 if(garden.depth==DECOR_VISIT){decorArrival(id);return;}
 header("DECOR");
 int placed=decorAt(z),show=id==DECOR_PACK?placed:id;
 bool relic=show>=7,enabled=decorAvailable(z,id),here=placed&&placed==id;
 int home=decorLocation(id);
 vista(z,tr.tick);
 if(!id){
  rect(3,44,122,31,BG);pr(48,TEAL,"%s",gardenName[z]);pr(60,IVORY,"BACK TO SAFARI ZONE");keysBar("Next","Back");return;
 }
 rect(4,16,120,13,DIM);pr(19,IVORY,"%s",decorName(show));
 int x=relic?33:64;
 rect(x-16,69,33,3,BG);rect(x-11,69,23,1,SUN);
 decorSprite(show,x,68,2,tr.tick,true);
 if(relic){
  int s=legendaryDecorSpecies(show);
  residentTint(s,91,70-waveTri(tr.tick/4,3),tr.tick/6%2,1,false);
 }
 rect(0,74,128,41,BG);
 if(shelf.confirm){
  if(id==DECOR_PACK){pr(78,SUN,"REMOVE ITEM?");pr(90,TEAL,"KEEP IN COLLECTION");}
  else if(here){pr(78,SUN,"INVITE %s?",species_name(legendaryDecorSpecies(id)));pr(90,TEAL,"%s",population(z)>=3?"FULL / GOES TO PC":"JOIN SAFARI ZONE");}
  else{
   if(home>=0)pr(78,SUN,"FROM %s",gardenName[home]);
   else pr(78,SUN,"PLACE HERE?");
   if(placed)pr(90,IVORY,"PACK %s",decorName(placed));
   else pr(90,TEAL,"IN %s",gardenName[z]);
  }
  pr(103,IVORY,"%s",id==DECOR_PACK?"LOSE BOND BONUS":here?"ONE PER SPECIES":"BONUS FOR CARE");
  keysBar("Cancel",id==DECOR_PACK?"Remove":here?"Invite":home>=0?"Move":"Place");return;
 }
 if(id==DECOR_PACK){pr(83,SUN,"REMOVE ITEM");pr(99,TEAL,"STORE FOR LATER");keysBar("Next","Pack");return;}
 if(!enabled){
  pr(78,SUN,"%s",relic?species_name(legendaryDecorSpecies(id)):"LOCKED");
  if(!relic){pr(90,TEAL,"%s",sign[id-1]);pr(103,IVORY,"FINISH CONTRACT 1");}
  else if(relicGame(id)>=0){pr(90,TEAL,"%s",sign[relicGame(id)]);
   if(relicPrestige(id))pr(103,IVORY,"RANK %d + PRESTIGE %d",relicRank(id),relicPrestige(id));
   else pr(103,IVORY,"EARN RANK %d",relicRank(id));}
  else{pr(90,TEAL,"ALL RANK %d",id-15);pr(103,IVORY,"PRESTIGE %d",id==19?3:5);}
  keysBar("Next","Back");return;
 }
 if(relic)pr(78,SUN,"%s",species_name(legendaryDecorSpecies(id)));
 else if(home>=0)pr(78,SUN,"%s",gardenName[home]);
 else pr(78,SUN,"READY TO PLACE");
 pr(90,TEAL,"%s",here?"PLACED HERE":home>=0?"MOVE ITEM":"BONUS FOR CARE");
 pr(103,IVORY,"%s",relic?"+2 GUEST +1 OTHERS":"+1 BOND");
 keysBar("Next",here?(relic?"Invite":"Back"):home>=0?"Move":"Place");
}
