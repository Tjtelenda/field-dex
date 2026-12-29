#pragma once
// The same pier and waterline frame the cast, fight and landed fish.
static void pierScene(int end){
 int t=tr.tick;
 const uint16_t *p=terrain[tr.region];
 for(int j=16;j<52;j+=2)rect(0,j,128,2,blend565(p[0],p[1],(j-16)*8/9));
 orb(95,34,11,p[5]);
 for(int i=0;i<4;i++)rect(84,35+i*3,23,1,blend565(p[0],p[1],15+i*3));
 for(int x=0;x<128;x+=2){
  int h=(waveTri(x+tr.region*5,28)+waveTri(x,9))/3;
  rect(x,51-h,2,h,p[2]);int a=waveTri(x+16,45)/7;
  rect(x,52-a,2,a,p[3]);
 }
 for(int y=52;y<end;y++){
  int c=blend565(0x25f7,0x08ec,(y-52)*32/(end-52));
  rect(0,y,128,1,blend565(c,p[3],6));
 }
 // Location silhouettes stay behind the line. Great Lake reflects the
 // selected shoal while the lighthouse identifies a mixed cast.
 int z=progress.tier[FISH];
 if(z==8){
  rect(107,34,8,18,IVORY);rect(107,39,8,4,RED);rect(105,32,12,4,BG);
  rect(108,29,6,4,SUN);rect(106,27,10,2,RED);
  for(int i=0;i<6;i++)rect(107-i*6,30+i/2,4,1,blend565(IVORY,p[1],4*i));
 }else if(z==0||z==2){
  for(int i=0;i<7;i++){int x=34+i*13,h=(i*13%17)+4;
   rect(x,51-h,2,h,p[4]);
   if(!z)orb(x,51-h,4,p[4]);else rect(x-2,51-h,6,h,p[4]);
  }
  if(z==2)for(int i=0;i<17;i++)rect(53+i%6,39+(i*7+t)%13,1,2,IVORY);
 }else if(z==1||z==7){
  int x=(t/4)%148-10;
  rect(x,47,17,3,p[4]);rect(x+7,32,1,16,BG);
  for(int j=0;j<10;j++)rect(x+8,34+j,1+j/2,1,IVORY);
  if(z==7)for(int i=0;i<9;i++)twinkle(18+i*11,22+i*17%16,waveTri(t/6+i,2),IVORY);
 }else if(z==3){
  for(int i=0;i<11;i++)rect(16+(i*23+t/4)%110,18+(i*13+t/2)%29,2,2,IVORY);
  for(int i=0;i<12;i++)rect(50+i*2,50-waveTri(i,6)*2,2,2+waveTri(i,6)*2,0xbfff);
 }else if(z==4){
  for(int i=0;i<8;i++){int x=32+12*i,h=7+i*11%19;
   rect(x,51-h,10,h,p[4]);rect(x+2,51-h,1,3,p[5]);
   for(int k=4;k<h;k+=5)rect(x+3,51-h+k,5,1,(i+k)%2?SUN:p[5]);
  }
 }else if(z==5){
  orb(91,31,10,p[1]);
  for(int j=0;j<9;j++)rect(43+j*9,46+waveTri(t/5+j*5,8),2,2,0xe7ec);
 }else if(z==6){
  for(int j=0;j<12;j++){int h=(j*7+t)%23;
   rect(64+(j%3-1)*(h+1),50-h,2,2,h<14?RED:SUN);
  }
 }
 rect(0,51,128,1,p[5]);
 for(int i=0;i<28;i++){
  int x=128-(i*21+t/(i%3+2))%143,y=53+i*7%(end-53);
  rect(x,y,4+i%10,1,i%4?0x33f1:TEAL);
 }
 for(int i=0;i<5;i++)rect(87+waveTri(i*7+t/3,11),53+2*i,15-i*2,1,p[5]);
 // Weathered plank tops, iron nails, tied posts, disturbed reflections.
 for(int x=3;x<=36;x+=31){
  rect(x,60,7,23,BG);rect(x+1,61,4,21,0xa36b);rect(x+1,60,5,2,0xf609);
  rect(x,76,7,2,IVORY);rect(x-2,82,13,1,TEAL);
  for(int j=0;j<3;j++)rect(x-1+waveTri(t/4+j,2),84+j*2,5,1,0x21ad);
 }
 rect(0,66,46,9,BG);
 for(int i=0;i<5;i++){
  int x=i*9;rect(x,67,8,6,0xa329);rect(x,67,8,3,0xe54b);
  rect(x,67,8,1,0xff30);rect(x+2,71,4,1,0x7166);rect(x+1,68,1,1,BG);
 }
}
static void pierLine(int x0,int y0,int x1,int y1,int sag){
 int n=x1-x0;if(n<1)return;
 int prev=y0;
 for(int j=1;j<=n;j++){
  int y=y0+(y1-y0)*j/n+sag*4*j*(n-j)/(n*n);
  rect(x0+j,y<prev?y:prev,1,1+abs(y-prev),IVORY);prev=y;
 }
}
static void pierWake(int x,int y,int t,int power){
 for(int i=0;i<2;i++){
  int r=(t/2+i*8)%16;
  rect(x-r,y+r/6,r/2+2,1,TEAL);rect(x+r/2,y+r/6,r/2+2,1,TEAL);
 }
 for(int j=0;j<power;j++){
  int f=(t+7*j)%14;
  rect(x+(j%2?1:-1)*(f+3),y-f*(14-f)/4,2,2,j%2?IVORY:TEAL);
 }
}
// Native side frames face the rod. At 19 px for a trainer of
// ~1.5 m, a metre occupies 13 px. Compress extremes for a readable silhouette.
static void pierCatch(int x,int y,int pose,bool landing){
 int id=shoalDex[tr.catchId],t=tr.tick;
 if(!runner_start[id]||!frame_start[id])return;
 const uint8_t *palette=frames_data+frame_start[id]-1;
 const uint8_t *p=runner_pixels+runner_start[id]-1;
 const uint8_t *frame=p+8+word(p+2*((t/(landing?6:3))&3));
 int w=frame[0],h=frame[1],edge=w>h?w:h;
 int span=capi((int)(fishMM/77u),12,40);
 int width=(w*span+edge/2)/edge,height=(h*span+edge/2)/edge;
 int left=x-width/2,top=y-height/2;
 int tipX=pose?37:38,tipY=pose?46:57;
 pierLine(tipX,tipY,left+width/4,y,landing?4:capi(6-tr.tension/15,0,6));
 // Keep blue fins legible against the water with a one-pixel dark keyline.
 uint8_t last[40]={0};
 for(int j=0;j<height;j++){
  bool prior=false;
  for(int i=0;i<width;i++){
  int src=((j*2+1)*h/(height*2))*w+(i*2+1)*w/(width*2);
  int packed=frame[2+src/2],ix=src&1?packed&15:packed>>4;
  if(ix){
   if(!last[i])rect(left+i,top+j-1,1,1,BG);
   if(!prior)rect(left+i-1,top+j,1,1,BG);
   rect(left+i,top+j,1,1,word(palette+2*ix-2));
  }else if(prior||last[i])rect(left+i,top+j,1,1,BG);
  prior=ix!=0;last[i]=ix;
  }
  if(prior)rect(left+width,top+j,1,1,BG);
 }
 for(int i=0;i<width;i++)if(last[i])rect(left+i,top+height,1,1,BG);
 if(tr.rarity>=6){
  twinkle(left-3,top+4,waveTri(t/3,3),SUN);
  twinkle(left+width+3,top+height-3,waveTri(3+t/3,3),SUN);
 }
}
static void pierLanding(void){
 pierScene(92);
 redSprite(redFish1,10,35);
 int lift=capi(tr.age,0,12);
 int x=91-lift,y=67-lift+waveTri(tr.tick/4,3);
 pierWake(x,82,tr.tick,lift<12?4:0);
 pierCatch(x,y,1,true);
}
static void pierDraw(void){
 int t=tr.tick;
 pierScene(115);
 rect(0,0,128,16,BG);
 if(tr.stage<2){
  bool bite=tr.stage==1;
  int frame=bite?1:3-capi(tr.age/3,0,3);
  static const uint8_t *const cast[]={redFish0,redFish1,redFish2,redFish3};
  redSprite(cast[frame],10,35);
  if(frame<2){
   int u=bite?10:capi(tr.age-6,0,10);
   int x=38+5*u,y=46+u*3-4*u*(10-u)/5+waveTri(t/3,3)+(bite?4:0);
   pierLine(frame?37:38,frame?46:57,x,y,u/2);
   if(u==10)pierWake(x,80,t,bite?6:t<25?3:0);
   orb(x,y,4,BG);orb(x,y,3,IVORY);rect(x-3,y-2,7,3,RED);rect(x,y-6,1,4,SUN);
  }
  if(bite){
   orb(58,34,11,BG);orb(58,34,10,RED);
   rect(56,27,4,9,IVORY);rect(56,38,4,3,IVORY);
   rect(5,104,capi(tr.timer*118/(26-2*tr.fightPower+2*book.tools[2]),0,118),4,SUN);
  }
  pr(4,bite?SUN:IVORY,"%s",bite?"BITE / TAP NOW":tr.age<16?"CASTING":"WAIT FOR BITE");
  if(!bite){rect(0,100,128,15,BG);pr(103,TEAL,"%s",piers[progress.tier[FISH]]);}
  keysBar("Pause",bite?"Hook":"Wait");return;
 }
 int pose=(tr.tension>=67||(t/5)%2);
 redSprite(pose?redFish1:redFish0,10,35);
 int goal=tr.goal>0?tr.goal:1;
 int x=94-24*tr.progress/goal+waveTri(t,7);
 int y=tr.fightPhase==REEL_DIVE?73:tr.fightPhase==REEL_BURST?55:63;
 y+=waveTri(t,6)-3;
 pierWake(x,82,t,tr.fightPhase==REEL_REST?1:5);
 pierCatch(x,y,pose,false);
 int phase=tr.fightTicks<=8?tr.fightNext:tr.fightPhase;
 const char *hint=phase==REEL_DIVE?"TAP FAST":phase==REEL_REST?"GO SLOW":phase==REEL_BURST?"WAIT":"STEADY";
 pr(4,phase==REEL_BURST?RED:IVORY,"%s%s",tr.fightTicks<=8?"NEXT / ":"",hint);
 rect(10,17,109,11,BG);
 rect(13,20,101,5,DIM);rect(13+tr.pullLow,20,tr.pullHigh-tr.pullLow+1,5,SUN);
 rect(12+capi(tr.tension,0,100),18,3,9,RED);
 rect(0,94,128,20,BG);pr(96,IVORY,"%.19s",quizName(shoalDex[tr.catchId]));
 gauge(9,106,110,tr.progress,goal,TEAL);
 keysBar("Pause",tr.fightPhase==REEL_BURST?"Wait":"Reel");
}
static void catchJournal(int i);
static void catchMeasure(int y,const char *label,uint32_t value,bool mass,int color);
static void fishRecordsDraw(void){
 if(tr.stage==9){
  header("TYPE RECORDS");
  CatchRecord high={0},heavy={0};
  for(int i=0;i<CATCH_CAPACITY&&catchRecords[i].species;i++){
   CatchRecord c=catchRecords[i];
   const uint8_t *r=record(c.species);
   if(r[3]!=tr.cursor&&r[4]!=tr.cursor)continue;
   if(c.mm>high.mm)high=c;
   if(c.grams>heavy.grams)heavy=c;
  }
  if(high.mm){
   rect(4,20,120,13,SUN);pr(23,BG,"%s",types[tr.cursor]);
   pr(40,IVORY,"%.16s",species_name(high.species));catchMeasure(52,"LONGEST",high.mm,false,SUN);
   rect(6,67,116,1,DIM);
   pr(76,IVORY,"%.16s",species_name(heavy.species));catchMeasure(88,"HEAVIEST",heavy.grams,true,SUN);
   pr(104,TEAL,"TYPES LANDED");
  }else pr(56,SUN,"LAND A CATCH FIRST");
  keysBar(high.mm?"Type":"-","Back");return;
 }
 if(tr.stage){
  int z=tr.stage-1;catchJournal(1+pierSlot(z,tr.cursor));
  rect(0,100,128,15,BG);pr(103,TEAL,"%s %d/7",piers[z],tr.cursor+1);
  keysBar("Next","Back");return;
 }
 if(!tr.cursor){catchJournal(0);keysBar("Piers","Back");return;}
 header("RECORD BOOK");
 for(int k=-2;k<=2;k++){
  int i=(tr.cursor-1+k+10)%10,y=19+(k+2)*15;
  rect(4,y,120,14,k?DIM:SUN);
  if(i<8){
   text(8,y+3,piers[i],1,k?IVORY:BG);
   char b[16];snprintf(b,sizeof b,"%d/7",pierCount(i));text(100,y+3,b,1,k?TEAL:BG);
  }else pr(y+3,k?IVORY:BG,"%s",i==8?"TYPE RECORDS":"BACK TO TIDE LINE");
 }
 pr(102,TEAL,"%d/%d SPECIES",pierCount(8),FISH_COUNT);
 keysBar("Next",tr.cursor==10?"Back":"Open");
}
// Two visible gates. A locked card names the prerequisite course;
// an active card describes the next unlock or final mastery.
static void outdoorLevels(int mode,int idx,bool open){
 int k=open?idx:idx-1,last=outdoorChoiceCount(mode)-1;
 if((mode!=RUN&&mode!=SAFARI&&mode!=FISH)||(unsigned)k>=9||k>last)return;
 int q=outdoorQuota(mode,k),n=progress.clears[mode][k];
 if(!open)pr(62,SUN,"FROM %s",outdoorLabel(mode,k));
 else if(k==last)pr(62,SUN,"%s",outdoorMastered(mode)?"MASTERED":"MASTERY GOAL");
 else if(outdoorOpen(mode,k+1))pr(62,TEAL,"NEXT LEVEL OPEN");
 else pr(62,SUN,"NEXT %s",outdoorLabel(mode,k+1));
 pr(75,IVORY,"%s %d / %d",mode==FISH?"LANDED":mode==SAFARI?"PHOTOS":"CLEARS",n,q);
 gauge(9,86,110,n,q,TEAL);
 if(mode==RUN)pr(98,TEAL,"BEST %u / %d SEC",progress.seconds[k],outdoorTimeGoal(k));
 else if(mode==FISH)pr(98,TEAL,"SPECIES %d / %d",pierCount(8),k==last?pierGoal[k]:pierGoal[k+1]);
 else pr(98,TEAL,"%d STEPS / %d SHOT%s",16-k*2+book.tools[3]*2,k==3?1:k?2:3,k==3?"":"S");
}
