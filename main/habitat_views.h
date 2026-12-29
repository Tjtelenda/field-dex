#pragma once
static const char *palFlavor(int f){
 static const char *const flavors[]={"Sweet","Spicy","Tangy","Dry","Bitter","Back"};
 return flavors[f];
}
static const char *palKind(const Individual *p){
 static const char *const nature[]={"Lazy","Curious","Social","Playful","Timid","Adventurous","Gluttonous"};
 return nature[natureOf(p)];
}
static const char *palLight(int h){
 static const char *const hour[]={"DAWN","DAY","DUSK","NIGHT"};return hour[h];
}
static const char *palRank(int v){return v>=72?"BEST PALS":v>=36?"CLOSE":v>=12?"FRIENDS":"NEW";}
static const char *palSpot(int z,int a){
 static const char *const spots[][3]={
  {"Fern bank","Sun patch","Old oak"},{"Blue grotto","Sand bed","Reef edge"},
  {"Red rocks","Dune","Dry wash"},{"Ice cave","Snow bed","Snowdrift"},
  {"West bluff","Meadow","East bluff"},{"Night fern","Pool","Tree shade"},
  {"Ash boulder","Hot spring","Lava ledge"},{"Reeds","Mudbank","Lily pad"}
 };
 return spots[z][a];
}
static void palDraw(int z,int k){
 int slot=colony.home[z][k];
 Individual *p=atHome(z,k);
 header(garden.depth==TASTING?"BERRY KITCHEN":memberName(slot));
 if(garden.depth==TASTING){
  int f=garden.flavor;
  static const uint16_t colors[]={0xf97b,RED,0xdfe5,0xdd69,TEAL,IVORY};
  int x=64,y=45-waveTri(tr.tick/4,4);
  rect(43,52,42,3,DIM);rect(50,55,28,2,DIM);
  if(f<5){
   orb(x,y-3,10,BG);orb(x,y-3,9,colors[f]);orb(x-3,y-6,2,IVORY);
   rect(x-1,y-17,2,6,TEAL);rect(x+1,y-15,6,3,TEAL);rect(x+5,y-17,4,2,TEAL);
   if(palSeen(slot,PAL_FOOD)&&palFood(p)==f)thought(x+22,y-5,3);
  }
  pr(65,SUN,"%s",palFlavor(f));
  pr(82,IVORY,"STOCK %u",book.berry);
  pr(100,TEAL,"%s",f==5?"NO COST":book.berry?"USES ONE BERRY":"OUT OF BERRIES");
  keysBar("Next",f==5?"Back":"Feed");return;
 }
 if(garden.branch==0){
  static const char *const habit[]={"Loves long naps","Finds extra coins","Makes pals faster","Loves to bounce","Warms up slowly","Trail explorer","Loves a good meal"};
  residentTint(p->species,64,60,tr.tick/10%2,1,p->flags&1);
  pr(66,SUN,"%s",palKind(p));
  pr(79,IVORY,"%s",habit[natureOf(p)]);
  pr(96,TEAL,"%s",garden.flash?garden.status==1?"A FAVORITE":"BERRY EATEN":"TRY A BERRY");
  keysBar("Likes","Taste");return;
 }
 if(garden.branch==1){
  pr(22,TEAL,"FAVORITES");
  const char *values[]={
    palSeen(slot,PAL_FOOD)?palFlavor(palFood(p)):"Try a berry",
    palSeen(slot,PAL_GAME)?sign[palGame(p)]:"Play games",
    palSeen(slot,PAL_TOY)?decorName(palDecor(p)):"Try decor",
    palSeen(slot,PAL_HOUR)?palLight(palHour(p)):"Give care",
    palSeen(slot,PAL_PLACE)?palSpot(z,palPlace(p)):"Try rest"};
  static const char *const label[]={"FOOD","GAME","TOY","TIME","SPOT"};
  for(int i=0;i<5;i++){
   int y=34+i*12;
   text(4,y,label[i],1,IVORY);text(36,y,values[i],1,palSeen(slot,1<<i)?SUN:TEAL);
  }
  pr(98,IVORY,"%s / %s",gardenName[z],palLight(dayPart()));
  keysBar("Pals","Back");return;
 }
 pr(22,TEAL,"ROOMMATES");
 int rows=0;
 for(int j=0;j<3;j++){
  int other=colony.home[z][j];if(!other||j==k)continue;
  int y=36+rows++*32,f=palScore(slot,other);
  residentTint(atHome(z,j)->species,19,y+21,tr.tick/9%2,1,atHome(z,j)->flags&1);
  text(39,y,memberName(other),1,IVORY);text(39,y+10,wlAwaySlot(z,j)?"TRAINING":palRank(f),1,SUN);
  gauge(39,y+20,77,f,72,0xeb18);
 }
 if(!rows){pr(45,SUN,"NO ROOMMATES YET");pr(65,IVORY,"WITHDRAW FROM PC");}
 pr(101,TEAL,rows?"PLAY OR SPEND TIME":"OR HATCH A PAL");
 keysBar("Traits","Back");
}
static const char *signName(int what){
 static const char *const names[]={"A RUSTLE","TINY TRACKS","A GLINT","A VISITOR","A SHADOW"};
 return names[what];
}
static void signDraw(int z,int t){
 int type=garden.branch,r=garden.status;
 header(signName(type));vista(z,t);gardenAir(z,t);
 if(r==1){
  for(int j=0;j<5;j++){
   int x=51+j*7,y=53-waveTri(t/2+j*4,13);
   orb(x,y,5,BG);orb(x,y,4,0xf501);orb(x,y-1,3,SUN);rect(x-1,y-3,1,4,IVORY);
  }
  twinkle(83,39,1+waveTri(t/3,4),SUN);
 }
 else if(r==4)decorSprite(5,64,66,2,t,true);
 else if(type>=SIGN_GUEST)fieldFront(garden.find,64,68,47,42,!r&&type==SIGN_SHADE);
 else{
  signArt(z,type,t,0);twinkle(83,42,2+waveTri(t/4,4),SUN);
 }
 rect(0,74,128,40,BG);
 if(r<0)pr(83,SUN,"%s",r==-2?"NO SPACE":r==-3?"WALLET FULL":"CHECK SAVE");
 else if(r==1)pr(83,SUN,"%d COINS",garden.find);
 else if(r==4)pr(83,SUN,"3 BERRIES");
 else if(type>=SIGN_GUEST)pr(83,SUN,"%s",!r&&type==SIGN_SHADE?"MYSTERY FRIEND":species_name(garden.find));
 else pr(83,SUN,"TAKE A LOOK?");
 const char *note=r==2?"MOVED IN":r==3?"SENT TO PC":r?gardenName[z]:type>=SIGN_GUEST?"INVITE TO STAY?":gardenName[z];
 pr(99,IVORY,"%s",note);
 if(r)keysBar("Back","Done");else keysBar("Leave",type>=SIGN_GUEST?"Invite":"Look");
}
