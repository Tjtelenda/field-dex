#pragma once
// The recruitment namespace is disjoint from egg ordinals. Keep the entire
// first hatch cycle possible even when the run log grows for hundreds of km.
static bool roomForGuest(void){
 unsigned ordinary=trailHatched();
 unsigned reserved=ordinary<442?442-ordinary:1;
 for(int i=0;i<8;i++)if((labEgg(i)->serial&0xffff0000u)==TRAIL_SPECIAL)reserved++;
 unsigned eggs=labCount();if(eggs>reserved)reserved=eggs;
 return colony.used+reserved+unclaimedGuests()<MAX_PARTNERS;
}
static int recruitResident(int species){
 if(!roomForGuest()||relicSpecies(species)||species<1||species>1025||!residentIndex(species))return 0;
 int z=nativeArea[species];if(z>=8)return 0;
 int index=++colony.used;
 colony.member[index]=makeLife(species,0x80000000u|(unsigned)index);
 // A full room sends the recruit to reserve. Never displace a resident.
 if(!homeIndex[z][2]&&!seatMember(z,index)){
  colony.member[index]=(Individual){0};colony.used--;return 0;
 }
 pending=true;return index;
}
static void runCheckpoint(void){
 if(!roomForGuest())return;
 uint8_t seen[129]={0};
 for(int i=1;i<=colony.used;i++){
  int id=colony.member[i].species;seen[id>>3]|=1u<<(id&7);
 }
 int start=dice(988),best=0,weight=0;
 for(int j=0;j<988;j++){
  int id=residents[1+(start+j)%988];if(relicSpecies(id)||seen[id>>3]&(1u<<(id&7)))continue;
  int z=nativeArea[id];
  int score=1+2*(!homeIndex[z][2])+(zoneOf(id)==tr.region);
  if(score>weight){best=id;weight=score;if(score==4)break;}
 }
 int member=recruitResident(best);if(!member)return;
 tr.recruits++;tr.guest=best;tr.reserve=colony.home[nativeArea[best]][0]!=member;
 tr.visitBanner=54;markSpecies(best);
}
// L moves the focus, R performs the labeled action. Previewing a partner
// should not mutate the saved choice. Zero is a real choice (solo).
static void nextTeammate(void){
 bool dirty=pending;
 int original=colony.selected;
 colony.selected=tr.preview;
 cyclePartner();
 int choice=colony.selected;
 colony.selected=0;cyclePartner();
 tr.preview=tr.preview&&choice==colony.selected?0:choice;
 colony.selected=original;pending=dirty;
}
static bool gameHasSetting(void){
 return schoolGame(tr.mode)||(tr.mode==SAFARI&&openZones()>1);
}
static void teamInput(bool confirm){
 if(tr.choosing){
  int m=tr.mode;
  if(!confirm)tr.choice=(tr.choice+1)%leagueChoices(m);
  else if(leagueOpen(m,tr.choice)){
   if(progress.tier[m]!=tr.choice){progress.tier[m]=tr.choice;pending=true;}
   tr.choosing=false;tr.sel=0;
  }else tr.choosing=false;
  return;
 }
 if(tr.picking){
  if(!confirm){nextTeammate();return;}
  if(colony.selected!=tr.preview){colony.selected=tr.preview;pending=true;}
  tr.picking=false;tr.sel=0;return;
 }
 if(!confirm){
  tr.sel=(tr.sel+1)%((tr.mode==FISH||schoolGame(tr.mode))?5:4);
  if(!hasRunner()&&tr.sel==1)tr.sel=2;
  if(!gameHasSetting()&&tr.sel==2)tr.sel=3;
 }else if(tr.sel==4){
  if(schoolGame(tr.mode)){tr.choosing=true;tr.choice=progress.tier[tr.mode];}
  else {tr.records=true;tr.stage=tr.cursor=0;}
 }else if(tr.sel==3){
  tr.choosing=true;tr.choice=progress.tier[tr.mode];
 }else if(tr.sel==1){
  tr.picking=true;tr.preview=partnerSpecies()?colony.selected:0;
  if(!tr.preview)nextTeammate();
 }else{
  if(tr.mode==DETECT||tr.mode==PROF)book.filter=(book.filter+1)%10;
  else if(tr.mode==BLITZ)book.blitzFree=!book.blitzFree;
  else book.biome=(book.biome+1)%openZones();
  pending=true;
 }
}
