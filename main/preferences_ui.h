#pragma once
enum {SETTINGS=22};
static void (*resetAction)(void);
static int settingRow,settingsFrom;
static void settingsOpen(int from){settingsFrom=from;settingRow=0;page=SETTINGS;}
static uint32_t idleLimit(bool usb,int pct){
 static const unsigned sec[]={30,15,60,120};
 if(!usb&&pct>=0&&pct<=15)return 15000;
 return usb?60000:1000*sec[dexProfile.options[0]%4];
}
static bool showTour(bool usb,int pct,uint32_t idle){
 if(usb)return dexProfile.options[1]!=1;
 if(pct>=0&&pct<=15)return false;
 if(dexProfile.options[2]==2)return idle<900000;
 return dexProfile.options[2]==1&&idle<idleLimit(false,pct)+30000;
}
static void loadPreferences(void){
 quiet=dexProfile.options[3]==1;
 int v=dexProfile.options[4];if(v>=5&&v<=65)volume=v;
}
static void soundSave(void){
 dexProfile.options[3]=quiet;dexProfile.options[4]=volume;prefDirty=true;
}
enum { SETTINGS_COUNT=7, QUICK_COUNT=5 };
static int soundMode(void){return quiet?2:dexProfile.options[5]==1?1:0;}
static const char *soundLabel(void){return quiet?"OFF":soundMode()?"CRIES ONLY":"ON";}
static const char *soundRowLabel(void){return quiet?"Sound: Off":soundMode()?"Sound: Cries only":"Sound: On";}
static void soundSet(int mode){
 quiet=mode==2;
 dexProfile.options[5]=mode==1;
 soundSave();
}
static void soundNext(void){soundSet((soundMode()+1)%3);}
static void volumeNext(void){volume=volume>=60?10:volume<20?20:volume<32?32:volume<45?45:60;soundSave();}
static int settingNext(int row,int delta){return (row+SETTINGS_COUNT+delta)%SETTINGS_COUNT;}
static void drawQuick(void){
 header("HOME MENU");
 const char *items[]={"Sound","Volume","Info Tour","Sleep","Power Down"};
 for(int i=0;i<QUICK_COUNT;i++){
  int y=23+i*16;
  bool sel=i==quickRow;
  rect(3,y-3,122,14,sel?SUN:DIM);
  text(7,y,items[i],1,sel?BG:IVORY);
  int ink=sel?BG:TEAL;
  if(!i){const char *label=soundLabel();text(121-6*strlen(label),y,label,1,ink);}
  if(i==1){
   char v[12];snprintf(v,sizeof v,"%d",volume);text(109,y,v,1,ink);
   for(int j=0;j<10;j++)rect(56+j*5,y+7-(volume*10>j*65?j/2:0),3,volume*10>j*65?2+j/2:1,ink);
  }
 }
 text(-1,104,"2R CLOSE",1,TEAL);
 keysBar("Next",quickRow<2?"Change":"Open");
}
static void settingsPress(int count){
 uint8_t *v=dexProfile.options;
 if(count>=3||(!count)){page=settingsFrom;return;}
 if(count==1){settingRow=settingNext(settingRow,1);return;}
 switch(settingRow){
 case 0:gameOrigin=SETTINGS;gameCursor=game;page=13;return;
 case 1:if(profileOpen)profileOpen();return;
 case 2:v[0]=(v[0]+1)%4;break;
 case 3:v[1]^=1;break;
 case 4:v[2]=(v[2]+1)%3;break;
 case 5:if(resetAction)resetAction();return;
 default:page=settingsFrom;return;
 }
 prefDirty=true;
}
static void drawSettings(void){
 const char *items[]={"Currently playing","Trainer profile","Battery timeout","USB idle","Battery idle","Erase and reset","Back"};
 const char *delay[]={"30 SEC","15 SEC","60 SEC","120 SEC"};
 const char *tour[]={"SCREEN OFF","TOUR 30 SEC","DESK 15 MIN"};
 uint8_t *v=dexProfile.options;char b[28];
 _Static_assert(sizeof items/sizeof *items==SETTINGS_COUNT,"settings length");
 snprintf(b,sizeof b,"SETTINGS %d/%d",settingRow+1,SETTINGS_COUNT);header(b);
 for(int i=-1;i<=1;i++){
  int y=46+i*18;if(!i)rect(3,y-4,122,15,SUN);
  text(-1,y,items[settingNext(settingRow,i)],1,i?IVORY:BG);
 }

 const char *values[]={playing?games[playing-1].name:"CHOOSE GAME",trainerName,delay[v[0]%4],v[1]?"SCREEN OFF":"TOUR AFTER 1 MIN",tour[v[2]%3],"ALL SAVE DATA","EXIT SETTINGS"};
 text(-1,83,values[settingRow],1,TEAL);
 snprintf(b,sizeof b,"%s / CELL %s",usbHost?"USB":"MOBILE",batteryLabel());text(-1,101,b,1,IVORY);
 keysBar("Next",settingRow>=2&&settingRow<=4?"Change":"Open");
}
