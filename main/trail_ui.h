#pragma once
// Local cards consume no radio time. The result is already saved before
// showing this scene, and can be reopened with both radios off.
static bool wlLocalPanel(void){
 return walkPanel.stage==WL_ROUTES||walkPanel.stage==WL_REPORT;
}
static void trailPostcard(int z,int tick,int species,bool egg,bool shiny){
 vista(z,tick);
 rect(0,51,128,4,terrain[z][4]);rect(0,54,128,2,terrain[z][5]);
 for(int i=0;i<9;i++)rect((132+16*i-(tick%132))%132,52,4,1,terrain[z][6]);
 runTrainer(38,50,tick/3,false);
 if(egg)eggSprite(78,50,1,tick);
 else{
  fieldFront(species,78,50-waveTri(tick/3,2),36,31,false);
  if(shiny)twinkle(97,27,1+waveTri(tick/3,2),SUN);
 }
}
static void trailMenuDraw(int t){
 int k=trailChoice;const TrailReport *r=&extras.trail.log.report;
 if(k==TRAIL_REPORT||k==TRAIL_EXIT){
  header(k==TRAIL_REPORT?"LAST REPORT":"WALK SYNC");
  if(k==TRAIL_REPORT){
   trailPostcard(trailScene[r->route],t,r->species,r->eggTrip,r->shiny);
   prizePaper(55,0x97f3);pr(58,PAPER_INK,"%s",trailName[r->route]);
   pr(76,PAPER_INK,"%u STEP%s",(unsigned)r->steps,r->steps==1?"":"S");pr(94,PAPER_SEA,"REVIEW TRIP");
  }else{
   campOak(64,65);pr(77,SUN,"LEAVE WALK SYNC");pr(94,TEAL,"NO CHANGES");
  }
  keysBar("Next",k==TRAIL_REPORT?"Open":"Exit");return;
 }
 const WlEntry *it=&walkPanel.roster[0];
 for(unsigned i=0;i<walkPanel.count;i++)if(walkPanel.roster[i].id==walkPanel.preferred)it=&walkPanel.roster[i];
 header(trailName[k]);
 trailPostcard(trailScene[k],t,it->species,it->egg,it->shiny);
 leagueEmblem(6,19,k,extras.trail.log.visits[k]>0);
 int n=extras.trail.log.meters[k];
 prizePaper(55,0x97f3);
 pr(58,PAPER_INK,"%d/6 %s",k+1,!walkPanel.training?"NEXT TRIP":k==trailCurrent()?"BANK OR SWAP":"SWAP ROUTE");
 pr(72,PAPER_INK,"%u / %u STEPS",n,trailGoal[k]);
 gauge(11,82,106,n,trailGoal[k],TEAL);
 pr(90,PAPER_SEA,"%s",trailGift[k]);
 pr(102,PAPER_INK,"%s / %s",types[trailTypes[k][0]],types[trailTypes[k][1]]);
 keysBar("Next","Sync");
}
static void trailReportDraw(int t){
 TrailReport *r=&extras.trail.log.report;
 header(trailName[r->route]);
 if(!walkPanel.reportPage){
  trailPostcard(trailScene[r->route],t,r->species,r->eggTrip,r->shiny);
  if(r->clears)twinkle(110,24,1+waveTri(t/3,3),SUN);
  prizePaper(55,r->clears?SUN:0x97f3);
  pr(58,PAPER_INK,"%s",r->eggTrip?"FIELD EGG":species_name(r->species));
  pr(72,PAPER_INK,"%u STEP%s",(unsigned)r->steps,r->steps==1?"":"S");
  if(r->eggTrip)pr(84,PAPER_INK,"+%u HEAT",r->heat);
  else pr(84,PAPER_INK,"+%u XP  +%u BOND",(unsigned)r->xp,r->bond);
  if(r->clears)pr(99,PAPER_SEA,r->perks?"ROUTE BONUS":"TRAIL COMPLETE");
  else pr(99,PAPER_SEA,"%d STEPS TO GO",trailGoal[r->route]-extras.trail.log.meters[r->route]);
 }else{
  const char *line="";
  bool guest=r->guest&&r->guest<=1025;
  int tick=t%100;
  if(guest)fieldFront(r->guest,64,51-waveTri(t/2,2),55,31,false);
  else if(r->egg)eggSprite(64,51,2,t);
  else{
   orb(64,35,15,0x52ad);orb(64,35,13,SUN);orb(64,35,11,BG);
   leagueEmblem(57,28,r->route,r->clears);
  }
  for(int j=0;j<4;j++)twinkle(29+66*(j&1),24+20*(j>>1),waveTri(tick/2+j,3),SUN);
  switch(r->route){
   case 0:line=r->berry?"FRUIT BASKET":"FULL / SOLD";break;
   case 1:line=r->egg?"PEARL + WATER EGG":"PEARL / EGG SOLD";break;
   case 2:line=r->ore?"ORE / -50 EVO COST":"ORE SOLD";break;
   case 3:line=r->shards<3?"RELIC FRAGMENT":r->uses?"+1 INCUBATOR USE":"RELIC SOLD";break;
   case 4:line=r->candy?"RARE CANDY":"CANDY SOLD";break;
   case 5:line=guest?"ISLAND GUEST":"FULL / BONUS COINS";break;
  }
  prizePaper(55,SUN);
  pr(58,PAPER_INK,"%s",r->clears?line:"STEPS BANKED");
  if(guest)pr(72,PAPER_INK,"%s TO PC",species_name(r->guest));
  else if(r->egg)pr(72,PAPER_INK,"CHECK HATCH LAB");
  else if(r->berry)pr(72,PAPER_INK,"+%u FRUIT",r->berry);
  else if(r->candy)pr(72,PAPER_INK,"+%u CANDY",r->candy);
  else if(r->shards)pr(72,PAPER_INK,"%u / 3 SHARDS",r->shards);
  else if(r->ore)pr(72,PAPER_INK,"AUTO ON PAID EVO");
  else pr(72,PAPER_INK,"%u / %u",extras.trail.log.meters[r->route],trailGoal[r->route]);
  pr(85,PAPER_SEA,"+%u COINS",(unsigned)r->coins);
  if(ribbonCount(r->ribbons)){
   int i=0,n=(t/18)%ribbonCount(r->ribbons);
   while(i<6&&(!(r->ribbons&(1u<<i))||n-->0))i++;
   if(i<6)pr(99,PAPER_RED,"%s RIBBON",ribbonName[i]);
  }else pr(99,PAPER_SEA,r->perks?"TRAVEL BONUS X%u":"RETURN SAVED",r->perks);
 }
 keysBar(walkPanel.reportPage?"Stats":"Finds","Done");
}
