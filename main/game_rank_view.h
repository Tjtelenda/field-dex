#pragma once
static void claimRibbon(int m,int selected){
 int have=gameRank(m);
 for(int i=1;i<=gameRankMax();i++){
  int x=3+(i-1)*25;
  bool ready=i==have+1&&awardReady(m);
  int color=i<=have?TEAL:ready?SUN:DIM;
  rect(x,31,22,13,i==selected?SUN:color);
  rect(x+1,32,20,11,i==selected?BG:color);
  char digit[]={(char)('0'+i),0};
  text(x+8,34,digit,1,i==selected?SUN:i<=have||ready?BG:IVORY);
  if(ready)twinkle(x+19,32,waveTri(tr.age/2,3),SUN);
 }
}
static void legendStatus(int rank,int star){
 int id=rank==4?151:493;
 int count=0;for(int m=0;m<6;m++)count+=gameRank(m)>=rank;
 campWash(0x510f,0xb69e);
 fieldFront(id,43,44,45,29,false);decorSprite(id==151?19:20,88,45,2,tr.age,true);prizePaper(48,SUN);
 pr(52,PAPER_INK,"%s / %s",species_name(id),count==6&&progress.prestige>=star?"READY":"LOCKED");
 pr(65,progress.prestige>=star?PAPER_SEA:PAPER_INK,"PRESTIGE %u / %d",progress.prestige,star);
 pr(76,count==6?PAPER_SEA:PAPER_INK,"RANK %d IN %d/6 GAMES",rank,count);
 for(int m=0;m<6;m++)rect(7+19*m,85,17,2,gameRank(m)>=rank?PAPER_SEA:0xbd96);
 pr(90,PAPER_RED,"%s",id==151?"OLD SEA MAP":"AZURE FLUTE");
 pr(101,PAPER_INK,"PLACE IN %s",gardenName[nativeArea[id]]);
}
static void legendDraw(void){
 header("LEGEND GOAL");
 if(tr.sel==LEGEND_FIRST)legendStatus(4,3);else legendStatus(5,5);
 keysBar("Next","Camp");
}
static void globalPrizeDraw(void){
 int p=tr.choice;
 header("PRESTIGE PRIZES");
 if(p==3||p==5)legendStatus(p==3?4:5,p);
 else{
  prizeSky("PRESTIGE PRIZES",p);prizeSeal(7,0);prizePaper(48,SUN);
  pr(52,PAPER_INK,"%s",p==1?"STONE CASE":p==2?"4X INCUBATOR":"+6 RARE CANDY");
  pr(66,PAPER_RED,"PRESTIGE %d / %s",p,progress.prestige>=p?"OWNED":"GOAL");
  pr(79,PAPER_INK,"%s",p==1?"ALL STONES UNLOCK":p==2?"HATCH LAB BOOST":"EACH TIME FROM 4");
  pr(91,PAPER_SEA,"EACH PRESTIGE ADDS");
  pr(102,PAPER_SEA,"3 INCUBATOR USES");
 }
 keysBar("Next","Back");
}
static void rankDraw(void){
 if(tr.sel>=LEGEND_FIRST){legendDraw();return;}
 int m=tr.sel-RANK_FIRST,r=tr.stage?tr.choice:capi(gameRank(m)+1,1,gameRankMax());
 const RankTask *t=&ranks[m][r-1];
 bool earned=r<=gameRank(m),ready=r==gameRank(m)+1&&awardReady(m);
 if(tr.stage==RANK_GRANTED||tr.stage==RANK_BLOCKED){
  bool failed=storageFault||tr.stage==RANK_BLOCKED;
  int item=(r==3||r==5)?(r==3?7:13)+m:0;
  prizeSky(failed?"CHECK REWARD":"PRIZE CLAIMED",m);
  if(!failed)prizeSeal(m,item);
  prizePaper(48,failed?0xfe73:SUN);
  pr(52,PAPER_INK,"%s",gameRewardName(m,r));
  pr(66,PAPER_SEA,"%s",sign[m]);
  if(failed)pr(88,PAPER_RED,"%s",storageFault?"SAVE ERROR":"TRY AGAIN");
  else if(item){
   int id=legendaryDecorSpecies(item);
   pr(78,PAPER_INK,"INVITE %s",species_name(id));
   pr(90,PAPER_RED,"PLACE IN %s",gardenName[nativeArea[id]]);
   pr(101,PAPER_INK,"SAFARI ZONE > DECOR");
  }else{
   pr(79,PAPER_RED,"RANK %d CLAIMED",r);
   pr(91,PAPER_INK,"%s",r==1?"STONES UNLOCKED":r==2?"HATCH LAB > EQUIP":"CARE > CANDY");
   pr(102,PAPER_SEA,"%s",r==1?"CARE > EVOLVE":"EXCESS 50 COINS EA");
  }
  keysBar("Back","Back");return;
 }
 int gift=(r==3||r==5)?legendaryDecorSpecies((r==3?7:13)+m):0;
 header(tr.stage?sign[m]:"GAME RANKS");
 if(tr.stage&&gift)pr(20,TEAL,"INVITE %s",species_name(gift));
 else if(tr.stage)pr(20,TEAL,"%s",r==1?"EVOLUTION STONES":r==2?"INCUBATOR USES":"GROWTH REWARD");
 else pr(20,TEAL,"%s",sign[m]);
 claimRibbon(m,r);
 prizePaper(45,SUN);pr(49,PAPER_INK,"%s",gameRewardName(m,r));
 if(!tr.stage){
  pr(64,PAPER_INK,"%s",t->line);pr(76,PAPER_INK,"%s",t->detail);
  pr(89,PAPER_SEA,"RANK %d   %d / %u",r,rankValue(m,r),t->goal);
  pr(102,ready?PAPER_RED:PAPER_SEA,"%s",earned?"ALL FIVE CLAIMED":ready?"OPEN TO CLAIM":"SEE ALL REWARDS");
  keysBar("Next","Open");return;
 }
 pr(62,PAPER_INK,"%s",t->line);pr(74,PAPER_INK,"%s",t->detail);
 int val=rankValue(m,r);
 if(t->byPlace){
  for(int j=0;j<t->goal;j++){
   int width=112/t->goal;
   bool filled=earned||(r==gameRank(m)+1&&(progress.track[m]&(1<<j)));
   rect(8+j*width,86,width-2,4,filled?TEAL:DIM);
  }
 }else gauge(8,86,112,val,t->goal,TEAL);
 pr(98,ready?PAPER_RED:PAPER_SEA,"%s %d/%d",earned?"CLAIMED":ready?"READY":r==gameRank(m)+1?"ACTIVE":"LOCKED",val,t->goal);
 keysBar("Rank",ready?"Claim":"Back");
}
