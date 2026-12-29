#pragma once
// Reuse the real menu renderers. Never enter an activity to illustrate it:
// opening a link, advancing a game or creating a bookmark would change state.
typedef struct { const char *title,*cards[6]; } InfoTopic;
#define INFO_EXAM "Practice adds to\nyour study total.\nFill it, then pass\nan exam in one go."
static const InfoTopic infoApps[]={
 {"National Dex",{
 "Tap R twice\non a Dex entry. Open\nFind by Name. Type\na few letters.",
 "L moves. R picks a\nrow, then a letter.\nChoose FIND. L goes\nto the next match.",
 "R opens a match.\nDouble R to edit.\nOn an entry, R goes\nthrough its pages.",
 "Hold R on Home to\nsay a name. Try\nVoice Lab if it\noften hears wrong."}},
 {"Trainer Park",{
 "In the Park, L goes\nto the next game.\nHold L briefly to\nskip a whole group.",
 "2R opens options.\nIn action games,\npause first. Hold\nboth for Home."}},
 {"Game Guide",{
 "Pick your edition,\nthen the last thing\nyou did. The guide\nshows the next step.",
 "Or open Whole Guide\nand pick an area.\nL turns back a page.\nR turns forward.",
 "2R opens the menu.\nPick Back. Quick\nand Full keep their\nown bookmarks."}},
 {"Trainer Card",{
 "Trainer XP raises\nyour rank. Spend\ncoins on tools at\nthe Park Workshop.",
 "Tap L for skills,\nthen R for badges.\nOn Team Record, R\ninspects a partner.",
 "A partner earns XP\nfrom care and play.\nInspect shows what\nit needs to evolve."}},
 {"Walk Sync",{
 "Open Field Walk on\nArtemis nearby and\nWalk Sync here. R\nchecks a match.",
 "Match both codes\nbefore accepting.\nPick a traveler on\nthe watch and save.",
 "Sync again to bring\nback steps. They\nwarm an egg or give\na partner XP."}},
 {"Settings",{
 "Currently Playing\nsets your edition\nfor catch locations\nand type matchups.",
 "2R on Home opens\nSound. Choose On,\nCries Only or Off.\nVolume is separate.",
 "USB idle can show\nyour habitats. Tap\nL to wake or R to\nvisit that area."}},
 {"Voice Lab",{
 "Choose a name. Hold\nR, say it, release.\nRepeat for three\ngood samples.",
 "R saves a pattern.\nL tries again. No\nrecordings leave\nyour device."}}
};
static const InfoTopic infoPark[STATIONS]={
 [GARDEN]={NULL,{
 "L picks an area. R\nvisits. L moves the\noutline. R opens\ncare for that pal.",
 "Feed, play or nap\nto meet its needs.\nPick as Partner for\na score bonus.",
 "L past the team for\nPC or Decor. The PC\nkeeps progress when\nyou swap residents.",
 "Inspect shows your\nevolution goal. The\nfinal form earns a\nstar at level 30."}},
 [EGG]={NULL,{
 "Find Egg Tray with\nL. Pick an egg with\nR. Time warms it\neven without gear.",
 "Use fruit for heat\nor equip a limited\nincubator to speed\nthings up.",
 "Ready? Tap R on\nHatch. Pick a name\nor send your new\npal straight home."}},
 [RUN]={NULL,{
 "R jumps. Tap again\nin the air to clear\na second hazard.\nL pauses the run.",
 "Check Level before\nyou start. Beat the\ntime goal repeatedly\nto open new paths."}},
 [FISH]={NULL,{
 "Wait for BITE, then\ntap R to hook. Tap\nto reel. Stay in the\ngold and heed WAIT.",
 "Try new piers as\nyou land catches.\nOpen Records for\nbests by type."}},
 [SAFARI]={NULL,{
 "L turns. R takes a\nstep. A lower range\nmeans the target is\ncloser. Reach zero.",
 "Wait for the scan\nto hit the center.\nTap R to shoot.\nSave steps to score."}},
 [DETECT]={NULL,{
 "Study the shadow,\ncry or clue. L goes\nthrough guesses.\nTap R to answer.",
 "Use Gen to narrow\nthe species pool.\nPick a partner for\na score bonus.",INFO_EXAM}},
 [BLITZ]={NULL,{
 "Read the matchup.\nTap L for the next\noption. Tap R to\nlock in an answer.",
 "Switch the timer\noff while learning.\nSome rank goals\nneed timed exams.",INFO_EXAM}},
 [PROF]={NULL,{
 "Pick a level. Read\nthe question. L goes\nthrough the choices.\nR submits one.",INFO_EXAM,
 "A pass unlocks the\nnext level. Mixed\ndraws on the earlier\nlevels together."}},
 [TOUR]={NULL,{
 "Check this leg's\ntarget. R takes you\nto its game. Play\nuntil the bar fills.",
 "Each leg pays 15 C\nand 20 XP. Finish\nall six for another\n70 C and 100 XP."}},
 [QUEST]={NULL,{
 "Each game has eight\njobs. R opens that\ngame. Play toward\nthe listed target.",
 "Job rewards arrive\nautomatically. C is\ncoins. XP raises\nyour trainer rank.",
 "Do one job in each\ngame for a badge.\nAll eight badges\nallow prestige.",
 "Prestige restarts\njobs and study. You\nkeep your team and\nlevel unlocks.",
 "Game ranks have a\nseparate prize. Go\npast badges to find\nyour game's ranks.",
 "Open a ready rank.\nTap R on Claim for\nstones, boosts or\na relic."}},
 [TOOLS]={NULL,{
 "L highlights a tool.\nR spends the shown\ncoins immediately.\nNo need to equip.",
 "Guard and magnet\nhelp on runs. Rod\nhelps fishing. Boots\nhelp on Safari."}},
 [ATLAS]={NULL,{
 "R turns the page.\nL browses entries\nlike medals, catches\nand hatch records.",
 "Check Areas to see\nhow much trainer XP\nyou still need for\nthe next area."}},
 [LEGENDS]={NULL,{
 "L browses guests.\nLook for the relic,\nits home area and\nthe rank you need.",
 "Once unlocked, use\nVisit. In Decor,\nplace the relic in\nthe named habitat.",
 "Pick Invite there.\nIf all three places\nare full, your guest\ngoes to the PC."}}
};
#undef INFO_EXAM
static struct { int app,mode,leaf; bool park; } info;
static const InfoTopic *infoTopic(void){
 return !info.park?&infoApps[info.app]:info.mode==WALK?&infoApps[4]:&infoPark[info.mode];
}
static bool infoMore(void){
 return info.leaf>=0&&info.leaf<5&&infoTopic()->cards[info.leaf+1];
}
#include "tour_practice.h"
static void infoBegin(void){
 trial.state=TRY_NONE;
 info.app=homeCursor==HOME_INFO?0:homeCursor;info.mode=GARDEN;info.park=false;info.leaf=-1;page=INFO_TOUR;
}
static void infoPress(int key){
 if(trial.state){trialKey(key);return;}
 if(key==3){
  if(info.leaf>=0)info.leaf=-1;
  else if(info.park)info.park=false;
  else page=HOME;
 }else if(info.leaf>=0){
  if(key==1)info.leaf--;
  else if(trialHere())trial.state=TRY_OFFER;
  else if(infoMore())info.leaf++;
  else{
   if(!info.park&&info.app==1){info.park=true;info.mode=GARDEN;}
   info.leaf=-1;
  }
 }else if(key==1){
  if(info.park)info.mode=campNext(info.mode,false);
  else info.app=homeOrder[(homePos(info.app)+1)%HOME_COUNT];
 }else if(!info.park&&info.app==HOME_INFO)page=HOME;
 else if(info.park&&info.mode==RETURN)info.park=false;
 else info.leaf=0;
}
// Keep the selection above the text box without shrinking any glyphs.
static void infoCrop(int at,int skip){
 memmove(fb+128*at,fb+128*(at+skip),128*(62-at)*sizeof(*fb));
}
static void infoPaint(int tick){
 if(trial.state){trialPaint();return;}
 int app=info.app,leaf=info.leaf;
 if(info.park&&leaf>=0&&info.mode==QUEST&&leaf){
  int sel=tr.sel,stage=tr.stage;
  tr.stage=0;tr.sel=leaf==1?RUN:leaf<4?6:RANK_FIRST;
  boardDraw();tr.sel=sel;tr.stage=stage;
  if(leaf==1){infoCrop(17,8);rect(0,17,128,1,BG);}
 }else if(info.park&&leaf>=0&&info.mode==LEGENDS){
  legendBook();rect(0,59,128,3,BG);
 }else if(info.park||(leaf>=0&&(app==1||app==4))){
  int m=tr.mode,t=tr.tick;
  tr.mode=info.park?info.mode:app==1?GARDEN:WALK;tr.tick=tick;campDraw();tr.mode=m;tr.tick=t;
 }else if(leaf<0){
  int prev=homeCursor;homeCursor=app;drawIndexMode(tick,NULL,true);homeCursor=prev;return;
 }else if(app==0){
  if(leaf<2){
   int r=rowKey,k=letterKey;char ch=draft[0];void (*end)(const char *)=finishName;
   draft[0]=0;finishName=finishSearch;rowKey=0;letterKey=leaf?0:-1;
   drawName();draft[0]=ch;finishName=end;rowKey=r;letterKey=k;
  }else{
   int prev=page;page=1;render(tick,NULL);page=prev;
  }
 }else if(app==2){
  int prev=page,g=gameCursor,o=gameOrigin;guidePicker();guideDraw();infoCrop(17,17);rect(0,53,128,9,BG);page=prev;gameCursor=g;gameOrigin=o;
 }else if(app==3){
  trainerCard(leaf);
  if(!leaf)rect(55,56,73,6,BG);
  else if(leaf==1)rect(0,52,128,10,BG);
 }
 else if(app==HOME_VOICE){
  int prev=homeCursor;homeCursor=HOME_VOICE;drawIndex(tick,NULL);infoCrop(17,26);homeCursor=prev;
 }else{
  int prev=settingRow;settingRow=leaf==0?0:3;if(leaf==1){int q=quickRow;quickRow=0;drawQuick();quickRow=q;}else drawSettings();settingRow=prev;
 }
 if(leaf<0){
  rect(0,95,128,20,BG);text(-1,101,info.park?"TOUR / 2R FOR APPS":"INFO TOUR / 2R EXIT",1,TEAL);
  keysBar("Next",info.park&&info.mode==RETURN?"Back":"Learn");return;
 }
 const InfoTopic *topic=infoTopic();
 int total=1;while(total<6&&topic->cards[total])total++;
 char num[28];snprintf(num,sizeof num,"%d/%d",leaf+1,total);
 rect(0,62,128,53,0x2149);rect(2,63,124,51,0xef1a);rect(4,65,120,47,0xffde);
 rect(3,64,122,11,0x19f0);text(6,66,info.park?sign[info.mode]:topic->title,1,IVORY);text(103,66,num,1,SUN);
 const char *s=topic->cards[leaf];
 for(int row=0;row<4&&*s;row++){
  char line[21];int n=strcspn(s,"\n");if(n>20)n=20;
  memcpy(line,s,n);line[n]=0;text(5,77+9*row,line,1,0x1906);s+=n;if(*s=='\n')s++;
 }
 keysBar(leaf?"Prev":"List",trialHere()?"Try it":infoMore()?"Next":!info.park&&app==1?"Games":"List");
}
static void setupInfoTour(void){infoStart=infoBegin;infoDraw=infoPaint;infoKey=infoPress;}
