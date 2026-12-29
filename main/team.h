#pragma once
#include "team_lookup.h"
#include "cart_party.h"
// Independent team sheets for each edition. Actual games, partners and inventory
// are never modified. Only confirmed edits write to the save extension.
enum TeamPane {
 T_MENU,T_GAMES,T_SLOTS,T_MEMBER,T_FIND,T_MATCHES,T_SET,T_LEVEL,T_REMOVE,T_MOVES,
 T_MOVESLOT,T_ASSIGN,T_MOVE_HOME,T_FILTER,T_LIST,T_DETAILS,T_LEARNERS,T_METHODS,
 T_COVER,T_GYMS,T_ENEMY,T_PLAN,T_WILD,T_PROGRESS,T_INFO,T_MISSING,T_PARTY,T_REPLACE
};
typedef struct {int view,pos,n,kind,filter;char query[12];} TmView;
static struct TeamScreen{
 TmView v,stack[12];int depth,mode,slot,id,move,slotMove,kind,filter,leader,enemy,moveFor,first,way;

 char query[12]; const char *note;
 uint16_t ids[1026];uint8_t method[1026],level[1026];
 TmNeed need;TmChoice best;
} tmui;
static void tmVisible(int view,int n,int pos){
 tmui.v=(TmView){.view=view,.pos=pos,.n=n};tmui.note=NULL;
}
static void tmPush(int view,int n){
 tmui.v.kind=tmui.kind;tmui.v.filter=tmui.filter;memcpy(tmui.v.query,tmui.query,sizeof tmui.query);
 if(tmui.depth<12)tmui.stack[tmui.depth++]=tmui.v;
 tmVisible(view,n,0);
}
static TeamSlot *tmMember(void){return tmParty.slots+tmui.slot;}
static void tmGo(int mode){
 tmui.depth=0;tmui.mode=mode;
 if(mode==1)tmVisible(T_GYMS,tmGyms()+2,0);
 else if(mode==2)tmVisible(T_MOVE_HOME,4,0);
 else tmVisible(T_MENU,(playing==1||playing==2||playing==3)?8:7,0);
}
static void teamOpen(int mode){
 finishName=NULL;memset(&tmui,0,sizeof tmui);page=TEAM_VIEW;
 if(!teamData||memcmp(teamData,TEAM_MAGIC,8)){tmVisible(T_MISSING,1,0);return;}
 tmui.mode=mode;
 if(playing<1||playing>53||!tmGroup()){
  tmVisible(T_GAMES,1,9);return;
 }
 tmLoad();tmGo(mode);
}
static void teamVoice(int id){
 if(id>=9000&&id<=9002){teamOpen(id-9000);return;}
 teamOpen(1);if(tmui.v.view!=T_GYMS)return;
 for(int i=0;i<tmGyms();i++)if(word(tmGym(i))==id){
  tmui.v.pos=i;tmui.leader=i;tmPush(T_ENEMY,tmGym(i)[4]);return;
 }
 tmui.note="NOT IN THIS GAME";
}
static bool tmHasPrefix(const char *s){
 for(const char *q=tmui.query;*q;q++){
  if(!isalpha((unsigned char)*q))continue;
  while(*s&&!isalpha((unsigned char)*s))s++;
  if(!*s||toupper((unsigned char)*s++)!=*q)return false;
 }
 return true;
}
static int tmResults(void){
 int n=0;
 if(tmui.kind==0||tmui.kind==1){
  for(int i=1;i<=1025;i++)if(tmHasPrefix(species_name(i))&&tmKnown(i,0))tmui.ids[n++]=i;
 }else if(tmui.kind==2){
  for(int i=1;i<=TM_MOVE_COUNT;i++)if(tmAvailable(i)&&tmHasPrefix(tmMove(i))&&(tmui.filter>=18||tmStat(i)[0]==tmui.filter))tmui.ids[n++]=i;
 }else{
  TmScan s=tmLearn(tmui.id);
  while(tmNext(&s))if(tmHasPrefix(tmMove(s.move))&&(tmui.filter>=18||tmStat(s.move)[0]==tmui.filter)){
   if(n>=1026)break;
   tmui.ids[n]=s.move;tmui.method[n]=s.how;tmui.level[n++]=s.lv;
  }
 }
 return n;
}
static void tmBack(void){
 if(!tmui.depth){openIndex();return;}
 tmui.v=tmui.stack[--tmui.depth];tmui.note=NULL;
 // Reverse lookups borrow the result buffer. Rebuild the prior filtered list.
 if(tmui.v.view==T_LIST||tmui.v.view==T_MATCHES){
  tmui.kind=tmui.v.kind;tmui.filter=tmui.v.filter;
  memcpy(tmui.query,tmui.v.query,sizeof tmui.query);tmui.v.n=tmResults();
 }
}
static void tmSearchEnd(const char *s){
 finishName=NULL;
 if(!s){tmBack();return;}
 snprintf(tmui.query,sizeof tmui.query,"%.10s",s);
 int n=tmResults();
 if(!n){tmui.note="NO MATCH - EDIT";rowKey=4;finishName=tmSearchEnd;return;}
 tmPush(tmui.kind<2?T_MATCHES:T_LIST,n);
}
static void tmFind(int kind){
 tmui.kind=kind;tmui.filter=18;tmui.query[0]=0;
 tmPush(T_FIND,1);editName(true);page=TEAM_VIEW;finishName=tmSearchEnd;
}
static void tmList(int kind,int filter){
 tmui.kind=kind;tmui.filter=filter;tmui.query[0]=0;int count=tmResults();
 if(!count){tmui.note="NONE HERE";return;}tmPush(T_LIST,count);
}
static void tmInspectMove(int id){
 tmui.move=id;tmPush(T_DETAILS,(tmui.kind==3&&tmui.slotMove>=0)?3:2);
}
static void tmSaveMember(int id){
 TeamSlot *a=tmMember();
 if(a->id!=id){*a=(TeamSlot){.id=id};tmStore();}
 tmGo(0);tmPush(T_SLOTS,6);tmui.v.pos=tmui.slot;
}
static void tmPickWild(void){
 int n=tmWild(&tmui.need);
 if(!n){tmui.note="NO LOCAL PICK";return;}
 tmPush(T_WILD,n);
}
static void tmPlan(void){
 tmui.need=tmTarget(tmui.leader,tmui.enemy);
 tmui.best=tmPartyPick(&tmui.need);
 tmPush(T_PLAN,2);
}
static void tmWho(void){
 int n=0;
 for(int id=1;id<=1025;id++)if(tmKnown(id,tmui.move))tmui.ids[n++]=id;
 if(n)tmPush(T_LEARNERS,n);
 else tmui.note="NO LEARNERS";
}
static int tmWays(int species,int which,char *buf){
 TmScan s=tmLearn(species);int n=0;
 while(tmNext(&s))if(s.move==tmui.move){
  if(n==which&&buf)tmMethod(buf,s.how,s.lv,s.move);
  n++;
 }
 return n;
}
static int tmEffectRows(char *dst,int at){
 const char *e=tmString(word(tmStat(tmui.move)+4));int n=0;
 while(*e){
  int len=strlen(e);if(len>20){
   len=20;while(len&&e[len]!=' ')len--;if(!len)len=20;
  }
  if(n==at&&dst){memcpy(dst,e,len);dst[len]=0;}
  e+=len;while(*e==' ')e++;n++;
 }
 return n;
}
static int tmTypeCount(void){return eraGeneration(playing)==1?15:eraGeneration(playing)<6?17:18;}
static void tmKeyNext(void){
 TmView *v=&tmui.v;
 tmui.note=NULL;
 if(v->view==T_GAMES){v->pos=nextEdition(v->pos,1);return;}
 v->pos=(v->pos+1)%v->n;
}
static void teamKey(int key){
 int p=tmui.v.pos,view=tmui.v.view;
 TeamSlot *a=tmMember();
 if(view==T_MISSING){openIndex();return;}
 if(view==T_FIND){
  finishName=tmSearchEnd;
  if(key==3){if(letterKey>=0)letterKey=-1;else{finishName=NULL;tmBack();}return;}
  tmui.note=NULL;typeName(key);return;
 }
 if(key==3){tmBack();return;}
 if(key==1){tmKeyNext();return;}
 tmui.note=NULL;
 switch(view){
 case T_PARTY:tmPush(T_REPLACE,2);return;
 case T_REPLACE:
  if(!p){tmBack();return;}
  tmParty=partyDraft;tmStore();tmGo(0);tmui.note="PARTY IMPORTED";return;
 case T_MENU:
  if(playing==1||playing==2||playing==3){
   if(p==1){
    if(readParty&&readParty())tmPush(T_PARTY,partyCount);
    else tmui.note="CHECK GAME SAVE";
    return;
   }
   if(p>1)p--;
  }
  if(!p){tmPush(T_SLOTS,6);return;}
  if(p==1)tmPush(T_COVER,tmTypeCount());
  else if(p==2)tmPush(T_GYMS,tmGyms()+2);
  else if(p==3)tmPush(T_MOVE_HOME,4);
  else if(p==4){tmPush(T_PROGRESS,tmStages()+1);tmui.v.pos=tmParty.badges;}
  else if(p==5){tmPush(T_GAMES,1);tmui.v.pos=playing;}
  else{tmui.way=0;tmPush(T_INFO,3);}
  return;
 case T_GAMES:chooseTitle(p);tmLoad();tmGo(tmui.mode);return;
 case T_SLOTS:
  tmui.slot=p;tmui.id=tmMember()->id;
  if(tmui.id)tmPush(T_MEMBER,5);else tmFind(0);
  return;
 case T_MEMBER:
  if(!p)tmPush(T_MOVES,4);
  else if(p==1){tmPush(T_LEVEL,101);tmui.v.pos=a->level;}
  else if(p==2)tmFind(0);
  else if(p==3){tmui.slotMove=-1;tmList(3,18);}
  else tmPush(T_REMOVE,2);
  return;
 case T_LEVEL:a->level=p;tmStore();tmBack();return;
 case T_REMOVE:if(!p)tmBack();else tmSaveMember(0);return;
 case T_MATCHES:{
  int id=tmui.ids[p];
  if(tmui.kind==1){tmui.id=id;tmui.slotMove=-1;tmPush(T_LIST,0);tmui.kind=3;tmui.filter=18;tmui.query[0]=0;tmui.v.n=tmResults();return;}
  if(tmSlotOf(id)>=0&&tmSlotOf(id)!=tmui.slot){tmui.note="ALREADY ON TEAM";return;}
  tmui.first=id;tmPush(T_SET,2);return;
 }
 case T_SET:if(p)tmBack();else tmSaveMember(tmui.first);return;
 case T_MOVES:tmui.slotMove=p;tmPush(T_MOVESLOT,5);return;
 case T_MOVESLOT:
  if(!p)tmFind(3);
  else if(p==1){tmui.kind=3;tmPush(T_FILTER,tmTypeCount());}
  else if(p==2)tmList(3,18);
  else if(p==3){if(!a->move[tmui.slotMove])tmui.note="EMPTY SLOT";else{tmui.kind=2;tmInspectMove(a->move[tmui.slotMove]);}}
  else{a->move[tmui.slotMove]=0;tmStore();tmBack();}
  return;
 case T_MOVE_HOME:
  tmui.slotMove=-1;
  if(!p)tmFind(2);
  else if(p==1){tmui.kind=2;tmPush(T_FILTER,tmTypeCount());}
  else if(p==2)tmFind(1);
  else{tmPush(T_GAMES,1);tmui.v.pos=playing;}
  return;
 case T_FILTER:tmList(tmui.kind,p);return;
 case T_LIST:tmInspectMove(tmui.ids[p]);return;
 case T_DETAILS:
  if(!p){
   int pages=(tmEffectRows(NULL,0)+4)/5;tmPush(T_INFO,pages);tmui.way=1;
  }else if(p==1)tmWho();
  else{
   for(int i=0;i<4;i++)if(a->move[i]==tmui.move){tmui.note="ALREADY EQUIPPED";return;}
   a->move[tmui.slotMove]=tmui.move;tmStore();
   while(tmui.depth&&tmui.v.view!=T_MOVES)tmBack();
   tmui.note="SAVED";
  }
  return;
 case T_LEARNERS:tmui.moveFor=tmui.ids[p];tmPush(T_METHODS,tmWays(tmui.moveFor,-1,NULL));return;
 case T_METHODS:tmBack();return;
 case T_COVER:
  tmui.need=tmGap(p,tmWeak(p,-1)>=2);tmPickWild();return;
 case T_WILD:tmBack();return;
 case T_GYMS:
  if(p==tmGyms()){tmPush(T_PROGRESS,tmStages()+1);tmui.v.pos=tmParty.badges;}
  else if(p>tmGyms()){tmPush(T_GAMES,1);tmui.v.pos=playing;}
  else{tmui.leader=p;tmPush(T_ENEMY,tmGym(p)[4]);}
  return;
 case T_ENEMY:tmui.enemy=p;tmPlan();return;
 case T_PLAN:if(!p)tmPickWild();else tmBack();return;
 case T_PROGRESS:tmParty.badges=p;tmStore();tmBack();return;
 case T_INFO:tmBack();return;
 }
}
static void tmClipped(int y,const char *s,int ink){
 char b[21];snprintf(b,sizeof b,"%.20s",s);text(-1,y,b,1,ink);
}
static void tmHighlight(int y,const char *s){
 rect(3,y-3,122,13,TEAL);tmClipped(y,s,BG);
}
static void tmTitle(const char *s){
 header(s);tmClipped(20,games[playing-1].name,SUN);
}
static void tmListDraw(const char *title,const char *const *names){
 tmTitle(title);int n=tmui.v.n,p=tmui.v.pos;
 for(int i=-1;i<=1;i++){
  int ix=(p+n+i)%n,y=59+18*i;
  if(i)tmClipped(y,names[ix],IVORY);else tmHighlight(y,names[ix]);
 }
}
static void tmCard(int id,int y){
 miniature(id,5,y);
 int a,b;if(!eraSpecies(playing,id,&a,&b))return;
 char bfr[18];snprintf(bfr,sizeof bfr,"%.13s",species_name(id));text(43,y+1,bfr,1,SUN);
 text(43,y+12,types[a],1,IVORY);if(b<18)text(43,y+22,types[b],1,TEAL);
}
static void tmPageBar(const char *l,const char *r){
 char s[40];snprintf(s,sizeof s,"%d/%d  2R BACK",tmui.v.pos+1,tmui.v.n);
 tmClipped(103,tmui.note?tmui.note:s,tmui.note?SUN:TEAL);keysBar(l,r);
}
static void tmDrawSlots(int p){
 header("TEAM / SIX");
 for(int i=0;i<6;i++){
  TeamSlot *a=tmParty.slots+i;int x=3+41*(i%3),y=19+35*(i/3);
  rect(x,y,39,34,i==p?SUN:DIM);rect(x+2,y+2,35,30,BG);
  if(a->id)miniature(a->id,x+4,y+1);else text(x+17,y+13,"+",1,i==p?SUN:TEAL);
 }
 tmClipped(91,tmParty.slots[p].id?species_name(tmParty.slots[p].id):"ADD A MEMBER",IVORY);
}
static void tmWhoCard(int id){
 tmCard(id,32);
 char b[32];snprintf(b,sizeof b,"#%04d",id);tmClipped(74,b,TEAL);
}
static void tmDrawStats(int id){
 char b[32],power[8]="--",acc[8]="--",pp[8]="--";
 const uint8_t *m=tmStat(id);
 if(m[1])snprintf(power,sizeof power,"%d",m[1]);
 if(m[2])snprintf(acc,sizeof acc,"%d",m[2]);
 if(m[3])snprintf(pp,sizeof pp,"%d",m[3]);
 int cls=tmMeta(id)[6],t=m[0];
 if(cls!=1&&eraGeneration(playing)<4)cls=(t==0||(t>=6&&t<=9)||t==11||t==12||t==13||t==16)?2:3;
 header("MOVE DEX");linepair(tmMove(id),20,SUN);
 snprintf(b,sizeof b,"%s / %s",t<18?types[t]:"???",cls==1?"Status":cls==2?"Physical":"Special");tmClipped(41,b,TEAL);
 snprintf(b,sizeof b,"POWER %s   ACC %s",power,acc);tmClipped(55,b,IVORY);
 snprintf(b,sizeof b,"PP %s",pp);tmClipped(67,b,IVORY);
 tmHighlight(85,tmui.v.pos==0?"EFFECT":tmui.v.pos==1?"WHO LEARNS IT":"SET THIS MOVE");
}
static void tmDrawPick(TmChoice c,bool other){
 char b[32];
 if(c.id){
  miniature(c.id,3,20);snprintf(b,sizeof b,"%.14s",species_name(c.id));text(40,23,b,1,SUN);
  text(40,36,c.slot<0?"IN THE WILD":!c.how?"ON TEAM":"CAN LEARN",1,TEAL);
  if(c.move){
   tmClipped(55,tmMove(c.move),IVORY);
   if(c.how)tmMethod(b,c.how,c.lv,c.move);else snprintf(b,sizeof b,"EQUIPPED");
   tmClipped(67,b,TEAL);
  }else tmClipped(60,"RESISTS THIS TYPE",IVORY);
  if(other){
   tmClipped(78,c.where,SUN);int prev=tmParty.slots[tmOut].id;
   if(prev)snprintf(b,sizeof b,"TRY FOR %.12s",species_name(prev));
   if(!prev)snprintf(b,sizeof b,"ADD TO SLOT %d",tmOut+1);
   tmClipped(90,b,IVORY);
  }else{
   snprintf(b,sizeof b,"%s %s",types[c.type],eraWeakLabel(playing,c.power));tmClipped(77,b,SUN);
  }
 }else{
  tmClipped(22,"NO TEAM COUNTER",SUN);
  int row=0;
  for(int v=5;v>=4;v--)for(int i=0;i<18&&row<4;i++)if(tmui.need.vs[i]==v){
   snprintf(b,sizeof b,"TRY %s %s",types[i],eraWeakLabel(playing,v));tmClipped(36+row*12,b,TEAL);row++;
  }
  if(!row)tmClipped(47,"NO TYPE ADVANTAGE",TEAL);
 }
}
static void teamDraw(int tick){
 (void)tick;
 int p=tmui.v.pos;char b[56];
 TeamSlot *a=tmMember();const char *l="Next",*r="Open";
 switch(tmui.v.view){
 case T_MISSING:header("TEAM");tmClipped(46,"CHECK DATA PACK",SUN);keysBar("Home","Home");return;
 case T_PARTY:{
  const TeamSlot *slot=partyDraft.slots+p;
  header("GAME SAVE");
  snprintf(b,sizeof b,"%d/%d %.10s L%d",p+1,partyCount,species_name(slot->id),slot->level);tmClipped(23,b,SUN);
  for(int j=0;j<4;j++)tmClipped(39+12*j,slot->move[j]?tmMove(slot->move[j]):"-",IVORY);
  snprintf(b,sizeof b,"%d BADGES / 2R BACK",partyDraft.badges);tmClipped(96,b,TEAL);
  keysBar("Next","Review");return;
 }
 case T_REPLACE:
  header("IMPORT PARTY");
  tmClipped(25,playing==3?"YELLOW PLANNER":playing==1?"RED PLANNER":"BLUE PLANNER",TEAL);
  tmClipped(41,"REPLACE PLANNER",IVORY);tmClipped(54,"TEAM AND BADGES?",IVORY);
  tmHighlight(76,p?"IMPORT":"CANCEL");tmClipped(99,"GAME SAVE UNCHANGED",TEAL);keysBar("Change","Pick");return;
 case T_MENU:{
  static const char *const rb[]={"Team / Six","Import Party","Type Coverage","Gym Help","Move Dex","Progress","Change Game","Instructions"};
  static const char *const names[]={"Team / Six","Type Coverage","Gym Help","Move Dex","Progress","Change Game","Instructions"};
  tmListDraw("TEAM BUILDER",(playing==1||playing==2||playing==3)?rb:names);break;
 }
 case T_GAMES:
  header("CHOOSE GAME");
  tmClipped(28,games[nextEdition(p,-1)-1].name,IVORY);tmHighlight(49,games[p-1].name);
  tmClipped(69,games[nextEdition(p,1)-1].name,IVORY);tmClipped(94,"SETS PLAYING GAME",TEAL);keysBar("Next","Set");return;
 case T_SLOTS:tmDrawSlots(p);r=tmParty.slots[p].id?"Edit":"Add";break;
 case T_MEMBER:{
  static const char *const names[]={"Set Moves","Set Level","Replace","Learnset","Remove"};
  tmListDraw(species_name(a->id),names);
  if(a->level){snprintf(b,sizeof b,"LEVEL %d",a->level);tmClipped(90,b,SUN);}
  break;
 }
 case T_FIND:
  drawName();rect(0,4,101,11,BG);text(4,6,tmui.kind<2?"FIND SPECIES":"FIND MOVE",1,IVORY);
  if(!draft[0]){rect(0,20,128,13,BG);tmClipped(22,"FIRST LETTERS",SUN);}
  rect(0,104,128,10,BG);tmClipped(105,tmui.note?tmui.note:letterKey>=0?"2R BACK TO ROWS":"2R BACK",TEAL);return;
 case T_MATCHES:tmTitle("SEARCH");tmWhoCard(tmui.ids[p]);r=tmui.kind?"Moves":"Pick";break;
 case T_SET:
  header("ADD TO TEAM");tmCard(tmui.first,21);
  if(a->id){tmClipped(60,"REPLACE",IVORY);tmClipped(72,species_name(a->id),SUN);}
  tmHighlight(90,p?"CANCEL":"SAVE MEMBER");r="Pick";break;
 case T_LEVEL:header("LEVEL");tmCard(a->id,25);
  if(p)snprintf(b,sizeof b,"LV %d",p);else strcpy(b,"UNSET");
  text(-1,66,b,2,SUN);tmClipped(90,"HOLD L TO SCROLL",TEAL);r="Save";break;
 case T_REMOVE:header("REMOVE MEMBER");tmCard(a->id,27);tmHighlight(80,p?"REMOVE":"KEEP");r="Pick";break;
 case T_MOVES:header(species_name(a->id));
  for(int i=0;i<4;i++){
   const char *n=a->move[i]?tmMove(a->move[i]):"ADD MOVE";
   if(i==p)tmHighlight(26+20*i,n);else tmClipped(26+20*i,n,IVORY);
  }
  r="Edit";break;
 case T_MOVESLOT:{
  static const char *const names[]={"Find by Name","Filter by Type","Learnset","Move Details","Clear Slot"};
  tmListDraw("MOVE SLOT",names);break;
 }
 case T_MOVE_HOME:{
  static const char *const names[]={"Find by Name","Browse by Type","By Pokemon","Change Game"};
  tmListDraw("MOVE DEX",names);break;
 }
 case T_FILTER:tmTitle("PICK TYPE");
  tmClipped(39,types[(p+tmui.v.n-1)%tmui.v.n],IVORY);tmHighlight(58,types[p]);tmClipped(77,types[(p+1)%tmui.v.n],IVORY);break;
 case T_LIST:{
  int id=tmui.ids[p],type=tmStat(id)[0];
  tmTitle(tmui.kind==3?"LEARNSET":"MOVE DEX");
  if(tmui.kind==3)tmClipped(33,species_name(tmui.id),IVORY);
  linepair(tmMove(id),49,SUN);tmClipped(72,type<18?types[type]:"???",TEAL);
  if(tmui.kind==3){tmMethod(b,tmui.method[p],tmui.level[p],id);tmClipped(87,b,IVORY);}
  break;
 }
 case T_DETAILS:tmDrawStats(tmui.move);break;
 case T_LEARNERS:
  header("CAN LEARN");tmWhoCard(tmui.ids[p]);tmClipped(88,tmMove(tmui.move),TEAL);r="How";break;
 case T_METHODS:
  header("LEARN BY");tmCard(tmui.moveFor,22);tmClipped(63,tmMove(tmui.move),IVORY);
  tmWays(tmui.moveFor,p,b);tmHighlight(82,b);r="Back";break;
 case T_COVER:{
  tmTitle("TYPE REPORT");tmHighlight(36,types[p]);
  int weak=tmWeak(p,-1),covered=tmCoverage(p,-1);
  snprintf(b,sizeof b,"%d WEAK TO IT",weak);tmClipped(54,b,weak>=2?RED:IVORY);
  snprintf(b,sizeof b,"%d CAN HIT HARD",covered);tmClipped(67,b,covered?TEAL:SUN);
  tmClipped(82,weak>=2?"FIND A RESIST":"FIND A COUNTER",TEAL);r="Picks";break;
 }
 case T_GYMS:{
  tmTitle("GYM HELP");int n=tmGyms();
  if(p<n){
   const uint8_t *g=tmGym(p);
   tmHighlight(36,tmLeader(p));
   for(int i=0;i<g[4];i++)miniature(word(g+5+i*5),2+i*(90/(g[4]>1?g[4]-1:1)),49);
   tmClipped(91,"HOLD R TO ASK",IVORY);
  }else{
   tmClipped(49,n?"TEAM SETTINGS":"NO GYMS HERE",IVORY);
   tmHighlight(68,p==n?"SET PROGRESS":"CHANGE GAME");
  }break;
 }
 case T_PROGRESS:tmTitle("PROGRESS");
  if(playing==39){tmClipped(47,"EARLY FIELDLANDS",SUN);tmClipped(64,"NO BADGES HERE",IVORY);r="Back";break;}
  if(playing==47){tmHighlight(49,p?"MISSION 5 ON":"MISSION 3 / 4");tmClipped(74,p?"WILD ZONES 1 TO 6":"WILD ZONE 1",SUN);r="Save";break;}
  text(-1,38,tmGroup()==17||tmGroup()==18?"KAHUNAS":"BADGES",1,TEAL);
  snprintf(b,sizeof b,"%d / %d",p,tmStages());text(-1,52,b,2,SUN);
  tmClipped(78,"LIMIT LOCAL PICKS",IVORY);tmClipped(90,"IN GUIDE ORDER",TEAL);r="Save";break;
 case T_ENEMY:{
  TmNeed v=tmTarget(tmui.leader,p);header(tmLeader(tmui.leader));miniature(v.target,48,19);
  tmClipped(54,species_name(v.target),SUN);snprintf(b,sizeof b,"LEVEL %d",v.level);tmClipped(66,b,IVORY);
  snprintf(b,sizeof b,"%s%s%s",types[v.type],v.risk==255?"":"/",v.risk==255?"":types[v.risk]);tmClipped(79,b,TEAL);
  if(tmLevitates(v.target))tmClipped(90,"NO GROUND",SUN);
  r="Counter";break;
 }
 case T_PLAN:header("TEAM PICK");tmDrawPick(tmui.best,false);tmHighlight(90,p?"BACK TO LEADER":"LOCAL PICKS");break;
 case T_WILD:header("LOCAL PICKS");tmDrawPick(tmOptions[p],true);r="Back";break;
 case T_INFO:
  if(tmui.way){
   header("EFFECT");tmClipped(21,tmMove(tmui.move),SUN);
   int n=tmEffectRows(NULL,0);
   for(int i=0;i<5&&p*5+i<n;i++){tmEffectRows(b,p*5+i);tmClipped(36+i*12,b,IVORY);}
  }else{
   static const char *const help[3][5]={
    {"6 SLOTS PER GAME","EDIT EACH MEMBER","ADD ITS MOVES","AND CURRENT LEVEL","2R GOES BACK"},
    {"TYPE REPORT USES","EQUIPPED ATTACKS","CHECK WEAKNESSES","SET BADGE PROGRESS","FOR LOCAL PICKS"},
    {"OPEN GYM HELP","HOLD R AND NAME","A LEADER. PICK A","FOE FOR A PLAN.","BASE FORMS ONLY"}};
   header("TEAM HELP");for(int i=0;i<5;i++)tmClipped(28+13*i,help[p][i],i?IVORY:SUN);
  }
  r="Back";break;
 }
 tmPageBar(l,r);
}
