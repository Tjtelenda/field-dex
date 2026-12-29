#pragma once
// Birth identity drives likes, never species or position. Evolution keeps a
// personality. Seating and deposits do not renumber the colony's member slots.
enum { PAL_LAZY,PAL_CURIOUS,PAL_SOCIAL,PAL_PLAYFUL,PAL_TIMID,PAL_ADVENTURE,PAL_HUNGRY,PAL_KINDS };
static unsigned palRoll(const Individual *p){
 return birthMix(book.seed^birthMix(p->serial)^0x375c479u);
}
static int natureOf(const Individual *p){return palRoll(p)%PAL_KINDS;}
static bool adventurous(const Individual *p){return natureOf(p)==PAL_ADVENTURE;}
static int palFood(const Individual *p){return (palRoll(p)>>5)%5;}
static int palGame(const Individual *p){return (palRoll(p)>>10)%6;}
static int palDecor(const Individual *p){return 1+(palRoll(p)>>15)%6;}
static int palPlace(const Individual *p){return (palRoll(p)>>23)%3;}
static int palHour(const Individual *p){return (palRoll(p)>>20)%4;}
// 48 in-game minutes per light cycle. No RTC setting or network required.
static int dayPart(void){return book.tides/12%4;}
static void palBond(Individual *p,int n){
 if(n>0&&p->bond<255){p->bond=capi(p->bond+n,0,255);pending=true;}
}
// 960 discovery flags, 768 unordered pairs, 64 bytes for encounter state.
// Explicit little-endian access, no packed or unaligned references.
enum { PAL_PAIRS=768,PAL_END=960+PAL_PAIRS*4,PAL_FOOD=1,PAL_GAME=2,PAL_TOY=4,PAL_HOUR=8,PAL_PLACE=16 };
_Static_assert(MAX_PARTNERS==960&&sizeof(extras.social)>=PAL_END+4,"habitat profile size");
static uint32_t palGet(int off){
 const uint8_t *a=extras.social+off;
 return a[0]|(a[1]<<8)|(a[2]<<16)|((uint32_t)a[3]<<24);
}
static void palPut(int off,uint32_t w){
 if(palGet(off)==w)return;
 for(int j=0;j<4;j++)extras.social[off+j]=(uint8_t)(w>>(8*j));
 pending=true;
}
static bool palSeen(int slot,int bit){
 return slot>0&&slot<=colony.used&&(extras.social[slot-1]&bit);
}
static void palLearn(int slot,int bit){
 if(slot<1||slot>colony.used||palSeen(slot,bit))return;
 extras.social[slot-1]|=bit;pending=true;
}
static void socialGame(Individual *p,int mode){
 if(mode==palGame(p)&&!palSeen(colony.selected,PAL_GAME)){
  palLearn(colony.selected,PAL_GAME);palBond(p,1);
 }
}
static void palGrow(int a,int b,int points);
static void socialCare(int z,int k,int action){
 int slot=colony.home[z][k];
 if(!slot)return;
 const Individual *p=atHome(z,k);
 if(action==2)palLearn(slot,PAL_PLACE);
 if(dayPart()==palHour(p))palLearn(slot,PAL_HOUR);
 if(action==1&&4u*p->age[1]>=lifeTable[p->species][3]){
  for(int j=0;j<3;j++)if(j!=k&&colony.home[z][j]&&!wlAwaySlot(z,j))
   palGrow(slot,colony.home[z][j],natureOf(p)==PAL_PLAYFUL?6:4);
 }
 if(action==1&&progress.decor[z]==palDecor(p))palLearn(slot,PAL_TOY);
}
// Pair key = two 10-bit, 1-based member slots. Affinity is in bits 20..27.
// Gift claimed is bit 28. A full table recycles the weakest dormant pairing.
static int palPair(int a,int b,bool grow){
 if(a>b){int tmp=a;a=b;b=tmp;}
 if(a==b||a<1||b>colony.used)return -1;
 unsigned pair=(unsigned)a+((unsigned)b<<10);
 int best=-1,weakest=256;
 for(int i=960;i<PAL_END;i+=4){
  unsigned w=palGet(i),key=w&0xfffff;
  if(key==pair)return i;
  if(!w)return grow?i:-1;
  int score=(w>>20)&255;
  if(grow&&score<weakest){
   int l=key&1023,r=key>>10;
   if(l<1||r>colony.used||l>=r||storedInPC(&colony.member[l])||storedInPC(&colony.member[r])||
      nativeArea[colony.member[l].species]!=nativeArea[colony.member[r].species]){
    best=i;weakest=score;
   }
  }
 }
 return best;
}
static int palScore(int a,int b){
 int i=palPair(a,b,false);
 return i<0?0:(int)(palGet(i)>>20)&255;
}
static void palGrow(int a,int b,int points){
 if(points<=0)return;
 if(a>b){int tmp=a;a=b;b=tmp;}
 int i=palPair(a,b,true);if(i<0)return;
 unsigned key=(unsigned)a+((unsigned)b<<10),w=palGet(i);
 if((w&0xfffff)!=key)w=key;
 int score=(w>>20)&255;
 int total=capi(score+points,0,255);
 if(total>=36&&!(w&(1u<<28))){
  // Friends exchange a gift once. Both benefit, including retired residents.
  palBond(&colony.member[a],2);palBond(&colony.member[b],2);
  w|=1u<<28;
 }
 palPut(i,key+((unsigned)total<<20)+(w&(1u<<28)));
}
static void socialTime(int minutes){
 if(minutes<=0)return;
 int beats=((int)(book.tides%30)+minutes)/30;
 if(!beats)return;
 for(int z=0;z<8;z++)for(int k=0;k<3;k++){
  int a=colony.home[z][k];if(!a||wlAwaySlot(z,k))continue;
  const Individual *p=atHome(z,k);
  if(progress.decor[z]==palDecor(p))palLearn(a,PAL_TOY);
  for(int j=k+1;j<3;j++){
   int b=colony.home[z][j];if(!b||wlAwaySlot(z,j))continue;
   int u=natureOf(p),v=natureOf(atHome(z,j));
   int rate=2+(u==PAL_SOCIAL)+(v==PAL_SOCIAL)-(u==PAL_TIMID||v==PAL_TIMID);
   palGrow(a,b,beats*rate);
  }
 }
}
