#pragma once
// Never consume an item or start an evolution from a status page.
static const char *inspectItem(int id){
 switch(id){
 case 869:return "STRAWBERRY SWEET";
 case 892:return "SCROLL OF DARKNESS";
 case 936:return "AUSPICIOUS ARMOR";
 case 1013:return "UNREMARKABLE TEACUP";
 default:return growthRule[id].item;
 }
}
static void stoneStatus(Rule r,int y){
 int ink=stoneAccess(r)?TEAL:SUN;
 // Faceted marker and the same status ribbon on both paths into evolution.
 int x=50-3*(int)strlen(r.item);
 for(int j=0;j<7;j++){
  int w=3-abs(j-3);rect(x-w,y+j,2*w+1,1,j<3?IVORY:ink);
 }
 rect(x-1,y+3,2,2,BG);
 pr(y,IVORY,"%s",r.item);
 rect(4,y+10,120,11,DIM);
 static const char *const lanes[]={"RUN","DETECT","BLITZ","FISH","SAFARI","PROF"};
 int m=stoneTrack(r);
 if(stoneAccess(r))pr(y+12,ink,"STONE CASE / OPEN");
 else pr(y+12,ink,"%s R1 OR PRESTIGE 1",m>=0?lanes[m]:"");
}
static void inspectDraw(int slot,int tab){
 const Individual *p=&colony.member[slot];
 int pages=inspectPages(p),lv=lifeLevel(p);
 if(tab<0||tab>=pages)tab=0;
 if(tab==pages-1){
  bool pinned=partnerPinned&&partnerPinned(slot);
  header("FAVORITE");residentTint(p->species,64,63,tr.tick/8%2,1,p->flags&1);
  text(-1,72,memberName(slot),1,IVORY);
  text(-1,92,pinned?"PINNED":"NOT PINNED",1,pinned?SUN:TEAL);
  keysBar("Summary",pinned?"Unpin":"Pin");return;
 }
 if(tab==pages-2){
  header("RIBBONS");
  unsigned won=ribbonMask(slot);
  const TrailBadges *b=&extras.trail.badge[slot];
  for(int i=0;i<6;i++){
   bool got=(won>>i)&1;int y=22+i*15;
   int c=got?SUN:DIM;
   rect(5,y+4,3,7,c);rect(10,y+4,3,7,c);orb(9,y+2,4,c);
   if(got)twinkle(9,y+2,2,IVORY);
   text(17,y,ribbonName[i],1,got?SUN:IVORY);
   char tip[24];
   if(got)strcpy(tip,"OK");
   else if(!i)snprintf(tip,sizeof tip,"%u/100K",(unsigned)(p->steps/1000));
   else if(i==1)snprintf(tip,sizeof tip,"%u/255",p->bond);
   else if(i==2)snprintf(tip,sizeof tip,"%u/50",b->fish);
   else if(i==3)snprintf(tip,sizeof tip,"%d/6+P",ribbonCount(b->season));
   else snprintf(tip,sizeof tip,"%d/6",ribbonCount(i==4?b->routes:b->games));
   text(126-6*(int)strlen(tip),y,tip,1,got?SUN:TEAL);
  }
  keysBar("Pin","Back");return;
 }
 header(tab>1?"EVOLUTION":memberName(slot));
 int width=(120-(pages-1)*2)/pages;
 for(int i=0;i<pages;i++)rect(4+i*(width+2),16,width,2,tab==i?SUN:DIM);
 char b[48];
 if(!tab){
  rect(8,50,34,2,DIM);rect(13,52,24,1,DIM);
  residentTint(p->species,25,50,tr.tick/8%2,1,p->flags&1);
  if(p->flags&1)twinkle(6,26,3,SUN);
  snprintf(b,sizeof b,"LV %d",lv);text(42,23,b,1,SUN);
  editionTag(126,20,p->species);
  if(raised(p))raisedStar(4,20);
  snprintf(b,sizeof b,"%u XP",(unsigned)p->xp);text(47,34,b,1,IVORY);
  int next=lifeNext(p);
  if(next)snprintf(b,sizeof b,"NEXT LV %d XP",next);
  else strcpy(b,raised(p)?"FULLY RAISED":"MAX LEVEL");
  text(47,45,b,1,TEAL);
  text(5,58,"EXP",1,0xfd28);
  rect(25,57,98,9,0x3a2b);rect(26,58,96,7,BG);rect(26,59,96,5,DIM);
  int px=96*lifeProgress(p)/lifeUnit(p);
  rect(26,59,px,5,0x247f);rect(26,59,px,2,0x673f);
  for(int x=38;x<122;x+=12)rect(x,59,1,5,BG);
  const char *labels[]={"FOOD","PLAY","REST"};
  for(int j=0;j<3;j++){
   int v=wellness(p,j),y=73+j*14;
   text(5,y,labels[j],1,IVORY);gauge(35,y+1,64,v,100,v<25?RED:TEAL);
   snprintf(b,sizeof b,"%d",v);text(123-6*(int)strlen(b),y,b,1,v<25?RED:IVORY);
  }
 }else if(tab==1){
  pr(23,SUN,raised(p)?"FULLY RAISED":"STAR / FINAL LV %d",RAISE_LEVEL);
  pr(35,TEAL,"%s / LV %d",fullyEvolved(p)?"FINAL":"EVOLVE",lv);
  pr(48,IVORY,"BOND %d / %u GAMES",p->bond,p->games);
  pr(60,IVORY,"%u STEPS",(unsigned)(p->steps>999999999?999999999:p->steps));
  rect(5,72,118,1,DIM);
  if(pages>4){
   unsigned age=book.tides-p->born;
   bool fit=wellness(p,0)>=25&&wellness(p,1)>=25&&wellness(p,2)>=25;
   pr(78,age>=30?TEAL:SUN,"GROWTH %u/30 MIN",age>30?30:age);
   pr(90,fit?TEAL:SUN,"EACH NEED 25+");
   pr(102,IVORY,"%d PATH%s / NEXT >",pages-4,pages==5?"":"S");
  }else if(raised(p)){
   pr(80,TEAL,"XP COMPLETE");pr(98,IVORY,"CARE STILL COUNTS");
  }else{
   int toStar=(RAISE_LEVEL-lv)*lifeUnit(p)-lifeProgress(p);
   pr(80,SUN,"%d XP TO STAR",toStar>0?toStar:0);
   pr(98,IVORY,"PLAY AND CARE");
  }
 }else{
  int id=growTo[p->species][tab-2];
  Rule r=growthRule[id];
  char why[24]={0};bool ready=canAdvance(p,id,why);
  residentTint(id,23,49,tr.tick/8%2,1,p->flags&1);
  text(43,24,species_name(id),1,SUN);
  int target=evolveLevel(r),remaining=(target-lv)*lifeUnit(p)-lifeProgress(p);
  snprintf(b,sizeof b,"LV %d / %d",lv,target);text(43,35,b,1,lv>=target?TEAL:IVORY);
  if(remaining>0)snprintf(b,sizeof b,"%d XP LEFT",remaining);else strcpy(b,"LEVEL MET");
  text(43,46,b,1,remaining>0?IVORY:TEAL);
  int y=58;
  if(r.bond){pr(y,p->bond>=r.bond?TEAL:IVORY,"BOND %d / %d",p->bond,r.bond);y+=11;}
  if(r.games){pr(y,p->games>=r.games?TEAL:IVORY,"GAMES %d / %d",p->games,r.games);y+=11;}
  if(r.steps){pr(y,p->steps>=r.steps||p->games>=10?TEAL:IVORY,"1K STEPS OR 10 GAMES");y+=11;}
  if(r.phase){
   bool ok=r.phase==3?book.tides%240>=210:(book.tides/30)%2==(unsigned)(r.phase-1);
   pr(y,ok?TEAL:IVORY,"%s",r.phase==1?"DAYTIME":r.phase==2?"NIGHTTIME":"FULL MOON");y+=11;
  }
  if(stoneRule(r)){
   stoneStatus(r,y+2);y+=24;
  }else if(r.price){
   pr(y,IVORY,"%s",inspectItem(id));y+=11;
   pr(y,book.coins>=evolutionPrice(r)?TEAL:IVORY,"COST %d C%s",evolutionPrice(r),extras.trail.log.stones?" + ORE":"");y+=11;
  }
  if(y==58){pr(64,TEAL,"%s",gardenName[nativeArea[id]]);pr(82,IVORY,"NO EXTRA CONDITION");}
  rect(4,100,120,12,DIM);pr(102,ready?TEAL:SUN,"%s",ready?"READY / EVOLUTION":why);
 }
 keysBar(tab==pages-3?"Ribbons":tab?"Next":"Goals","Back");
}
