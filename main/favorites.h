#pragma once
// Four shelves of 32. A companion is identified by slot AND serial so an
// evolution keeps the pin, while a replacement can never inherit one.
enum { PIN_DEX,PIN_GUIDE,PIN_MEMBER,PIN_PLACE,PIN_KINDS,PIN_MAX=32 };
typedef struct {uint32_t serial;uint16_t id,sub;uint8_t title,full,reserved[2];} BookmarkPin;
_Static_assert(sizeof(BookmarkPin)*PIN_MAX*PIN_KINDS==sizeof extras.pins,"pin budget");
static const char *const pinTitles[]={"Pokemon","Guides","Companions","Locations"};
static struct {int kind,pos,depth,tab;} pinShelf;
static BookmarkPin pinGet(int kind,int i){
 BookmarkPin pin={0};
 if((unsigned)kind<PIN_KINDS&&(unsigned)i<PIN_MAX)memcpy(&pin,extras.pins+(kind*PIN_MAX+i)*sizeof pin,sizeof pin);
 return pin;
}
static int pinCount(int kind){
 int n=0;while(n<PIN_MAX&&pinGet(kind,n).id)n++;
 return n;
}
static int pinIndex(int kind,BookmarkPin p){
 for(int j=0;j<PIN_MAX;j++){
  BookmarkPin q=pinGet(kind,j);
  if(!q.id)break;
  if(q.serial==p.serial&&q.id==p.id&&q.title==p.title&&q.sub==p.sub&&q.full==p.full)return j;
 }
 return -1;
}
static void togglePin(int kind,BookmarkPin p){
 if(!p.id)return;
 int i=pinIndex(kind,p),n=pinCount(kind);
 uint8_t *s=extras.pins+kind*PIN_MAX*sizeof p;
 if(i>=0){
  memmove(s+i*sizeof p,s+(i+1)*sizeof p,(n-i-1)*sizeof p);
  memset(s+(n-1)*sizeof p,0,sizeof p);notify="REMOVED";
 }else{
  if(n==PIN_MAX){notify="32 PINS / FULL";return;}
  memmove(s+sizeof p,s,n*sizeof p);memcpy(s,&p,sizeof p);notify="PINNED";
 }
 prefDirty=true;
}
static BookmarkPin memberPin(int slot){
 if(!slot)slot=colony.selected;
 if(slot<=0||slot>colony.used)return (BookmarkPin){0};
 return (BookmarkPin){.id=slot,.serial=colony.member[slot].serial};
}
static bool isMemberPinned(int slot){return pinIndex(PIN_MEMBER,memberPin(slot))>=0;}
static void toggleMember(int slot){togglePin(PIN_MEMBER,memberPin(slot));}
static int currentPin(int from,BookmarkPin *p){
 *p=(BookmarkPin){0};
 if(from==11&&areaRow()>=0){p->title=game;p->id=number;p->sub=locationIndex;return PIN_PLACE;}
 if(from==READER&&reader.mode==READ_PAGE){
  p->id=reader.ch+1;p->sub=reader.leaf;p->title=game;p->full=reader.full;return PIN_GUIDE;
 }
 if(from>=0&&from<=4){p->id=number;return PIN_DEX;}
 return -1;
}
static bool pinAction(int from,bool toggle){
 BookmarkPin p;int kind=currentPin(from,&p);if(kind<0)return false;
 if(toggle)togglePin(kind,p);
 return pinIndex(kind,p)>=0;
}
static bool pinValid(int k,BookmarkPin p){
 if(!p.id)return false;
 if(k==PIN_MEMBER)return p.id<=colony.used&&p.serial&&p.serial==colony.member[p.id].serial;
 if(k==PIN_DEX)return p.id<=1025;
 if(!p.title||p.title>53)return false;
 if(k==PIN_GUIDE){
  const Edition *e=&editions[p.title-1];
  return p.id<=e->n&&p.sub<e->chapters[p.id-1].count&&p.full<=1;
 }
 return p.id<=1025;
}
static void pinsOpen(void){memset(&pinShelf,0,sizeof pinShelf);page=PIN_VIEW;}
static void pinsKey(int k){
 int kind=pinShelf.kind,n=pinCount(kind);
 if(!pinShelf.depth){
  if(k==3)page=HOME;
  else if(k==1)pinShelf.kind=(kind+1)%PIN_KINDS;
  else{pinShelf.pos=0;pinShelf.depth=1;}
  return;
 }
 if(k==3){pinShelf.depth--;return;}
 if(!n){pinShelf.depth=0;return;}
 BookmarkPin p=pinGet(kind,pinShelf.pos);
 if(pinShelf.depth==1){
  if(k==1){pinShelf.pos=(pinShelf.pos+1)%n;return;}
  pinShelf.depth=2;pinShelf.tab=0;return;
 }
 if(pinShelf.depth==3){
  if(k==1)pinShelf.tab=(pinShelf.tab+1)%inspectPages(&colony.member[p.id]);
  else pinShelf.depth=1;
  return;
 }
 if(k==1){pinShelf.tab^=1;return;}
 if(pinShelf.tab){togglePin(kind,p);pinShelf.depth=1;pinShelf.pos=0;return;}
 if(!pinValid(kind,p)){notify="PIN UNAVAILABLE";return;}
 if(kind==PIN_MEMBER){pinShelf.depth=3;pinShelf.tab=0;return;}
 if(kind==PIN_DEX){enter(p.id);return;}
 // A saved place is a temporary view. Never overwrite Currently Playing.
 game=p.title;
 if(kind==PIN_PLACE){enter(p.id);int r=areaRow();locationIndex=r>=0&&p.sub<ranges[r].count?p.sub:0;page=11;return;}
 readerMenu(p.full);readHere(p.id-1,p.sub);
}
static void pinsDraw(int t){
 int k=pinShelf.kind,n=pinCount(k);char buf[48];
 header("FAVORITES");
 if(!pinShelf.depth){
  for(int j=0;j<4;j++){
   bool on=j==k;int y=27+21*j;
   rect(4,y-4,120,16,on?SUN:DIM);
   text(10,y,pinTitles[j],1,on?BG:IVORY);
   snprintf(buf,sizeof buf,"%2d",pinCount(j));text(105,y,buf,1,on?BG:TEAL);
  }
  text(-1,103,"2R HOME",1,TEAL);keysBar("Next","Open");return;
 }
 if(!n){
  const char *hint[]={"DEX / 2R / PIN","GUIDE PAGE / 2R","STATUS / FAVORITE","CATCH PAGE / 2R"};
  text(-1,32,pinTitles[k],1,SUN);text(-1,56,"NO PINS YET",1,IVORY);text(-1,79,hint[k],1,TEAL);
  keysBar("Back","Back");return;
 }
 BookmarkPin p=pinGet(k,pinShelf.pos);
 if(pinShelf.depth==3){inspectDraw(p.id,pinShelf.tab);keysBar("Next","Back");return;}
 snprintf(buf,sizeof buf,"%s %d/%d",pinTitles[k],pinShelf.pos+1,n);header(buf);
 if(!pinValid(k,p))text(-1,47,"UNAVAILABLE",1,SUN);
 else if(k==PIN_GUIDE){
  text(-1,27,games[p.title-1].name,1,TEAL);text(-1,46,editions[p.title-1].chapters[p.id-1].name,1,SUN);
  snprintf(buf,sizeof buf,"%s PAGE %d",p.full?"FULL":"QUICK",p.sub+1);text(-1,65,buf,1,IVORY);
 }else{
  int id=k==PIN_MEMBER?colony.member[p.id].species:p.id;
  encounter(id,64,50,t,1);text(-1,55,k==PIN_MEMBER?memberName(p.id):species_name(id),1,SUN);
  if(k==PIN_PLACE){
   for(int j=0;j<sizeof ranges/sizeof *ranges;j++)if(ranges[j].game==p.title&&ranges[j].species==p.id&&p.sub<ranges[j].count){
    snprintf(buf,sizeof buf,"%.20s",labels[spots[ranges[j].start+p.sub][0]]);text(-1,69,buf,1,TEAL);break;}
   text(-1,81,games[p.title-1].name,1,IVORY);
  }else if(k==PIN_MEMBER){
   const Individual *q=&colony.member[p.id];
   snprintf(buf,sizeof buf,"LV %d / %s",lifeLevel(q),wlAway(q)?"ON WATCH":storedInPC(q)?"PC":"SAFARI ZONE");text(-1,71,buf,1,TEAL);
  }else{snprintf(buf,sizeof buf,"NO. %04u",id);text(-1,71,buf,1,TEAL);}
 }
 if(pinShelf.depth==2){rect(4,94,120,14,SUN);text(-1,97,pinShelf.tab?"REMOVE PIN":"OPEN",1,BG);keysBar("Change","Select");}
 else{text(-1,99,"2R BACK",1,TEAL);keysBar("Next","Menu");}
}
static void setupPins(void){
 pinPartner=toggleMember;partnerPinned=isMemberPinned;pinCurrent=pinAction;
 openPins=pinsOpen;drawPins=pinsDraw;keyPins=pinsKey;
}
