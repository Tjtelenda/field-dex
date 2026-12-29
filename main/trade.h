#pragma once
// Only reached after pocketInflate checks the exact English Blue build.
enum {BParty=0x2f2c,BBag=0x25c9};
static const char *const supply[]={"Potion","Antidote","Poke Ball","Great Ball","Escape Rope","Super Potion","Rare Candy"};
static const uint8_t itemCode[]={20,11,4,3,29,19,40};
static int dexNo(const uint8_t*c,int k){return k>0&&k<=190?c[(isYellow?0x410b0:266275)+k]:0;}
static int blueNo(const uint8_t*c,int id){for(int j=1;j<=190;j++)if(dexNo(c,j)==id)return j;return 0;}
static int be16read(const uint8_t*b){return b[0]*256+b[1];}
static void putBE(uint8_t*b,int n){b[0]=n>>8;b[1]=n;}
static const uint8_t* baseRow(const uint8_t*c,int id){return c+(id==151?(isYellow?0x39446:0x425b):230366+(id-1)*28);}
static int levelXP(int curve,int l){
 int cube=l*l*l;
 return l<=1?0:curve==3?6*cube/5-15*l*l+100*l-140:curve==4?4*cube/5:curve==5?5*cube/4:cube;
}
static void blueCheck(uint8_t*s){
 unsigned sum=0;for(int i=0x2598;i<0x3523;i++)sum+=s[i];s[0x3523]=255-sum;
}
static bool blueOK(const uint8_t*c,const uint8_t*s){
 unsigned sum=0;for(int i=0x2598;i<=0x3523;i++)sum+=s[i];
 const uint8_t*p=s+BParty,*b=s+BBag;
 if((sum&255)!=255||!*p||*p>6||p[1+*p]!=255||*b>20||b[1+2**b]!=255)return false;
 for(int i=0;i<*p;i++){
  const uint8_t*m=p+8+44*i;
  if(!dexNo(c,*m)||*m!=p[i+1]||!m[33]||m[33]>100)return false;
 }
 if(roster.count&&(memcmp(roster.owner,s+0x2598,11)||memcmp(roster.owner+11,s+0x2605,2)))return false;
 for(int j=0;j<roster.count;j++){
  Visitor*v=roster.pal+j;
  if(!v->slot||v->slot>colony.used||!((colony.member[v->slot].flags&224)==64)||colony.member[v->slot].species!=dexNo(c,*v->mon))return false;
 }
 return true;
}
static int bluePrice(const uint8_t*s,int id){
 int i=(id-1)/8,mask=1<<((id-1)%8);
 return s[0x25a3+i]&mask?4:s[0x25b6+i]&mask?8:12;
}
static int blueCap(const uint8_t*s){
 int n=s[BParty],a[6];
 for(int i=0;i<n;i++){
  a[i]=s[BParty+41+i*44];
  for(int j=i;j&&a[j]<a[j-1];j--){int tmp=a[j];a[j]=a[j-1];a[j-1]=tmp;}
 }
 return capi(a[(n-1)/2],5,10+5*__builtin_popcount(s[0x2602]));
}
static const uint8_t *evoList(const uint8_t*c,int k){
 int a=(isYellow?0x3b1e5:0x3b05c)+(k-1)*2;return c+0x38000+((c[a]+256*c[a+1])&16383);
}
static int arriveMin(const uint8_t*c,int id){
 int idx=blueNo(c,id);
 for(int k=1;k<=190;k++)if(dexNo(c,k)){
  for(const uint8_t*q=evoList(c,k);*q;q+=*q==2?4:3)
   if(q[*q==2?3:2]==idx)return *q==1?q[1]:5;
 }
 return 2;
}
static void adjustBlue(uint8_t*m,const uint8_t*b,int lv,int xp){
 int dv[]={((m[27]&16)>>1)|((m[27]&1)<<2)|((m[28]&16)>>3)|(m[28]&1),m[27]>>4,m[27]&15,m[28]>>4,m[28]&15};
 int hp=be16read(m+1),oldMax=be16read(m+34);
 m[33]=m[3]=lv;m[14]=xp>>16;putBE(m+15,xp);
 for(int i=0;i<5;i++){
  int ev=be16read(m+17+2*i),r=0;while(r<255&&r*r<ev)r++;
  int v=(2*(b[1+i]+dv[i])+r/4)*lv/100+(i?5:10+lv);
  putBE(m+34+2*i,v);
  if(!i)putBE(m+1,!oldMax?v:hp?capi(hp+v-oldMax,1,v):0);
 }
}
typedef int (*MovePick)(uint8_t*,int);
static bool learnBlue(const uint8_t*c,uint8_t*m,int old,MovePick pick){
 const uint8_t*q=evoList(c,*m);
 while(*q)q+=*q==2?4:3;
 for(q++;*q&&*q<=m[33];q+=2){
  int move=q[1];if(*q<=old||!move||memchr(m+8,move,4))continue;
  int j=0;while(j<4&&m[8+j])j++;
  if(j==4){
   if(pick){j=pick(m,move);if(j<0)return false;if(j>=4)continue;}
   else{memmove(m+8,m+9,3);memmove(m+29,m+30,3);j=3;}
  }
  m[8+j]=move;m[29+j]=c[0x38005+(move-1)*6];
 }
 return true;
}
static void createBlue(const uint8_t*c,const uint8_t*s,int slot,int lv,Visitor*v){
 Individual*p=&colony.member[slot];int id=p->species,k=blueNo(c,id);
 const uint8_t*b=baseRow(c,id);
 memset(v,0,sizeof *v);uint8_t*m=v->mon;
 *m=k;memcpy(m+5,b+6,3);memcpy(m+8,b+15,4);
 memcpy(m+12,s+0x2605,2);putBE(m+27,birthMix(p->serial^book.seed));
 for(int j=0;j<4;j++)if(m[8+j])m[29+j]=c[0x38005+(m[8+j]-1)*6];
 memcpy(v->ot,s+0x2598,11);memcpy(v->name,c+(isYellow?0xe8000:0x1c21e) +(k-1)*10,10);v->name[10]=0x50;
 const char*name=nickname(slot);
 if(*name){
  memset(v->name,0x50,11);
  for(int i=0;i<10&&name[i];i++){
   int x=name[i];if(x>='a'&&x<='z')x-=32;
   v->name[i]=x>='A'&&x<='Z'?x-'A'+128:x>='0'&&x<='9'?x-'0'+246:x=='-'?0xe3:127;
  }
 }
 adjustBlue(m,b,lv,levelXP(b[19],lv));learnBlue(c,m,0,NULL);
}
static int guestAt(int slot){
 for(int j=0;j<roster.count;j++)if(roster.pal[j].slot==slot)return j;
 return -1;
}
static int travelLevel(const uint8_t*s,int slot){
 Individual*p=&colony.member[slot];
 return ((p->flags&224)==64)?lifeLevel(p):capi(lifeLevel(p),2,blueCap(s));
}
static int spareVisitor(void){
 for(int i=1;i<=colony.used;i++)if((colony.member[i].flags&224)==96)return i;
 return colony.used+labCount()+unclaimedGuests()<MAX_PARTNERS?colony.used+1:0;
}
static int bagRow(const uint8_t*s,int k){
 const uint8_t*b=s+BBag;
 for(int i=0;i<*b;i++)if(b[1+2*i]==itemCode[k])return b[2+2*i]<99?i:-1;
 return *b==20?-1:*b;
}
enum {TO_ZONE,TO_BLUE,SUPPLIES};
static const char* tradeBlock(const uint8_t*c,const uint8_t*s,int dir,int k){
 if((extras.trade.visitors+extras.trade.visitorsY+extras.trade.visitorsR>TR_VISITORS))return "RETURN GUESTS FIRST";
 if(storageFault||!blueOK(c,s))return "CHECK GAME SAVE";
 const uint8_t*p=s+BParty;
 if(dir==SUPPLIES){
  if((unsigned)k>=7||!extras.trade.gift[k])return "NO DELIVERY";
  return bagRow(s,k)<0?"MAKE BAG SPACE":NULL;
 }
 if(dir==TO_ZONE){
  if((unsigned)k>=*p||*p<=1)return "KEEP ONE PARTNER";
  if(roster.count>=5||!spareVisitor())return "NO VISITOR SPACE";
  if(!residentIndex(dexNo(c,p[k+1])))return "NO SAFARI AREA";
  for(int i=0;i<*p;i++)if(i!=k&&be16read(p+9+44*i))return NULL;
  return "KEEP ONE FIT PAL";
 }
 if(dir!=TO_BLUE||k<1||k>colony.used)return "NO PARTNER";
 Individual*u=&colony.member[k];int id=u->species;
 if(!id||id>151||(((u->flags&224)==32||(u->flags&224)==96))||k==pendingHatch)return "NOT AVAILABLE";
 if(wlAway(u))return "RECALL FROM WATCH";
 if(*p>=6)return "PARTY FULL";
 if((u->flags&224)==64)return guestAt(k)>=0?NULL:"ORIGINAL GAME ONLY";
 if((id>=144&&id<=146)||id>=150)if(s[0x2602]!=255||bluePrice(s,id)!=4)return "8 BADGES + OWNED";
 if(travelLevel(s,k)<arriveMin(c,id))return "LEVEL TOO LOW";
 return extras.trade.stamps<bluePrice(s,id)?"NEED MORE STAMPS":NULL;
}
static bool tradeApply(const uint8_t*c,uint8_t*s,int dir,int k,MovePick pick){
 if(tradeBlock(c,s,dir,k))return false;
 uint8_t*p=s+BParty;
 if(dir==SUPPLIES){
  uint8_t*b=s+BBag;int i=bagRow(s,k);
  if(i==*b){b[1+2*i]=itemCode[k];b[2+2*i]=0;b[3+2*i]=255;(*b)++;}
  b[2+2*i]++;extras.trade.gift[k]--;
 }else if(dir==TO_ZONE){
  int slot=spareVisitor(),id=dexNo(c,p[1+k]);
  memcpy(roster.owner,s+0x2598,11);memcpy(roster.owner+11,s+0x2605,2);
  Visitor*v=&roster.pal[roster.count++];v->slot=slot;
  memcpy(v->mon,p+8+44*k,44);memcpy(v->ot,p+272+11*k,11);memcpy(v->name,p+338+11*k,11);
  for(int j=k;j<*p-1;j++){
   p[1+j]=p[2+j];memcpy(p+8+j*44,p+52+j*44,44);
   memcpy(p+272+j*11,p+283+j*11,11);memcpy(p+338+j*11,p+349+j*11,11);
  }
  p[(*p)--]=255;memset(p+8+44**p,0,44);memset(p+272+11**p,0,11);memset(p+338+11**p,0,11);
  if(slot>colony.used)colony.used=slot;
  Individual*u=&colony.member[slot];*u=makeLife(id,0x50000000u+lastSeq+1);u->flags=64;
  u->xp=(v->mon[33]-1)*lifeUnit(u);
  memset(dexProfile.nick[slot-1],0,NICK_WIDTH);
  seatMember(nativeArea[id],slot);
 }else{
  Individual*u=&colony.member[k];int id=u->species,lv=travelLevel(s,k),g=guestAt(k);
  Visitor v;
  if(g>=0){
   v=roster.pal[g];uint8_t*m=v.mon;int old=m[33];
   if(lv<old)return false;
   if(lv>old){
    const uint8_t*b=baseRow(c,id);adjustBlue(m,b,lv,levelXP(b[19],lv));
    if(!learnBlue(c,m,old,pick))return false;
   }
   roster.pal[g]=roster.pal[--roster.count];memset(&roster.pal[roster.count],0,sizeof v);
  }else{
   createBlue(c,s,k,lv,&v);extras.trade.stamps-=bluePrice(s,id);
  }
  int i=(*p)++;p[i+1]=v.mon[0];p[i+2]=255;
  memcpy(p+8+44*i,v.mon,44);memcpy(p+272+11*i,v.ot,11);memcpy(p+338+11*i,v.name,11);
  for(int j=0;j<2;j++)s[0x25a3+j*19+(id-1)/8]|=1<<((id-1)%8);
  for(int z=0;z<8;z++)for(int h=0;h<3;h++)if(colony.home[z][h]==k)offstage(z,h);
  if(colony.selected==k)colony.selected=0;
  if(colony.last==k)colony.last=0;
  u->flags|=32;
 }
 blueCheck(s);TR_VISITORS=roster.count;
 return true;
}
static bool tradeCommit(uint8_t*s){
 if(!++TR_TX)TR_TX++;
 tradeStage=true;bool ok=storeCart(s,0);tradeStage=false;
 if(!ok||!journalAppend()){storageFault=true;return false;}
 pending=false;return tradeMark(RAM_BASE+65536*pocketSlot);
}
