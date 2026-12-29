#pragma once
static void pcName(int index,int y){
 const Individual *p=&colony.member[index];
 if(raised(p))raisedStar(50-3*(int)strlen(memberName(index)),y-1);
 pr(y,raised(p)?SUN:IVORY,"%.16s",memberName(index));
}
static void drawPC(int z){
 int depth=garden.depth;
 if(depth==PC_HOME){
  header("SAFARI ZONE PC");pr(22,TEAL,"%.19s",gardenName[z]);
  const char *menu[]={"Withdraw","Deposit","Back to area"};
  for(int j=0;j<3;j++){
   int y=41+j*18;
   if(j==pc.mode)rect(9,y-4,110,15,SUN);
   text(-1,y,menu[j],1,j==pc.mode?BG:IVORY);
  }
  pr(99,TEAL,"%d IN PC / %d HOME",pc.count,population(z));keysBar("Next","Select");return;
 }
 if(depth==PC_DEPOSIT){
  if(!pc.active){
   header("PC / DEPOSIT");pr(49,SUN,"NO ONE AVAILABLE");pr(70,IVORY,"%s",population(z)?"RETURN FROM WALK":"AREA EMPTY");
   keysBar("","Back");return;
  }
  rect(0,0,128,128,BG);vista(z,tr.tick);clearing(z,tr.tick);
  rect(0,0,128,17,BG);pr(5,SUN,"%s",pc.mode?"DEPOSIT WHO?":"FULL / SWAP WHO?");
  rect(0,98,128,17,BG);pcName(colony.home[z][pc.slot],103);keysBar("Next","Pick");return;
 }
 if(depth==PC_WITHDRAW){
  header("PC / WITHDRAW");
  if(!pc.count){pr(40,SUN,"NO LOCAL RESIDENTS");pr(60,TEAL,"%.19s",gardenName[z]);pr(81,IVORY,"CHECK OTHER AREAS");keysBar("","Back");return;}
  int in=pcIndex();
  if(pc.span>1){
   pr(24,TEAL,"%.19s",gardenName[z]);pr(42,SUN,"%d-%d OF %d",pc.cursor+1,pcEnd(),pc.count);
   pcName(in,62);pr(79,IVORY,"AND %d MORE",pcEnd()-pc.cursor-1);pr(99,TEAL,"HOLD TO GO BACK");
   keysBar("Next","Open");return;
  }
  Individual *p=&colony.member[in];
  residentTint(p->species,27,52,tr.tick/10%2,1,p->flags&1);
  if(p->flags&1)twinkle(8,24,3,TEAL);
  char s[18];snprintf(s,sizeof s,"%d / %d",pc.cursor+1,pc.count);text(52,24,s,1,TEAL);
  snprintf(s,sizeof s,"ID %03d",in);text(52,36,s,1,IVORY);
  snprintf(s,sizeof s,"LEVEL %d",lifeLevel(p));text(52,48,s,1,SUN);
  editionTag(49,53,p->species);
  pcName(in,65);pr(79,IVORY,"BOND %d",p->bond);
  pr(98,raised(p)?SUN:TEAL,"%s",raised(p)?"RAISED / NO MORE XP":"HOLD TO GO BACK");keysBar("Next","Pick");return;
 }
 header(pc.out&&pc.in?"PC / SWAP":pc.out?"PC / DEPOSIT":"PC / WITHDRAW");
 int a=pc.out?pc.out:pc.in;
 Individual *p=&colony.member[a];residentTint(p->species,64,46,0,1,p->flags&1);pcName(a,50);
 if(pc.out&&pc.in){pr(64,TEAL,"SWAP FOR");pcName(pc.in,78);}
 else pr(72,TEAL,"%s",pc.out?"SEND TO PC?":"BRING HOME?");
 pr(99,SUN,"%s",pc.in&&raised(&colony.member[pc.in])?"RAISED / NO MORE XP":"PROGRESS KEPT");
 keysBar("Cancel",pc.out&&pc.in?"Swap":pc.out?"Deposit":"Take");
}
