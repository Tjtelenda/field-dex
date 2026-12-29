#pragma once
// Use two fixed areas so action labels stay next to their physical buttons.
static void keysBar(const char *left,const char *right){
 rect(0,115,128,13,0x1149);rect(64,115,64,13,0x29cb);
 rect(2,117,10,9,TEAL);text(5,118,"L",1,BG);
 rect(116,117,10,9,SUN);text(119,118,"R",1,BG);
 text(15,118,left,1,IVORY);text(114-6*(int)strlen(right),118,right,1,IVORY);
}
// Secondary gesture uses the same gold R key as Open, at a quieter scale.
// Leave 3 px of air around the primary labels, including the final T of NEXT.
static void homeKeys(void){
 keysBar("Next","Open");
 rect(42,115,44,13,0x0926);
 static const uint8_t hold[]={31,4,31,0,14,17,14,0,31,16,16,0,31,17,14};
 for(int x=0;x<15;x++)for(int y=0;y<5;y++)if(hold[x]&(1u<<y))rect(45+x,119+y,1,1,IVORY);
 rect(63,117,10,9,SUN);text(66,118,"R",1,BG);
 rect(78,117,3,5,IVORY);rect(76,120,1,3,IVORY);rect(82,120,1,3,IVORY);
 rect(77,123,5,1,IVORY);rect(79,124,1,1,IVORY);rect(77,125,5,1,IVORY);
}
// Static miniature from the user's Field archive. Vote within each 2x2 cell.
static int miniature(int id,int x,int y){
 if(!rom||id<1||id>1025)return 0;
 const uint8_t *p=rom+262464+1024*word(record(id)+250);
 const uint16_t tint[]={0xeedf,0xfc46,0x5dff,0xff05,0x97eb,0xbfff,0xfa8b,0xd43d,0xdd8b,0xc69f,0xfb37,0xc72e,0xe612,0xb498,0x955f,0xac92,0xb69d,0xfdbb};
 uint16_t color=tint[record(id)[3]];
 uint8_t map[1024]={0};
 int pixels=0;
 for(int j=0;j<32;j++)for(int i=0;i<32;i++){
  int ink=0,shade=0;
  for(int row=0;row<2;row++){
   int a=(2*j+row)*8+i/4,bit=128>>(2*(i%4));
   for(int q=0;q<2;q++)if(p[a]&(bit>>q)){
    ink++;if(p[a+512]&(bit>>q))shade++;
   }
  }
  if(ink>=2){map[j*32+i]=shade*2>=ink?1:ink==2?2:3;pixels++;}
 }
 for(int j=0;j<32;j++)for(int i=0;i<32;i++)if(map[j*32+i])rect(x+i-1,y+j-1,3,3,BG);
 for(int j=0;j<32;j++)for(int i=0;i<32;i++){
  int k=map[j*32+i];
  if(k)rect(x+i,y+j,1,1,k==1?0x4351:k==2?IVORY:color);
 }
 return pixels;
}
enum {HOME=16,CARD=19};
static bool quickWalk;
enum {LAST_RELIC=30, GUEST_TOTAL=LAST_RELIC-6};
static int cardPage,cardPulse,journalRelic=7;
static void (*cardDraw)(int);
static int homeCursor,loggedCount,masterCount,homeIcon=25;
static bool usbHost;
static void openIndex(void){page=HOME;homeCursor=0;}
static void (*showHomePartner)(int);
// Keep app IDs stable for existing return paths and the tour.
enum {HOME_VOICE=6,HOME_INFO=7,HOME_TEAM=8,HOME_GYM,HOME_MOVES,HOME_PINS,HOME_GB,HOME_ID_COUNT,HOME_COUNT=12};
static const uint8_t homeOrder[HOME_COUNT]={0,HOME_GB,1,HOME_PINS,2,HOME_TEAM,HOME_GYM,HOME_MOVES,3,HOME_VOICE,HOME_INFO,5};
static int homePos(int id){
 for(int i=0;i<HOME_COUNT;i++)if(homeOrder[i]==id)return i;
 return 0;
}
static void moveHome(int delta){
 homeCursor=homeOrder[(homePos(homeCursor)+HOME_COUNT+delta)%HOME_COUNT];
}
static void drawIndexMode(int t,const char *notice,bool lesson){

 int pos=homePos(homeCursor),group=pos/4;
 const char *tabs[]={"ADVENTURE","GUIDES","TRAINER"};
 char title[20];snprintf(title,sizeof title,"%s%s",tabs[group],usbHost?" / USB":"");header(title);
 if(showHomePartner)showHomePartner(t);
 else miniature(homeIcon,6,21);
 const char *rows[]={"National Dex","Trainer Park","Game Guide","Trainer Card","Walk Sync","Settings","Voice Lab","Info Tour","My Team","Gym Help","Move Dex","Favorites","Victory Road"};
 const int base[]={0,4,8};
 for(int i=0;i<4;i++){
  int row=homeOrder[base[group]+i];
  int yy=54+13*i;
  bool on=row==homeCursor;
  rect(4,yy,120,12,on?SUN:DIM);
  text(8,yy+2,on?">":" ",1,BG);
  text(19,yy+2,lesson&&row==HOME_INFO?"Exit tour":rows[row],1,on?BG:IVORY);
 }
 if(lesson){
  rect(0,106,128,9,BG);text(-1,107,"INFO TOUR / 2R EXIT",1,TEAL);
  keysBar("Next",homeCursor==HOME_INFO?"Exit":"Learn");return;
 }
 for(int i=0;i<3;i++)rect(5+i*20,109,17,3,i==group?SUN:DIM);
 text(72,107,"2R MENU",1,TEAL);
 if(notice)footer(notice);else homeKeys();
}
static void drawIndex(int t,const char *notice){drawIndexMode(t,notice,false);}
