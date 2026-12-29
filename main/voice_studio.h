#pragma once
#include "personal_voice.h"
enum {VS_MENU,VS_PICK,VS_NUMBER,VS_RECORD,VS_CONFIRM,VS_DONE,VS_DELETE,VS_SAVED,VS_METER,VS_GUIDED};
static struct {
 int from,id,action,state,n,digit[4],place,peak;
 bool guided;
 const char *status;
 print_t takes[3];
} studio;
static void studioCancel(void){
 memset(studio.takes,0,sizeof studio.takes);studio.n=0;studio.status=NULL;studio.state=VS_MENU;studio.guided=false;
}
static void studioOpen(int from){
 studioCancel();studio.from=from;studio.action=0;studio.id=number;page=VOICE_LAB;
}
static void studioSkip(int step,bool learned){
 for(int i=0;i<1025;i++){
  studio.id=(studio.id-1+1025+step)%1025+1;
  if(vlKnown(studio.id)==learned)return;
 }
}
static void studioPress(int key){
 bool yes=key==2;
 studio.status=NULL;
 if(key==3){
  if(studio.state==VS_MENU)page=studio.from;
  studioCancel();return;
 }
 switch(studio.state){
 case VS_MENU:
  if(!yes){studio.action=(studio.action+1)%7;return;}
  if(studio.action==6){page=studio.from;return;}
  if(!vlReady&&studio.action!=5){studio.status="STORAGE OFFLINE";return;}
  switch(studio.action){
   case 0:studio.state=VS_RECORD;break;
   case 1:studio.state=VS_PICK;break;
   case 2:memset(studio.digit,0,sizeof studio.digit);studio.place=0;studio.state=VS_NUMBER;break;
   case 3:if(vlTotal==1025){studio.status="ALL NAMES TRAINED";return;}
    studio.id=1025;studioSkip(1,false);studio.state=VS_GUIDED;break;
   case 4:if(!vlTotal){studio.status="NO SAVED NAMES";return;}
    if(!vlKnown(studio.id))studioSkip(1,true);
    studio.state=VS_SAVED;break;
   case 5:studio.peak=0;studio.state=VS_METER;break;
  }break;
 case VS_PICK:case VS_GUIDED:case VS_SAVED:
  if(yes){studio.guided=studio.state==VS_GUIDED;studio.state=studio.state==VS_SAVED?VS_DELETE:VS_RECORD;}
  else if(studio.state==VS_PICK)studio.id=studio.id%1025+1;
  else studioSkip(1,studio.state==VS_SAVED);
  break;
 case VS_NUMBER:
  if(!yes)studio.digit[studio.place]=(studio.digit[studio.place]+1)%10;
  else if(++studio.place==4){
   int id=0;for(int i=0;i<4;i++)id=id*10+studio.digit[i];
   studio.place=0;
   if(id<1||id>1025)studio.status="USE 0001 TO 1025";
   else{studio.id=id;studio.state=VS_RECORD;}
  }break;
 case VS_CONFIRM:
  if(!yes){memset(studio.takes,0,sizeof studio.takes);studio.n=0;studio.state=VS_RECORD;return;}
  if(storageFault||!vlSave(studio.id,studio.takes)){studioCancel();studio.status="SAVE FAILED";return;}
  memset(studio.takes,0,sizeof studio.takes);studio.n=0;studio.state=VS_DONE;break;
 case VS_DONE:
  if(yes&&vlTotal<1025){studioSkip(1,false);studio.guided=true;studio.state=VS_GUIDED;}
  else studioCancel();
  break;
 case VS_DELETE:
  if(yes){studio.status=(!storageFault&&vlSave(studio.id,NULL))?"NAME DELETED":"DELETE FAILED";studio.state=VS_MENU;}
  else studio.state=VS_SAVED;
  break;
 case VS_METER:case VS_RECORD:
  if(!yes)studioCancel();else studio.status="HOLD R TO SPEAK";break;
 }
}
static bool studioListening(void){return page==VOICE_LAB&&(studio.state==VS_RECORD||studio.state==VS_METER);}
static void studioSample(int16_t *pcm,int n){
 if(!n||!studioListening())return;
 int peak=0;int64_t sum=0;
 for(int j=0;j<n;j++)sum+=pcm[j];
 int dc=sum/n;
 for(int j=0;j<n;j++){int a=abs((int)pcm[j]-dc);if(a>peak)peak=a;}
 studio.peak=peak;
 if(studio.state==VS_METER){
  studio.status=peak>32000?"MOVE FARTHER AWAY":peak<350?"MOVE CLOSER":"LEVEL OK";return;
 }
 speechLevel(pcm,n,NULL);
 print_t *p=&studio.takes[studio.n];
 if(n>40000||!fingerprint(pcm,n,p)){studio.status="RETRY ONE NAME";return;}
 if(studio.n&&vlDistance(p,studio.takes)>5800){studio.status="REPEAT SAME NAME";return;}
 studio.status=NULL;if(++studio.n==3)studio.state=VS_CONFIRM;
}
static void studioArt(int t,int amp){
 static const char *const options[]={"Train this name","Browse species","Dex number","Guided training","Saved names","Mic check","Back"};
 int s=studio.state,id=studio.id;
 header("VOICE LAB");
 if(s==VS_NUMBER){
  pr(28,TEAL,"DEX NUMBER");
  for(int j=0;j<4;j++){
   char digit[2]={'0'+studio.digit[j],0};int x=10+28*j;
   rect(x,47,23,27,j==studio.place?SUN:DIM);text(x+6,54,digit,2,j==studio.place?BG:IVORY);
  }
  pr(92,IVORY,"%s",studio.status?studio.status:"0001 - 1025");keysBar("Digit","Set");return;
 }
 bool recording=amp>=0;
 pr(20,IVORY,"#%04d %.13s",id,species_name(id));
 for(int i=0;i<4;i++)rect(5,34+11*i,118,1,DIM);
 if(s==VS_METER||s==VS_MENU){
  const uint8_t *frame=trainerChoice?leafFull:redFull;
  for(;*frame!=255;frame+=5){
   int sx=frame[0]*3/4,ex=(frame[0]+frame[2])*3/4;
   if(ex>sx)rect(74+sx,29+frame[1]*3/4,ex-sx,1,word(frame+3));
  }
  fieldFront(id,34,76,53,45,false);
 }else fieldFront(id,64,73-waveTri(t,2),60,42,false);
 rect(0,78,128,37,BG);
 if(recording){
  for(int j=0;j<21;j++){int h=2+amp*(3+waveTri(t+j*7,8))/10;rect(3+j*6,96-h,4,h,j<16?TEAL:SUN);}
  pr(102,IVORY,"%s",s==VS_METER?"CHECK LEVEL":"SAY THE NAME");footer("RELEASE TO FINISH");return;
 }
 if(s==VS_MENU){
  rect(3,81,122,13,SUN);pr(84,BG,"%s",options[studio.action]);
  if(studio.status)pr(101,IVORY,"%s",studio.status);
  else pr(101,TEAL,"%d/1025  %s",vlTotal,vlKnown(id)?"TRAINED":"NEW");
  keysBar("Next","Open");return;
 }
 if(s==VS_RECORD||s==VS_CONFIRM){
  for(int i=0;i<3;i++)rect(6+i*40,80,36,4,i<studio.n?TEAL:i==studio.n?SUN:DIM);
  if(s==VS_CONFIRM){pr(89,SUN,"%s",vlKnown(id)?"REPLACE 3 TAKES?":"SAVE 3 TAKES?");pr(102,IVORY,"PATTERNS ONLY");keysBar("Redo","Save");}
  else{pr(89,SUN,"SAY NAME / %d OF 3",studio.n+1);pr(102,IVORY,"%s",studio.status?studio.status:"HOLD R THEN SPEAK");keysBar("Cancel","Hold");}
  return;
 }
 if(s==VS_METER){pr(86,SUN,"MIC CHECK");pr(101,TEAL,"%s",studio.status?studio.status:"HOLD R THEN SPEAK");keysBar("Back","Hold");return;}
 if(s==VS_DONE){pr(86,TEAL,"VOICE SAVED");pr(101,IVORY,"%d/1025 TRAINED",vlTotal);keysBar("Menu",vlTotal==1025?"Menu":"Next");return;}
 if(s==VS_DELETE){pr(86,SUN,"DELETE THIS VOICE?");pr(101,IVORY,"DEX ENTRY STAYS");keysBar("Cancel","Delete");return;}
 pr(85,TEAL,"GEN %d / %s",chart(id)[18],vlKnown(id)?"TRAINED":"NEW");
 pr(101,IVORY,"%s",s==VS_GUIDED?"GUIDED / 2R BACK":s==VS_SAVED?"SAVED / 2R BACK":"BROWSE / 2R BACK");
 keysBar("Next",s==VS_SAVED?"Review":"Train");
}
static void studioDraw(int t){studioArt(t,-1);}
static void legendResume(void){page=15;runningGame=true;campAt(LEGENDS);resetPad(now());}
static bool visitRelic(void){
 int d=journalRelic,s=legendaryDecorSpecies(d);
 if(!legendaryDecorUnlocked(d))return false;
 for(int j=1;j<=colony.used;j++)if(colony.member[j].species==s)return false;
 page=15;runningGame=true;campAt(GARDEN);goBrief();garden.z=nativeArea[s];garden.tour=false;
 openDecor();shelf.pick=d;fromLegend=true;resetPad(now());return true;
}
static bool studioRepeat(void){return studio.state==VS_PICK||studio.state==VS_GUIDED||studio.state==VS_SAVED||studio.state==VS_MENU;}
static void studioInit(void){
 dropTakes=studioCancel;labRepeats=studioRepeat;
 trainingActive=studioListening;trainingSample=studioSample;trainingDraw=studioArt;
 voiceLabDraw=studioDraw;voiceLabKey=studioPress;voiceLabOpen=studioOpen;personalCompare=vlCompare;
 jumpHabitat=visitRelic;parkResume=legendResume;
 printf("FIELD VOICE LAB %d\n",vlMount());
}
