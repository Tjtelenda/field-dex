#pragma once
enum {LAB_PICK,LAB_TOOLS,LAB_BOOST,LAB_REVEAL,LAB_EXTERNAL,LAB_READY_AT=60};
static void labOpen(void){
 tr.scene=BRIEF;tr.mode=EGG;tr.stage=LAB_PICK;
 tr.sel=eggStore.active;tr.age=tr.note=tr.cursor=0;
 if(pendingHatch&&pendingHatch<=colony.used){
  tr.stage=LAB_REVEAL;tr.catchId=colony.member[pendingHatch].species;
  tr.age=LAB_READY_AT;tr.kind=1;
 }
}
static void labReturn(void){
 pendingHatch=0;pending=true;campAt(EGG);labOpen();
}
static void labContinue(void){
 int index=pendingHatch;
 if(!index||index>colony.used){labReturn();return;}
 tr.stage=LAB_EXTERNAL;pending=true;
 if(hatchNaming){hatchNaming(index);return;}
 // Host edition without a keyboard. Never displace an existing resident.
 int z=nativeArea[colony.member[index].species];
 if(seatMember(z,index)&&!colony.selected)colony.selected=index;
 labReturn();
}
static void hatch(void){
 if(pendingHatch){labOpen();return;}
 if(wlAway(&colony.egg)){tr.note=8;return;}
 if(book.heat<eggNeed()){
  if(book.berry){book.berry--;warm(15);pending=true;tr.note=2;}
  else tr.note=3;
  return;
 }
 if(colony.used+unclaimedGuests()>=MAX_PARTNERS||!colony.egg.serial||!residentIndex(colony.egg.species)){
  tr.note=7;return;
 }
 // Commit the exact identity into PC before starting the reveal. No place
 // in the room is required and interrupted naming is recoverable on reload.
 int slot=++colony.used,id=book.egg-1;
 colony.member[slot]=colony.egg;colony.member[slot].born=book.tides;
 pendingHatch=colony.last=slot;tr.catchId=colony.member[slot].species;
 bool first=!(book.species[id/8]&(1u<<(id%8)));
 book.species[id/8]|=1u<<(id%8);book.pet[book.biome]=id+1;
 tr.kind=book.egg;trailEggHatched(&colony.egg);book.hatches++;
 labAfterHatch();rewards(-1,first?22:8,0,0);
 tr.stage=LAB_REVEAL;tr.scene=BRIEF;tr.age=0;pending=true;
}
static void labBack(void){
 if(tr.stage==LAB_PICK)campAt(EGG);
 else if(tr.stage==LAB_BOOST){tr.stage=LAB_TOOLS;tr.age=0;}
 else if(tr.stage==LAB_REVEAL)labContinue();
 else labOpen();
}
static void labInput(bool yes){
 if(tr.stage==LAB_REVEAL){
  if(!yes)tr.age=0;
  else if(tr.age<LAB_READY_AT)tr.age=LAB_READY_AT;
  else labContinue();
  return;
 }
 tr.note=0;tr.age=0;
 if(tr.stage==LAB_PICK){
  if(!yes){do{tr.sel=(tr.sel+1)%9;}while(tr.sel<8&&!labEgg(tr.sel)->serial);return;}
  if(tr.sel==8){campAt(EGG);return;}
  if(wlAway(&colony.egg)){
   if(tr.sel==eggStore.active)walkRequested=true;
   else tr.note=8;
   return;
  }
  if(!labActivate(tr.sel))return;
  if(book.heat>=eggNeed()){hatch();return;}
  tr.stage=LAB_TOOLS;tr.cursor=0;return;
 }
 if(tr.stage==LAB_BOOST){
  if(yes)labEquip();
  tr.stage=LAB_TOOLS;return;
 }
 if(tr.stage!=LAB_TOOLS)return;
 if(!yes){tr.cursor=(tr.cursor+1)%3;return;}
 if(tr.cursor==2){labOpen();return;}
 if(wlAway(&colony.egg)){walkRequested=true;return;}
 if(book.heat>=eggNeed()||tr.cursor==1){hatch();return;}
 if(eggCanWalk()){
  wlPreferred=lifeID(&colony.egg);walkRequested=true;
 }else if(eggStore.uses)tr.stage=LAB_BOOST;
 else tr.cursor=1;
}
