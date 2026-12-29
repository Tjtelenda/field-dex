#pragma once
// Only the practice state changes. The regular keyboard is borrowed for one event at a time.
enum {TRY_NONE,TRY_OFFER,TRY_ACTIVE,TRY_DONE,TRY_MISS};
static struct {int state,choice,row,col,step;char buf[19];uint32_t start,jump;bool jumping;} trial;
static uint32_t trialClock;
static bool launchPractice;
static bool cartLesson(void){return !info.park&&info.app==HOME_GB;}
static int trialMode(void){return info.park?info.mode:-1;}
static bool trialHere(void){
 if(!info.park)return (!info.app&&info.leaf==1)||(cartLesson()&&info.leaf==0);
 switch(info.mode){
 case SAFARI:return info.leaf==1;
 case RUN:case FISH:case PROF:case DETECT:case BLITZ:case GARDEN:return info.leaf==0;
 default:return false;
 }
}
static void trialFinish(void){
 trial.state=TRY_NONE;
 if(infoMore())info.leaf++;else info.leaf=-1;
}
static void trialSubmit(const char *s){
 if(!s)trialFinish();
 else if(!strcmp(s,"HI"))trial.state=TRY_DONE;
 else trial.state=TRY_MISS;
}
static void trialKeyboard(int key){
 int r=rowKey,c=letterKey;char saved[sizeof draft];memcpy(saved,draft,sizeof draft);
 void (*end)(const char *)=finishName;
 rowKey=trial.row;letterKey=trial.col;finishName=trialSubmit;memcpy(draft,trial.buf,sizeof draft);
 if(key)typeName(key);
 else{
  drawName();rect(0,4,103,11,BG);text(5,6,"TYPE HI",1,IVORY);
  if(!*draft){rect(0,20,128,13,BG);text(-1,22,"CHOOSE H THEN I",1,SUN);}
  rect(45,90,37,12,rowKey==5?SUN:BG);text(52,93,"SEND",1,rowKey==5?BG:IVORY);
  rect(0,104,128,10,BG);text(-1,105,"2R SKIP / LOCAL",1,TEAL);
 }
 trial.row=rowKey;trial.col=letterKey;memcpy(trial.buf,draft,sizeof draft);
 memcpy(draft,saved,sizeof draft);rowKey=r;letterKey=c;finishName=end;
}
static bool trialTimed(void){
 int m=trialMode();
 return page==INFO_TOUR&&trial.state==TRY_ACTIVE&&(m==RUN||m==FISH||(m==SAFARI&&trial.step));
}
static int trialScan(void){int p=(trialClock-trial.start)%2400;return (p<1200?p:2400-p)/12;}
static void trialStart(void){
 if(cartLesson())launchPractice=true;
 trial=(typeof(trial)){.state=TRY_ACTIVE,.col=-1,.start=trialClock};
}
static void trialKey(int k){
 if(k==3){trialFinish();return;}
 if(trial.state==TRY_DONE){if(k==1)trialStart();else trialFinish();return;}
 if(trial.state!=TRY_ACTIVE){if(k==1)trialFinish();else trialStart();return;}
 int m=trialMode();uint32_t elapsed=trialClock-trial.start;
 if(m<0){trialKeyboard(k);return;}
 if(m==RUN||m==FISH){
  if(k==1){trialFinish();return;}
  if(m==RUN){if(!trial.jumping&&elapsed<=1950){trial.jumping=true;trial.jump=trialClock;}return;}
  if(!trial.step){if(elapsed%3000<1400)trial.state=TRY_MISS;else trial.step=1;}
  else if(++trial.step==4)trial.state=TRY_DONE;
  return;
 }
 if(m==SAFARI){
  if(trial.step){if(k==1)trialFinish();else trial.state=abs(trialScan()-50)<=13?TRY_DONE:TRY_MISS;}
  else if(k==1)trial.choice^=1;
  else if(trial.choice){trial.step=1;trial.start=trialClock;}
  return;
 }
 if(k==1){trial.choice=(trial.choice+1)%3;return;}
 int answer=m==PROF?2:m==DETECT?0:1;
 trial.state=trial.choice==answer?TRY_DONE:TRY_MISS;
}
static void trialPaint(void){
 int m=trialMode();
 if(cartLesson()){
  header(trial.state==TRY_DONE?"WELL DONE!":"VICTORY ROAD");
  if(trial.state==TRY_DONE){pr(40,SUN,"YOU WALKED AND");pr(55,SUN,"OPENED START!");pr(85,TEAL,"READY TO EXPLORE");keysBar("Again","Next");}
  else{
   pr(30,SUN,"%s",trial.state==TRY_MISS?"CHECK CARTRIDGE":"PRACTICE ONLY");
   pr(48,IVORY,"L TO FACE RIGHT");pr(61,IVORY,"HOLD R TO WALK");pr(79,IVORY,"HOLD L FOR START");pr(96,TEAL,"NO SAVE CHANGES");keysBar("Skip","Try");
  }
  return;
 }
 const char *task=m<0?"Type HI and Send":m==RUN?"Jump the rock":m==FISH?"Land a fish":m==SAFARI?"Find the target":m==GARDEN?"Help a hungry pal":m==DETECT?"Name the shadow":m==BLITZ?"Pick an attack":"Answer one question";
 uint32_t dt=trialClock-trial.start;
 if(m==RUN&&trial.state==TRY_ACTIVE){
  uint32_t at=trial.jump-trial.start;
  if(dt>=2150&&(!trial.jumping||at>1950||at<1450))trial.state=TRY_MISS;
  else if(dt>=2650)trial.state=TRY_DONE;
  else if(trial.jumping&&trialClock-trial.jump>=1000)trial.jumping=false;
 }
 if(trial.state!=TRY_ACTIVE){
  bool done=trial.state==TRY_DONE,miss=trial.state==TRY_MISS;
  header(done?"NICE WORK":miss?"TRY AGAIN":"TRY IT");
  fieldFront(m==FISH?129:m==BLITZ?4:m==PROF&&done?26:25,64,65,47,43,false);
  text(-1,75,done?(m<0?"HI RECEIVED":"COMPLETE"):task,1,SUN);
  text(-1,94,miss?(m==RUN?"JUMP IN GOLD":m==FISH?"WAIT FOR BITE":m==SAFARI?"AIM FOR CENTER":"GIVE IT ANOTHER GO"):done?"BACK TO THE TOUR":"PRACTICE ONLY",1,TEAL);
  keysBar(done?"Again":"Skip",done?"Next":miss?"Retry":"Try");return;
 }
 if(m<0){trialKeyboard(0);return;}
 header("PRACTICE");
 if(m==RUN){
  int x=114-(int)dt/25;
  rect(0,80,128,5,TEAL);rect(36,80,21,5,SUN);
  int u=trial.jumping?(trialClock-trial.jump)/10:0;
  runActor(25,28,79-u*(100-u)/80,dt/100,false);
  rect(x-5,70,11,10,DIM);rect(x-3,68,7,3,IVORY);
  text(-1,95,trial.jumping?"JUMP":dt>=1450&&dt<=1950?"JUMP NOW":"ROCK TO GOLD",1,SUN);
  keysBar("Skip","Jump");return;
 }
 if(m==FISH){
  bool bite=dt%3000>=1400;
  rect(0,55,128,25,0x19f0);encounter(129,64,73-waveTri(dt/80,4),dt/80,1);
  text(-1,29,trial.step?"REEL IN":bite?"BITE":"WAIT",2,SUN);
  for(int i=0;i<3;i++)rect(32+i*22,93,18,5,trial.step>i+1?SUN:DIM);
  keysBar("Skip",trial.step?"Reel":"Hook");return;
 }
 if(m==SAFARI){
  encounter(25,89,65,0,1);text(15,46,trial.choice?"EAST":"NORTH",1,SUN);
  if(trial.step){rect(14,84,101,7,DIM);rect(51,84,27,7,SUN);rect(13+trialScan(),80,3,15,IVORY);}
  else text(-1,85,"TURN EAST AND STEP",1,TEAL);
  keysBar(trial.step?"Skip":"Turn",trial.step?"Shoot":"Step");return;
 }
 const char *opts[3]={"Pikachu","Eevee","Meowth"};
 const char *q="WHO IS THIS?";
 if(m==DETECT){rect(32,18,64,36,TEAL);shadowActor(25,64,51,0);}
 else{
  fieldFront(m==BLITZ?4:25,64,51,38,32,false);
  if(m==GARDEN){q="I AM HUNGRY";opts[0]="Rest";opts[1]="Feed";opts[2]="Play";}
  if(m==BLITZ){q="STRONG VS FIRE?";opts[0]="Grass";opts[1]="Water";opts[2]="Ice";}
  if(m==PROF){q="PIKACHU EVOLVES TO";opts[0]="Pichu";opts[1]="Eevee";opts[2]="Raichu";}
 }
 text(-1,55,q,1,TEAL);
 for(int i=0;i<3;i++){int y=69+i*15;if(i==trial.choice)rect(7,y-2,114,12,SUN);text(-1,y,opts[i],1,i==trial.choice?BG:IVORY);}
 keysBar("Next","Pick");
}
