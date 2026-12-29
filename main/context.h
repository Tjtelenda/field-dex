#pragma once
// Keep the underlying app intact while reading its instructions.
static int ctxFrom,ctxRow,ctxHelp;
static bool ctxCanOpen(void){
 return (page==11&&areaRow()>=0)||page==READER||page==SETTINGS||(page==CARD&&cardPage<4)||
        (page==VOICE_LAB&&studio.state==VS_MENU);
}
static const char *ctxAction(void){
 if(ctxFrom==15)return tr.scene==CAMP?"Open activity":tr.scene==PAUSE?"Resume game":tr.scene==LIVE?"Pause game":"Go back";
 if(ctxFrom==11)return "Exit location";
 if(ctxFrom==CARD)return "Edit my name";
 if(ctxFrom==READER)return reader.mode==READ_PAGE?"Chapter list":"Back one level";
 if(ctxFrom==VOICE_LAB)return "Exit Voice Lab";
 return "Exit settings";
}
static void ctxOpen(void){ctxFrom=page;ctxRow=0;ctxHelp=-1;page=APP_MENU;}
static const InfoTopic *ctxTopic(void){
 if(ctxFrom==15){
  if(tr.mode==RETURN)return &infoApps[1];
  if(tr.mode==WALK)return &infoApps[4];
  return &infoPark[tr.mode];
 }
 return &infoApps[ctxFrom==CARD?3:ctxFrom==VOICE_LAB?HOME_VOICE:(ctxFrom==READER||ctxFrom==11)?2:5];
}
static bool ctxPin(void){return ctxFrom==11||(ctxFrom==READER&&reader.mode==READ_PAGE);}
static int ctxCount(void){
 if(ctxPin())return 5;
 if((ctxFrom==SETTINGS&&settingsFrom==HOME)||ctxFrom==VOICE_LAB||
    (ctxFrom==15&&tr.scene==CAMP&&tr.mode==RETURN))return 3;
 return 4;
}
static void ctxPaint(void){
 const InfoTopic *topic=ctxTopic();
 const char *name=ctxFrom==15&&tr.mode!=RETURN?sign[tr.mode]:topic->title;
 header(name);
 if(ctxHelp>=0){
  char count[18];snprintf(count,sizeof count,"HELP / %u",(unsigned)ctxHelp+1);
  text(-1,24,count,1,TEAL);
  rect(2,41,124,59,IVORY);
  const char *s=topic->cards[ctxHelp];
  for(int i=0;*s&&i<4;i++){
   int n=strcspn(s,"\n");char line[21];if(n>20)n=20;
   memcpy(line,s,n);line[n]=0;text(5,48+i*12,line,1,BG);s+=n;if(*s=='\n')s++;
  }
  keysBar(ctxHelp?"Prev":"Menu",ctxHelp<5&&topic->cards[ctxHelp+1]?"Next":"Menu");
  return;
 }
 const char *labels[]={ctxAction(),"How to play",soundRowLabel(),"Home","Home"};
 if(ctxPin())labels[3]=pinCurrent&&pinCurrent(ctxFrom,false)?"Remove pin":"Add to favorites";
 if(ctxFrom!=15)labels[1]="Instructions";
 for(int i=0;i<ctxCount();i++){
  rect(4,21+(ctxPin()?16:19)*i,120,14,i==ctxRow?SUN:DIM);
  text(9,24+(ctxPin()?16:19)*i,labels[i],1,i==ctxRow?BG:IVORY);
 }
 text(-1,105,"2R CLOSE",1,TEAL);keysBar("Next","Select");
}
static void ctxKey(int key){
 if(ctxHelp>=0){
  if(key==3)ctxHelp=-1;
  else if(key==1)ctxHelp--;
  else if(ctxHelp<5&&ctxTopic()->cards[ctxHelp+1])ctxHelp++;
  else ctxHelp=-1;
  return;
 }
 if(key==1){ctxRow=(ctxRow+1)%ctxCount();return;}
 if(key==2&&ctxRow==1){ctxHelp=0;return;}
 if(key==2&&ctxRow==2){soundNext();return;}
 page=ctxFrom;
 if(page==15)resetPad(now());
 if(key==3)return;
 if(ctxPin()&&ctxRow==3){if(pinCurrent)pinCurrent(page,true);return;}
 if(ctxRow==3||ctxRow==4){
  if(page==15){checkpoint();runningGame=false;campAt(GARDEN);}
  openIndex();return;
 }
 if(page==15){
  if(tr.scene==CAMP){
   if(tr.mode==LEGENDS){checkpoint();runningGame=false;legendFrom=15;cardPage=19;page=CARD;}
   else if(tr.mode==RETURN){checkpoint();runningGame=false;openIndex();}
   else inputResearch(true);
  }else if(tr.scene==PAUSE){tr.pauseSel=0;inputResearch(true);}
  else researchBack();
 }else if(page==11)page=0;
 else if(page==CARD)editName(false);
 else if(page==READER)readerPress(3);
 else if(page==VOICE_LAB)studioPress(3);
 else settingsPress(3);
}
static void setupContext(void){optionsDraw=ctxPaint;optionsPress=ctxKey;optionsAllowed=ctxCanOpen;optionsOpen=ctxOpen;}
