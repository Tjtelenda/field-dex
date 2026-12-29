#pragma once
// The PC is a view over the existing member array. No resident is copied,
// minted or erased. Only confirmation changes the seat map.
static struct {
 int mode,slot,out,in,count,active,cursor,span,z;
 bool direct;
} pc;

static bool pcEligible(int i){
 if(i<1||i>colony.used||(unsigned)pc.z>=8)return false;
 Individual *p=&colony.member[i];
 if((((p->flags&224)==32||(p->flags&224)==96))||!p->serial||!p->species||p->species>1025||nativeArea[p->species]!=pc.z||wlAway(p))return false;
 for(int k=0;k<3;k++)if(colony.home[pc.z][k]==i)return false;
 return true;
}
static bool pcSeated(int k){
 return (unsigned)pc.z<8&&(unsigned)k<3&&colony.home[pc.z][k]&&!wlAwaySlot(pc.z,k);
}
static int pcIndex(void){
 if(garden.depth==PC_DEPOSIT)return pcSeated(pc.slot)?colony.home[pc.z][pc.slot]:0;
 if(garden.depth==PC_CONFIRM)return pc.in?pc.in:pc.out;
 int nth=pc.cursor;
 if(nth>=pc.count)return 0;
 for(int i=colony.used;i>0;i--)if(pcEligible(i)&&nth--==0)return i;
 return 0;
}
// Decimal grouping limits browsing to at most three levels, ten choices each.
static int pcSpan(void){return pc.count>100?100:pc.count>10?10:1;}
static int pcEnd(void){int e=pc.cursor+pc.span;return e<pc.count?e:pc.count;}
static void pcOpen(void){
 if((unsigned)garden.z>=8)return;
 pc=(__typeof__(pc)){.slot=-1,.z=garden.z};
 for(int k=0;k<3;k++)if(pcSeated(k))pc.active++;
 for(int i=colony.used;i>0;i--)if(pcEligible(i))pc.count++;
 pc.span=pcSpan();
 garden.depth=PC_HOME;garden.focus=0;garden.tour=false;
 garden.wait=garden.cry=garden.singing=garden.flash=0;
}
static void pcNextSlot(void){
 for(int i=1;i<=3;i++){
  int k=(pc.slot+i)%3;
  if(pcSeated(k)){pc.slot=garden.focus=k;return;}
 }
 pc.slot=-1;garden.focus=0;
}
static void pcDepositSlot(int k){
 pcOpen();
 if(!pcSeated(k)||garden.z!=pc.z)return;
 pc.direct=true;pc.mode=1;pc.slot=garden.focus=k;
 pc.out=colony.home[pc.z][k];garden.depth=PC_CONFIRM;
}
static void pcBack(void){
 if(garden.depth==PC_HOME||pc.direct){
  int n=population(garden.z);
  garden.focus=pc.direct&&pc.slot>=0&&pc.slot<n?pc.slot:(n?n:1)+1;
  garden.depth=VISIT;pc.in=pc.out=0;return;
 }
 if(garden.depth==PC_CONFIRM){
  pc.in=0;
  garden.depth=pc.mode?PC_DEPOSIT:PC_WITHDRAW;
  if(pc.mode)pc.out=0;
  return;
 }
 if(garden.depth==PC_WITHDRAW){
  if(pc.span<pcSpan()){
   pc.span*=10;pc.cursor-=pc.cursor%pc.span;return;
  }
  if(pc.out){pc.out=0;garden.depth=PC_DEPOSIT;return;}
 }
 int mode=pc.mode;pcOpen();pc.mode=mode;
}
static void pcCommit(void){
 int z=pc.z;
 // Validate both identities and eligibility before touching any state.
 if(z!=garden.z||(unsigned)z>=8||(!pc.out&&!pc.in)||
    (pc.out&&(!pcSeated(pc.slot)||colony.home[z][pc.slot]!=pc.out))||
    (pc.in&&(!pcEligible(pc.in)||!residentIndex(colony.member[pc.in].species)))||
    (!pc.out&&population(z)>=3)){
  pcOpen();return;
 }
 int focus=0;
 if(pc.out&&pc.in){
  // Replace the exact seat. No transient vacancy or reshuffle of neighbours.
  settleCare();focus=pc.slot;
  colony.home[z][focus]=pc.in;
  homeIndex[z][focus]=residentIndex(colony.member[pc.in].species);
  attention[z][focus]=0;
 }else if(pc.out)offstage(z,pc.slot);
 else if(!seatMember(z,pc.in)){pcOpen();return;}
 if(pc.out&&colony.selected==pc.out)colony.selected=0;
 pending=true;garden.depth=VISIT;garden.focus=focus;
 garden.wait=garden.cry=garden.singing=garden.flash=0;
 if(pc.in)gardenCall(focus,false);
 pc.out=pc.in=0;
}
static void pcPress(bool yes){
 if(garden.depth==PC_HOME){
  if(!yes){pc.mode=(pc.mode+1)%3;return;}
  if(pc.mode==2){pcBack();return;}
  if(pc.mode==1||(pc.count&&population(pc.z)==3)){
   garden.depth=PC_DEPOSIT;pcNextSlot();
  }else garden.depth=PC_WITHDRAW;
 }else if(garden.depth==PC_DEPOSIT){
  if(!pc.active){if(yes)pcBack();return;}
  if(!yes){pcNextSlot();return;}
  pc.out=pcIndex();
  if(!pc.out){pcOpen();return;}
  if(pc.mode==1)garden.depth=PC_CONFIRM;
  else{garden.depth=PC_WITHDRAW;pc.cursor=0;pc.span=pcSpan();}
 }else if(garden.depth==PC_WITHDRAW){
  if(!pc.count){if(yes)pcBack();return;}
  if(!yes){
   int size=pc.span*10,start=pc.cursor/size*size;
   pc.cursor+=pc.span;
   if(pc.cursor>=pc.count||pc.cursor>=start+size)pc.cursor=start;
  }else if(pc.span>1)pc.span/=10;
  else{
   pc.in=pcIndex();
   if(pc.in)garden.depth=PC_CONFIRM;
   else pcOpen();
  }
 }else if(garden.depth==PC_CONFIRM){
  if(yes)pcCommit();else pcBack();
 }
}
