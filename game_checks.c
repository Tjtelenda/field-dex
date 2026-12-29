// Host-only controls, game simulations, art and partner checks.
#include <assert.h>
#include <stdlib.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
#include "main/expedition.h"
#include "main/trail_art.h"
static uint8_t data[ARCHIVE_SIZE];
static uint16_t display[128*128];
static FILE *slides;
static void shot(void){researchDraw();if(slides)fwrite(display,1,sizeof display,slides);}
static void action(void){tr.sel=tr.answer;inputResearch(true);assert(tr.good);inputResearch(true);
   if(tr.quizDone){for(int q=0;q<16&&tr.scene==REPORT;q++)inputResearch(true);assert(tr.scene==CAMP);liveStart();}}
int main(int argc,char **argv){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;researchInit(384211);memset(progress.studied,1,sizeof progress.studied);
 if(argc==2){slides=fopen(argv[1],"wb");assert(slides);}
 book.xp=2500;
 for(int k=1;k<=988;k++){
  int id=residents[k];assert(runner_start[id]);
  for(int phase=0;phase<4;phase++)for(int shiny=0;shiny<2;shiny++)runActor(id,64,64,phase,shiny);
  shadowActor(id,25,55,20);
 }
 for(int i=0;i<FISH_COUNT;i++){
  assert(frame_start[shoalDex[i]]&&runner_start[shoalDex[i]]);for(int j=0;j<i;j++)assert(shoalDex[i]!=shoalDex[j]);
  fishArt(64,70,i,45);
 }
 colony.used=2;colony.member[1]=makeLife(25,1);colony.member[2]=makeLife(133,2);
 assert(seatMember(0,1)&&seatMember(0,2));colony.selected=1;
 campAt(RUN);inputResearch(true);shot();
 for(int m=0;m<6;m++){
  campAt(m);goBrief();inputResearch(false);assert(tr.sel==1);inputResearch(true);
  assert(tr.picking&&tr.preview==1);researchDraw();
  inputResearch(false);assert(!tr.preview);researchDraw();
  inputResearch(false);assert(tr.preview==2&&colony.selected==1);researchBack();assert(colony.selected==1);
  inputResearch(false);inputResearch(true);inputResearch(false);inputResearch(true);
  assert(!tr.picking&&!colony.selected);inputResearch(true);assert(tr.scene==LIVE);
  if(m==RUN){assert(!tr.target);for(int q=0;q<5;q++){researchDraw();leap();researchTick();}}
  campAt(m);goBrief();inputResearch(false);inputResearch(true);assert(tr.preview==2);
  inputResearch(true);assert(colony.selected==2);inputResearch(true);
  unsigned xp=partner()->xp;rewards(m,9,1,0);assert(partner()->xp==xp+9);
  campAt(m);goBrief();inputResearch(false);inputResearch(true);inputResearch(false);inputResearch(true);
  assert(colony.selected==1);
  inputResearch(false);inputResearch(false);assert(tr.sel==(gameHasSetting()?2:3));inputResearch(true);researchDraw();
 }
 book.filter=book.biome=0;
 colony.walking=lifeID(&colony.egg);book.heat=0;unsigned food=book.berry;
 hatch();rewards(DETECT,5,1,0);assert(!book.heat&&book.berry==food);
 colony.walking=lifeID(&colony.member[2]);campAt(RUN);goBrief();inputResearch(false);inputResearch(true);
 inputResearch(false);assert(!tr.preview);inputResearch(false);assert(tr.preview==1);
 colony.walking=0;campAt(RUN);goBrief();
 inputResearch(true);assert(tr.target==25);tr.ox[0]=77;shot();
 for(int z=1;z<=2;z++){tr.region=z;tr.tick=34;tr.courseOffset=104;tr.height=15;tr.ox[0]=47;tr.kindRun[0]=1;tr.oy[0]=32;shot();}
 campAt(DETECT);liveStart();shot();action();assert(tr.clueKind==EAR_TEST&&tr.cryId==tr.target);shot();
 tr.cryId=0;for(int t=0;t<125;t++)researchTick();assert(tr.cryId==tr.target);action();shot();assert(tr.clueKind==FIELD_CLUES);
 tr.sel=tr.answer;inputResearch(true);assert(tr.good);shot();
 campAt(PROF);liveStart();shot();campAt(BLITZ);liveStart();shot();campAt(SAFARI);liveStart();tr.stage=1;shot();campAt(FISH);liveStart();tr.stage=1;shot();castAction();shot();
 book.berry=0;
 for(int z=0;z<8;z++)for(int j=0;j<150;j++){
  book.biome=progress.tier[FISH]=z;assert(leagueOpen(FISH,z));
  campAt(FISH);liveStart();assert(progress.tier[FISH]==z&&tr.region==z);while(!tr.stage)researchTick();castAction();
  while(tr.scene==LIVE){if(tr.tension<39)inputResearch(false);researchTick();}
  assert(tr.good&&tr.catchSize>0&&marks(shoalDex[tr.catchId])>0);
  if(!j&&z<3)shot();
  assert(!tr.sel);inputResearch(true);assert(tr.scene==REPORT&&tr.sel==1);
  inputResearch(false);assert(tr.scene==CAMP&&tr.mode==FISH);
  campAt(SAFARI);liveStart();assert(zoneOf(tr.target)==z);
  while(!tr.stage){
   tr.dir=tr.tx>tr.x?1:tr.tx<tr.x?3:tr.ty>tr.y?2:0;inputResearch(true);
  }
  for(int i=0;i<16;i++)researchTick();inputResearch(false);assert(tr.good);
 }
 assert(tally(book.net,6)==48&&book.berry>=48);
 quiet=true;
 for(int g=0;g<10;g++)for(int m=0;m<3;m++){
  book.filter=g;tr.mode=(int[]){DETECT,PROF,BLITZ}[m];liveStart();
  for(int i=0;i<1000;i++){
   if(g)assert(chart(tr.target)[18]==g);
   assert(tr.options[0]!=tr.options[1]&&tr.options[1]!=tr.options[2]&&tr.options[0]!=tr.options[2]);
   if(tr.mode==BLITZ)for(int j=0;j<3;j++)assert((chart(tr.target)[tr.options[j]]>=4)==(j==tr.answer));
   if(tr.mode==PROF)for(int j=0;j<3;j++)if(j!=tr.answer)assert((schoolValue(tr.kind,tr.target)<schoolValue(tr.kind,tr.options[j]))==tr.stage);
   if(tr.mode==DETECT){assert(tr.options[tr.answer]==tr.target&&!tr.cryId);for(int j=0;j<3;j++)if(j!=tr.answer)assert(!sameClue(tr.target,tr.options[j]));}
   if(i%64==0)researchDraw();
   action();
  }
 }
 assert(partner()->games>=32403&&partner()->xp>0&&partnerBonus()==10);
 for(int tour=0;tour<20;tour++){
  book.biome=tour%8;campAt(RUN);liveStart();int seen=1<<tr.region,last=tr.region,n=1;
  for(int t=0;t<60000;t++){
   for(int j=0;j<5;j++)if(tr.ox[j]>=34&&tr.ox[j]<34+tr.speed*5&&!tr.height)leap();
   researchTick();if(tr.scene!=LIVE){fprintf(stderr,"FAIL t=%d meters=%d h=%d speed=%d progress=%d\n",t,tr.meters,tr.height,tr.speed,tr.progress);for(int j=0;j<5;j++)fprintf(stderr,"x=%d y=%d k=%d s=%d\n",tr.ox[j],tr.oy[j],tr.kindRun[j],tr.shape[j]);abort();}
   if(tr.region!=last){
    if(n==8){assert(seen==255);seen=n=0;}
    assert(!(seen&(1<<tr.region)));seen|=1<<tr.region;last=tr.region;n++;
   }
   if(t%200==0)researchDraw();
  }
  if(!tour){assert(tr.recruits==tr.meters/1000);assert(colony.used==2+tr.recruits);}
  assert(tr.progress>1500);int xp=partner()->xp,games=partner()->games;
  for(int t=0;t<500&&tr.scene==LIVE;t++)researchTick();
  assert(tr.scene==REPORT&&partner()->games==games+1);assert(lifeLevel(partner())==100&&(int)partner()->xp==xp);
 }
 assert(!roomForGuest()&&colony.used==MAX_PARTNERS-442-unclaimedGuests());
 for(int k=3;k<=colony.used;k++){
  assert(colony.member[k].serial==(0x80000000u|k));
  for(int j=1;j<k;j++)assert(colony.member[j].species!=colony.member[k].species);
 }
 campAt(WALK);inputResearch(true);assert(walkRequested);
 if(slides)fclose(slides);puts("Games OK: 988 right-facing, 56 fish, 1200 catches/trails, 30000 questions, 1.2 million runner ticks, partner bonus, cry replays, quiet mode, walk request");
}
