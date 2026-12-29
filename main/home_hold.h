#pragma once
// Keep the walk radio polling. Never let a two-key press or its trailing
// release count as an acknowledgement or a cancellation.
static bool homeWalkMask(bool l,bool r){
 static bool suppress;
 if(l&&r)suppress=true;
 if(!l&&!r)suppress=false;
 return suppress;
}
static bool bothKeys(void){return left_key()&&button();}
static bool homeHold(void){
 const uint32_t start=now();
 bool done=false;
 uint32_t painted=start-40;
 while(bothKeys()){
  uint32_t t=now(),elapsed=t-start;
  if(elapsed>=PAD_BACK_MS)done=true;
  if(done||(elapsed>=100&&t-painted>=40)){
   footer(done?"HOME / RELEASE":"L + R / HOLD HOME");
   rect(0,126,128,2,BG);
   rect(0,126,done?128:elapsed*128/PAD_BACK_MS,2,TEAL);
   flush();painted=t;
  }
  if(done)break;
  WAIT(8);
 }
 // Also swallow a short, cancelled overlap, including staggered releases.
 do{
  while(button()||left_key())WAIT(8);
  WAIT(24);
 }while(button()||left_key());
 return done;
}
static void finishHomeHold(bool done){
 if(page==15||(page==APP_MENU&&runningGame)){
  if(done){
   checkpoint();campAt(GARDEN);runningGame=false;
  }
  resetPad(now());
 }
 if(done){
  fromLegend=false;if(dropTakes)dropTakes();
  if(storyHome)storyHome();
  if(prefDirty){pending=true;prefDirty=false;checkpoint();}
  homeIcon=number;openIndex();loggedCount=indexed(1);masterCount=indexed(3);
 }else if(page==8)page=powerFrom;
 standby=false;
 notify=storageFault?"SAVE FAILED":NULL;
}
