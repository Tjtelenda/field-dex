#pragma once
static void skyRecord(void){
 int next=0,bits=constellation(&next);
 bool complete=keeper();
 header(complete?"STAR KEEPER":"STAR JOURNAL");
 if(complete){
  foilFrame(4,17,120,93,cardPulse/2);
  fieldFront(151,32,59,38,35,false);fieldFront(493,93,60,49,38,false);
  twinkle(57,32,cardPulse%4,SUN);twinkle(65,45,(cardPulse+2)%4,TEAL);
 }else{
  int id=next?legendaryDecorSpecies(next):493;
  fieldFront(id,25,54,39,35,false);
  text(49,21,species_name(id),1,IVORY);
  text(49,33,gardenName[nativeArea[id]],1,TEAL);
  char count[20];snprintf(count,sizeof count,"%d/14 RAISED",__builtin_popcount(bits));text(49,46,count,1,SUN);
 }
 for(int k=0;k<14;k++){
  int x=10+(k%7)*16,y=60+12*(k/7);
  if(bits&(1<<k))raisedStar(x,y);
  else{int c=legendaryDecorUnlocked(7+k)?TEAL:DIM;rect(x+2,y+3,6,2,c);rect(x+4,y+1,2,6,c);}
 }
 if(complete){pr(86,SUN,"14 STARS / COMPLETE");pr(98,IVORY,"PRISM FOIL EARNED");}
 else if(next){pr(86,SUN,"%s",legendaryDecorName(next));pr(99,IVORY,"%s",legendaryDecorUnlocked(next)?"RAISE TO LV 30":"CONTRACTS / RANKS");}
 else pr(93,TEAL,"P5 / ALL RANK 5");
 keysBar("Badges","Legends");
}
static void legendBook(void){
 int d=journalRelic,s=legendaryDecorSpecies(d),z=nativeArea[s],m=relicGame(d);
 bool open=legendaryDecorUnlocked(d);
 Individual *guest=NULL;
 for(int j=1;j<=colony.used;j++)if(colony.member[j].species==s){guest=&colony.member[j];break;}
 header("LEGEND JOURNAL");
 fieldFront(s,30,57,52,32,false);
 decorSprite(d,94,52,2,cardPulse*2,open);
 rect(4,59,120,11,DIM);pr(61,SUN,"%s",legendaryDecorName(d));
 pr(73,TEAL,"%s",gardenName[z]);
 pr(16,IVORY,"%02d/%d  %s",d-6,GUEST_TOTAL,species_name(s));
 if(guest){
  pr(86,SUN,"LV %d / %s",lifeLevel(guest),wlAway(guest)?"WALK":storedInPC(guest)?"IN PC":"AT HOME");
  pr(100,IVORY,"%s",raised(guest)?"RAISED":storedInPC(guest)?"PC / WITHDRAW":wlAway(guest)?"WALK SYNC":"CARE / PLAY");
 }else if(open){
  pr(86,SUN,"%s",progress.decor[z]==d?"RELIC PLACED":"RELIC READY");
  pr(100,IVORY,"%s",progress.decor[z]==d?"DECOR / INVITE":"DECOR / PLACE");
 }else{
  pr(86,IVORY,"%s",m<0?"ALL SIX GAMES":sign[m]);
  if(relicPrestige(d))pr(100,SUN,"RANK %d + PRESTIGE %d",relicRank(d),relicPrestige(d));
  else pr(100,SUN,"CLAIM RANK %d",relicRank(d));
 }
 keysBar("Next",open&&!guest&&jumpHabitat?"Visit":"Back");
}
