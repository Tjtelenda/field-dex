#pragma once
// Each species has a stable fight profile. Tens = style (drift, dart,
// dive, surge), ones = power. The pattern order and timing vary per cast.
static const uint8_t shoalFight[FISH_COUNT]={
  1,12,22,13,24,35,  // river
 12,11,23,13,34,24,  // offshore
 32,13,11,23,34,35,  // rapids
  2,33,23,11,24, 5,  // ice
 12,11,23,35,14,15,  // harbor
  1,33,12, 3,24,35,  // pools
  2,22,33,34,14,25,  // vents
 11,12,33,24, 4,25,  // sea
 15,35,15,25,15,35,25,35
};
static int reelNext(int current){
 // Drift recovers often. Darts alternate short runs with a breather.
 // Divers stay down longer. Surge encounters push back against the line.
 static const uint8_t paths[4][6]={
  {REEL_REST,REEL_REST,REEL_DIVE,REEL_STEADY,REEL_STEADY,REEL_STEADY},
  {REEL_REST,REEL_DIVE,REEL_DIVE,REEL_BURST,REEL_DIVE,REEL_STEADY},
  {REEL_DIVE,REEL_DIVE,REEL_DIVE,REEL_REST,REEL_STEADY,REEL_STEADY},
  {REEL_BURST,REEL_BURST,REEL_DIVE,REEL_DIVE,REEL_REST,REEL_STEADY}
 };
 if(current==REEL_BURST)return REEL_DIVE;
 int next=paths[tr.fightStyle][dice(6)];
 if(next==current)next=current==REEL_STEADY?REEL_DIVE:REEL_STEADY;
 return next;
}
static void reelPhase(int phase){
 tr.fightPhase=phase;tr.fightNext=reelNext(phase);
 int span=tr.fightStyle==1?13:20;
 if(phase==REEL_DIVE&&tr.fightStyle==2)span+=10;
 tr.fightTicks=phase==REEL_BURST?10+dice(6):span+dice(10);
 // Keep a reachable overlap between adjacent targets. A short surge
 // raises tension without a button press, so give it room at the top.
 int mid=phase==REEL_BURST?56:phase==REEL_REST?45:phase==REEL_DIVE?52:49;
 int radius=24-2*tr.fightPower+capi(book.tools[2],0,3);
 tr.pullLow=mid-radius;tr.pullHigh=mid+radius;
}
static void fishingStart(void){
 bool great=progress.tier[FISH]==8;
 int z=great?dice(8):capi(progress.tier[FISH],0,7);
 tr.region=z;
 bool complete=true;
 for(int i=z*6;i<z*6+6;i++)if(!(book.net[i/8]&(1u<<(i%8))))complete=false;
 // New catches expand each pier. A fresh pier starts with 3 locals.
 // Great Lake rolls from all 8 habitats and all 56 catches immediately.
 bool rare=!dice(great?24:complete?32:96);
 int pool=great?6:capi(3+pierCount(z),3,6);
 int pick=dice(pool);
 if(!great&&!complete&&netKnown(z*6+pick)&&!dice(2)){
  int missing[6],n=0;
  for(int j=0;j<pool;j++)if(!netKnown(z*6+j))missing[n++]=j;
  if(n)pick=missing[dice(n)];
 }
 tr.catchId=rare?FISH_REGULAR+z:z*6+pick;
 tr.rarity=rare?6:tr.catchId%6;
 tr.fightStyle=shoalFight[tr.catchId]/10;tr.fightPower=shoalFight[tr.catchId]%10;
 tr.stage=0;tr.timer=30+dice(85);tr.tension=45;tr.progress=0;
 tr.goal=41+tr.fightPower*10+tr.rarity*3+(rare?30:0);
 tr.fightClean=100;tr.fightTime=tr.fightZone=0;
 reelPhase(REEL_STEADY);rollFish(tr.catchId);
}
static void castAction(void){
 if(!tr.stage){caption("EARLY REEL","Wait for the splash","Watch the float");finishTrip(false);}
 else if(tr.stage==1){tr.stage=2;tr.timer=tr.goal*2+110;tr.age=0;}
 else tr.tension+=18;
}
static void fishingTick(void){
 if(--tr.timer<=0){
  if(!tr.stage){tr.stage=1;tr.timer=26-2*tr.fightPower+book.tools[2]*2;return;}
  if(tr.stage==1)caption("MISSED BITE","Tap on the splash","Watch the float");
  else caption("GOT AWAY","Match the gold band","Watch for dives");
  finishTrip(false);return;
 }
 if(tr.stage!=2)return;
 tr.fightTime++;
 if(tr.tension<=100){
  switch(tr.fightPhase){
   case REEL_REST:tr.tension-=tr.fightTime%3==0;break;
   case REEL_BURST:tr.tension+=tr.fightTime%2||tr.fightPower>=4;break;
   case REEL_DIVE:tr.tension-=2+(tr.fightPower>3&&tr.fightTime%3==0);break;
   default:tr.tension-=1+(tr.fightPower>2&&tr.fightTime%4==0);break;
  }
 }
 if(tr.tension>100||tr.tension<=0){
  if(tr.tension>100)caption("LINE SNAPPED","Ease up on surges","Wait before reeling");
  else caption("SLACK LINE","Tap faster on dives","Reel in the slack");
  finishTrip(false);return;
 }
 if(tr.tension>=tr.pullLow&&tr.tension<=tr.pullHigh){tr.progress++;tr.fightZone++;}
 tr.fightClean=tr.fightZone*100/tr.fightTime;
 if(!--tr.fightTicks)reelPhase(tr.fightNext);
 if(tr.progress<tr.goal)return;
 int id=tr.catchId,species=shoalDex[id];
 int precision=tr.fightClean>=95?20:tr.fightClean>=85?10:tr.fightClean>=75?5:0;
 tr.score=teamScore(12+tr.rarity*8+tr.fightPower*4+precision+(id>=FISH_REGULAR?45:0));
 bool fresh=recordFish(id);
 rewards(FISH,10+tr.rarity*2+precision/5,1,species);tr.newFind=fresh;
 if(fresh)book.berry=capi(book.berry+1,0,99);
 finishTrip(true);
}
// A dual-typed catch enters both leaderboards. Never present the
// weight and length maxima as measurements from a single specimen.
static int nextRecordType(int current){
 for(int j=1;j<=18;j++){
  int type=(current+j)%18;
  for(int i=0;i<CATCH_CAPACITY&&catchRecords[i].species;i++){
   const uint8_t *r=record(catchRecords[i].species);
   if(type==r[3]||type==r[4])return type;
  }
 }
 return 0;
}
static void fishRecordsInput(bool confirm){
 if(!confirm){
  if(tr.stage==9)tr.cursor=nextRecordType(tr.cursor);
  else tr.cursor=(tr.cursor+1)%(tr.stage?7:11);
  return;
 }
 if(tr.stage){tr.cursor=tr.stage;tr.stage=0;}
 else if(tr.cursor>=1&&tr.cursor<=9){tr.stage=tr.cursor;tr.cursor=tr.stage==9?nextRecordType(-1):0;}
 else{tr.records=false;tr.cursor=0;}
}
