#define main oldMain
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/tour.h"
static void key(int k){assert(!dexPress(k==1,k==3?2:1));render(0,NULL);}
static void snap(void){render(0,NULL);fwrite(display,1,sizeof display,shots);}
static void go(int m){
 infoBegin();info.park=m>=0;info.app=0;info.mode=m;info.leaf=m<0||m==SAFARI?1:0;
 key(2);assert(trial.state==TRY_OFFER);key(2);assert(trial.state==TRY_ACTIVE);
}
static void done(void){
 assert(trial.state==TRY_DONE);key(1);assert(trial.state==TRY_ACTIVE);key(3);assert(!trial.state);
}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 rom=data;fb=display;initTest();setupInfoTour();shots=fopen("private/practice.raw","wb");assert(shots);
 Trip old=tr;League lg=progress;Book b=book;Colony prev=colony;TrainerProfile prefs=dexProfile;
 strcpy(draft,"SAVED");rowKey=3;letterKey=4;finishName=finishSearch;
 go(-1);snap();assert(display[36*128+7]==__builtin_bswap16(TEAL));key(1);key(2);key(2);key(1);key(2);key(1);key(2);
 assert(!strcmp(trial.buf,"HI"));for(int i=0;i<5;i++)key(1);snap();key(2);snap();done();
 go(-1);key(2);key(2);for(int i=0;i<5;i++)key(1);key(2);assert(trial.state==TRY_MISS);key(2);assert(!trial.buf[0]);key(3);
 assert(!strcmp(draft,"SAVED")&&rowKey==3&&letterKey==4&&finishName==finishSearch);
 int modes[]={GARDEN,DETECT,BLITZ,PROF};int answers[]={1,0,1,2};
 for(int i=0;i<4;i++){go(modes[i]);snap();if(i==1){int ink=0;for(int y=18;y<54;y++)for(int x=32;x<96;x++)ink+=display[y*128+x]!=__builtin_bswap16(TEAL);assert(ink>50);}for(int j=0;j<(answers[i]+1)%3;j++)key(1);key(2);assert(trial.state==TRY_MISS);key(2);for(int j=0;j<answers[i];j++)key(1);key(2);done();}
 trialClock=UINT32_MAX-1000;go(RUN);trialClock+=2200;render(0,NULL);assert(trial.state==TRY_MISS);key(2);trialClock+=1700;snap();key(2);trialClock+=450;snap();trialClock+=600;render(0,NULL);done();
 go(FISH);key(2);assert(trial.state==TRY_MISS);key(2);trialClock+=1600;snap();for(int i=0;i<4;i++)key(2);done();
 go(SAFARI);snap();key(1);key(2);trialClock+=600;snap();key(2);done();
 assert(!memcmp(&old,&tr,sizeof tr)&&!memcmp(&lg,&progress,sizeof lg)&&!memcmp(&b,&book,sizeof b)&&!memcmp(&prev,&colony,sizeof prev)&&!memcmp(&prefs,&dexProfile,sizeof prefs));
 fclose(shots);puts("8 practices, retry, exit, timer wrap and saved state OK");
}
