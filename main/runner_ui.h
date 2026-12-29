#pragma once
#include "trainer_art.h"
static void teamCard(void){
 Individual *p=&colony.member[tr.preview];
 header("CHOOSE PARTNER");
 if(p->species){
  pr(21,SUN,"%s%s",p->flags&1?"SHINY ":"",memberName(tr.preview));
  runActor(p->species,64,58,tr.tick/4,p->flags&1);
  pr(64,TEAL,"ID %03d / BOND %u",tr.preview,(unsigned)p->bond);
  pr(77,IVORY,"%u XP",(unsigned)p->xp);
  pr(90,IVORY,"%u GAMES",(unsigned)p->games);
 }else{
  redSprite(redFull,34,11);pr(78,SUN,"SOLO TRAINER");
  pr(90,IVORY,"NO PARTNER BONUS");
 }
 pr(103,TEAL,"HOLD TO CANCEL");keysBar("Next","Pick");
}
static void gameKeys(void){
 if(schoolGame(tr.mode)&&(!tr.sel||tr.sel==4)){
  bool ready=examReady(tr.mode,progress.tier[tr.mode]);
  keysBar("Next",tr.sel?(ready?"Practice":"Exam info"):(ready?"Exam":"Practice"));return;
 }
 const char *setting=tr.mode==BLITZ?"Timer":tr.mode==DETECT||tr.mode==PROF?"Gen":"Area";
 keysBar("Next",tr.sel==0?"Play":tr.sel==1?"Partner":tr.sel==2?setting:tr.sel==3?(tr.mode==FISH?"Pier":"Level"):"Records");
}
