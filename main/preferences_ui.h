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
enum { SETTINGS_COUNT=12 };
static int settingNext(int row,int delta){return (row+SETTINGS_COUNT+delta)%SETTINGS_COUNT;}
static void drawQuick(void){
 header("HOME MENU");
 const char *items[]={"Voice Lab","Legends","Park music","Sound","Volume","Info Tour","Back"};
 for(int i=0;i<7;i++){
  int y=21+i*13;
  if(i==quickRow)rect(3,y-3,122,13,SUN);
  text(7,y,items[i],1,i==quickRow?BG:IVORY);
  char v[16];snprintf(v,sizeof v,"%d",volume);
  int music=dexProfile.options[5];
  const char *label=i==2?(music==1?"OFF":music==2?"HIGH":music==3?"LOW":"MED"):i==3?(quiet?"OFF":"ON"):i==4?v:"";
  text(95,y,label,1,i==quickRow?BG:TEAL);
 }
 keysBar("Next",quickRow>=2&&quickRow<=4?"Change":"Open");
}
static void settingsPress(int count){
 uint8_t *v=dexProfile.options;
 if(count>=3||(!count)){page=settingsFrom;return;}
 if(count==1){settingRow=settingNext(settingRow,1);return;}
 switch(settingRow){
 case 0:gameOrigin=SETTINGS;gameCursor=game;page=13;return;
 case 1:if(profileOpen)profileOpen();return;
 case 2:quiet=!quiet;soundSave();return;
 case 3:volume=volume>=60?10:volume<20?20:volume<32?32:volume<45?45:60;soundSave();return;
 case 4:v[5]=v[5]==0?1:v[5]==1?3:v[5]==3?2:0;break;
 case 5:v[0]=(v[0]+1)%4;break;
 case 6:v[1]^=1;break;
 case 7:v[2]=(v[2]+1)%3;break;
 case 8:page=HOME;standby=true;return;
 case 9:powerFrom=page;page=8;return;
 case 10:if(resetAction)resetAction();return;
 default:page=settingsFrom;return;
 }
 prefDirty=true;
}
static void drawSettings(void){
 const char *items[]={"Currently playing","Trainer profile","Sound","Volume","Park music","Battery timeout","USB idle","Battery idle","Sleep now","Power off","Erase and reset","Back"};
 const char *delay[]={"30 SEC","15 SEC","60 SEC","120 SEC"};
 const char *tour[]={"SCREEN OFF","TOUR 30 SEC","DESK 15 MIN"};
 uint8_t *v=dexProfile.options;char b[28];
 _Static_assert(sizeof items/sizeof *items==SETTINGS_COUNT,"settings length");
 snprintf(b,sizeof b,"SETTINGS %d/%d",settingRow+1,SETTINGS_COUNT);header(b);
 for(int i=-1;i<=1;i++){
  int y=46+i*18;if(!i)rect(3,y-4,122,15,SUN);
  text(-1,y,items[settingNext(settingRow,i)],1,i?IVORY:BG);
 }
 snprintf(b,sizeof b,"LEVEL %d",volume);
 const char *values[]={playing?games[playing-1].name:"CHOOSE GAME",trainerName,quiet?"MUTED":"ON",b,v[5]==1?"OFF":quiet?"MUTED":v[5]==2?"HIGH":v[5]==3?"LOW":"MEDIUM",delay[v[0]%4],v[1]?"SCREEN OFF":"TOUR AFTER 1 MIN",tour[v[2]%3],"DISPLAY OFF","HOLD TO CONFIRM","ALL SAVE DATA","EXIT SETTINGS"};
 text(-1,83,values[settingRow],1,TEAL);
 snprintf(b,sizeof b,"%s / CELL %s",usbHost?"USB":"MOBILE",batteryLabel());text(-1,101,b,1,IVORY);
 keysBar("Next",settingRow>=2&&settingRow<=7?"Change":"Open");
}
