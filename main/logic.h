#pragma once
static int bankStart(int g){
 for(int i=1;i<=1025;i++)if(chart(i)[18]==g)return i;
 return 1;
}
static void enter(int n){
 number=n<1?1025:n>1025?1:n;
 gen=chart(number)[18];page=0;
}
static int priorPage;
static int (*companionPages)(void);

static const char *notify;
static void digitsStart(void){page=5;place=0;memset(digits,0,sizeof digits);}
static void search(void){
 int id=0;for(int i=0;i<4;i++)id=id*10+digits[i];
 if(id>=1&&id<=1025)enter(id);else {digitsStart();notify="USE 0001 TO 1025";}
}
static bool launchCart;
static int bank(void){return page==TEAM_VIEW?11:page==9||page==10?10:gen;}
static bool act(int id){
 notify=NULL;
 if(id>=9000){if(invokeTeam)invokeTeam(id);return false;}
 if(id>=6000){
  if(id==6001){queryCursor=0;guidePicker();if(refreshJourney){refreshJourney();if(lastJourney.edition)gameCursor=lastJourney.edition;}}
  else if(id==6000){page=11;locationIndex=0;}
  else if(id==6002){
   if(page!=13)gameOrigin=(page==11||page==12)?page:0;
   gameCursor=game;page=13;
  }
  else{
   if(id>=8000){chooseTitle(9);step=id==8010?3:id%10;}
   else if(id>=7010){chooseTitle((id-7000)/10);step=id%10;}
   else if(id>6100){chooseTitle(id-6100);step=0;}
   else if((id==6003||id==6004)&&routeLength())step=(step+routeLength()+(id==6003?1:-1))%routeLength();
   page=12;rememberHint();
  }
  return false;
 }
 if(id==3500){page=9;return false;}
 if(id>=4000&&id<4324){ta=(id-4000)/18;tb=(id-4000)%18;page=10;return false;}
 if(id>2000&&id<=3025){enter(id-2000);page=4;return false;}
 if(id>=1&&id<=1025){enter(id);return false;}
 if(id>=1115&&id<=1123){enter(bankStart(id-1114));return false;}
 if(id>=1124&&id<=1133){
  if(page!=5)digitsStart();
  digits[place++]=id-1124;
  if(place==4)search();
  return false;
 }
 switch(id){
 case 1100:enter(number+1);break;
 case 1101:enter(number-1);break;
 case 1102:case 1114:page=0;return true;
 case 1103:case 1104:case 1105:case 1106:page=id-1102;break;
 case 1108:enter(bankStart(gen%9+1));break;
 case 1109:enter(bankStart((gen+7)%9+1));break;
 case 1110:case 1135:digitsStart();break;
 case 1111:soundSet(2);notify="SOUND OFF";break;
 case 1112:soundSet(0);notify="SOUND ON";break;
 case 1113:page=6;break;
 case 1134:if(page==5&&place){int n=0;for(int i=0;i<place;i++)n=n*10+digits[i];if(n)enter(n);else digitsStart();}else digitsStart();break;
 case 1137:page=(page+1)%5;break;
 case 1138:enter(1);break;
 case 1139:enter(1+rand()%1025);break;
 case 1140:volume=volume>60?65:volume+5;soundSave();notify="VOLUME UP";break;
 case 1141:volume=volume<10?5:volume-5;soundSave();notify="VOLUME DOWN";break;
 default:page=0;break;
 }
 return false;
}
static int shutdown_progress(uint32_t elapsed){return elapsed>=3000?100:(int)(elapsed/30);}
static bool clicks(int count){
 if(page==READER){readerPress(count);return false;}
 if(page==SETTINGS){settingsPress(count);return false;}
 if(page==STORY&&storyInput){storyInput(count);return false;}
 if(page==NAME_ENTRY){typeName(count);return false;}
 if(page==CARD){
  int pages=companionPages?companionPages():0;
  if(cardPage==19){
   if(count==1)journalRelic=journalRelic==LAST_RELIC?7:journalRelic+1;
   else cardPage=18;
  }else if(cardPage==18){legendFrom=18;cardPage=count==1?16:19;}
  else if(cardPage>=16)cardPage=count==1?cardPage+1:1;
  else if(cardPage>=4&&pages&&cardPage==3+pages&&count==2&&pinPartner)pinPartner(0);
  else if(cardPage>=4)cardPage=(count==1&&pages)?4+(cardPage-4+1)%pages:2;
  else if(count==1)cardPage=(cardPage+1)%4;
  else if(cardPage==1&&count==2)cardPage=16;
  else if(cardPage==2&&count==2&&pages)cardPage=4;
  else if(cardPage==3&&count==2&&profileOpen)profileOpen();
  else page=HOME;
  return false;
 }
 if(page==HOME){
  if(count>=3){priorPage=HOME;choice=19;page=7;}
  else if(count==1)moveHome(1);
  else if(homeCursor==0)page=0;
  else if(homeCursor==1)page=15;
  else if(homeCursor==2)return act(6001);
  else if(homeCursor==3){page=CARD;cardPage=0;}
  else if(homeCursor==4){quickWalk=true;page=15;}
  else if(homeCursor==HOME_VOICE){if(voiceLabOpen)voiceLabOpen(HOME);}
  else if(homeCursor==HOME_INFO){if(infoStart)infoStart();}
  else if(homeCursor==HOME_PINS){if(openPins)openPins();}
  else if(homeCursor==HOME_GB)launchCart=true;
  else if(homeCursor>=HOME_TEAM){if(openTeam)openTeam(homeCursor-HOME_TEAM);}
  else settingsOpen(HOME);
  return false;
 }
 if(page>=11){
  if(count>=3){page=page==13?(gameOrigin==17?HOME:gameOrigin):0;return false;}
  if(page==17){
   if(count==1)queryCursor^=1;
   else if(queryCursor){gameOrigin=17;gameCursor=game;page=13;}
   else{chooseTitle(lastGame);step=lastStep;page=12;}
   return false;
  }
  if(page==18){
   if(count==1)queryCursor=(queryCursor+1)%routeLength();
   else{step=queryCursor;rememberHint();page=12;}
   return false;
  }
  if(page==14){
   if(count==1){optionIndex=(optionIndex+1)%optionCount;return false;}
   int pick=optionsId[optionIndex];page=0;return act(pick);
  }
  if(page==13){
   if(count==1)gameCursor=gameOrigin==17?nextEdition(gameCursor,1):gameCursor%53+1;
   else {
    chooseTitle(gameCursor);
    if(gameOrigin==7||gameOrigin==HOME||gameOrigin==SETTINGS){page=gameOrigin;notify="GAME SET";return false;}
    if(gameOrigin==17){readerMenu(false);return false;}
    page=gameOrigin==12?12:11;if(page==12)rememberHint();
   }
  }else if(count==2)return act(6002);
  else if(page==11){int r=areaRow();if(r>=0)locationIndex=(locationIndex+1)%ranges[r].count;}
  else return act(6003);
  return false;
 }
 if(page==8||page==9||page==10){page=0;return false;}
 if(count>=3){
  if(page==7||page==5){page=page==7?priorPage:0;return false;}
  priorPage=page;choice=16;page=7;return false;
 }
 if(page==7){
  if(count==1){choice=dexShift(choice,1);return false;}
  static const int actions[]={1107,1137,1102,1110,1108,1109,1100,1101,1111,1113,0};
  page=priorPage==HOME?0:priorPage;
  if(choice==17){if(pinCurrent)pinCurrent(0,true);return false;}
  if(choice==16){editName(true);finishName=finishSearch;foundCount=-1;return false;}
  if(choice==18){homeIcon=number;openIndex();return false;}
  if(choice==19){page=15;return false;}
  if(choice==13){settingsOpen(7);return false;}
  if(choice>=13)return act(choice==13?6002:choice==14?6000:6001);
  if(choice==12)return act(3500);
  if(choice==11){powerFrom=7;page=8;return false;}
  if(choice==10){standby=true;return false;}
  if(choice==8){soundNext();notify=soundRowLabel();return false;}
  return act(actions[choice]);
 }
 if(page==5){
  if(count==1)digits[place]=(digits[place]+1)%10;
  else if(++place>=4)search();
  return false;
 }
 return act(count==1?1100:1101);
}
// Translate physical buttons once. Logical clicks(1) moves, clicks(2) confirms.
static bool dexPress(bool left,int taps){
 if(page==PIN_VIEW&&keyPins){keyPins(left?1:taps==1?2:3);return false;}
 if(page==TEAM_VIEW&&keyTeam){keyTeam(left?1:taps==1?2:3);return false;}
 if(page==APP_MENU&&optionsPress){optionsPress(left?1:taps==1?2:3);return false;}
 if(!left&&taps==2){
  if(page>=0&&page<=4)return clicks(3);
  if(optionsOpen&&optionsAllowed&&optionsAllowed()){optionsOpen();return false;}
 }
 if(page==INFO_TOUR&&infoKey){infoKey(left?1:taps==1?2:3);return false;}
 if(page==DEX_MATCH){
  if(taps>1||(left&&foundCount==1)){page=NAME_ENTRY;rowKey=4;}
  else if(!left)enter(foundId);
  else{
   foundPos=(foundPos+1)%foundCount;
   for(int i=0;i<1025;i++){foundId=foundId%1025+1;if(prefixOf(foundId))break;}
  }
  return false;
 }
 if(page==VOICE_LAB&&voiceLabKey){voiceLabKey(left?1:taps==1?2:3);return false;}
 if(page==HOME&&!left&&taps==2){quickRow=0;page=QUICK;return false;}
 if(page==QUICK){
  if(left)quickRow=(quickRow+1)%QUICK_COUNT;
  else if(taps>1)page=HOME;
  else if(!quickRow)soundNext();
  else if(quickRow==1)volumeNext();
  else if(quickRow==2){if(infoStart)infoStart();}
  else if(quickRow==3){page=HOME;standby=true;}
  else{powerFrom=QUICK;page=8;}
  return false;
 }
 if(page==CARD&&cardPage==19&&!left){
  if(taps==1&&jumpHabitat&&jumpHabitat())return false;
  if(legendFrom==15&&parkResume)parkResume();
  else cardPage=18;
  return false;
 }
 if(!left&&taps==2){
  if(page==SETTINGS||page==7||page==14||page==5||page==13)return clicks(3);
  if(page==CARD&&cardPage>=4){cardPage=cardPage==18?17:cardPage==17?16:cardPage==16?1:2;return false;}
 }
 if(page==READER)return clicks(left?1:taps==1?2:3);
 if(page==CARD&&cardPage>=4)return clicks(left?1:2);
 if(page==CARD&&!left&&taps==2){editName(false);return false;}
 if(!left&&taps>=3)return clicks(3);
 if(page==9||page==10){page=0;return false;}
 if(page==11||page==12){
  if(!left&&taps==2){page=0;return false;}
  if(left&&((page==11&&(areaRow()<0||ranges[areaRow()].count<=1))||(page==12&&!routeLength()))){page=0;return false;}
  return clicks(left?1:2);
 }
 if(page==SETTINGS||page==STORY||page==NAME_ENTRY||page==CARD||page==17||page==18||page==HOME||page==7||page==5||page==13||page==14)return clicks(left||taps==2?1:2);
 if(left)return clicks(1);
 if(taps==2)return clicks(2);
 if(page==6){page=0;return false;}
 return act(1137);
}
static bool scrollingList(void){
 return (page==VOICE_LAB&&labRepeats&&labRepeats())||page==TEAM_VIEW||page==HOME||page==QUICK||page==7||page==SETTINGS||page==13||page==14||
  (page==CARD&&cardPage==19)||(page==READER&&reader.mode!=READ_PAGE);
}
// One press owns its repeat timer. Separate taps never undo each other.
typedef struct {uint32_t next;bool repeated;} ListHold;
static bool listAdvance(ListHold *hold,uint32_t ms,bool released){
 if(released){
  if(hold->repeated||ms<18)return false;
 }else{
  if(ms<hold->next)return false;
  hold->repeated=true;hold->next=ms+175;
  if((page==SETTINGS&&settingRow==SETTINGS_COUNT-1)||
     (page==READER&&reader.mode!=READ_PAGE&&reader.pos==menuSize()-1))return false;
 }
 dexPress(true,1);return true;
}
static void decode(int n,int16_t *out){
 #include "ima.inc"
 const uint8_t *src=rom+1353064+2240*(n-1);int index=0,v=0;
 for(int i=0;i<4480;i++){
  int c=(src[i/2]>>(i%2?0:4))&15,u=steps[index];
  int diff=(u>>3)+((c&4)?u:0)+((c&2)?u>>1:0)+((c&1)?u>>2:0);
  int old=v;v+=(c&8)?-diff:diff;v=v>32767?32767:v< -32768?-32768:v;
  index+=shift[c&7];index=index<0?0:index>88?88:index;
  *out++=(v+old)/2;*out++=v;
 }
}
