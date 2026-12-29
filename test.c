#include <stdlib.h>
#include <assert.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
static uint8_t data[ARCHIVE_SIZE];
static uint16_t display[128*128];
static void checkSuggestions(void){
 const int ids[]={144,145,146,150,151,243,244,245,249,250,251,377,378,379,380,381,382,383,384,385,386,480,481,482,483,484,485,486,487,488,489,490,491,492,493,494,638,639,640,641,642,643,644,645,646,647,648,649,716,717,718,719,720,721,772,773,785,786,787,788,789,790,791,792,800,801,802,807,808,809,888,889,890,891,892,893,894,895,896,897,898,905,1001,1002,1003,1004,1007,1008,1014,1015,1016,1017,1024,1025};
 bool blocked[1026]={0};int total=0;
 for(size_t i=0;i<sizeof(ids)/sizeof(*ids);i++)blocked[ids[i]]=true;
 for(int i=1;i<=1025;i++)assert(excludedAttacker(i)==blocked[i]);
 for(playing=0;playing<=53;playing++){
  for(int k=0;k<1025+324;k++){
   uint8_t m[18];int t=0;
   if(k<1025?!eraChart(playing,k+1,m):!eraMatch(playing,(k-1025)/18,(k-1025)%18,m))continue;
   int a=0,b=0,id=suggest(m,eraGeneration(playing),&t);
   if(id){assert(!blocked[id]&&eraSpecies(playing,id,&a,&b)&&(a==t||b==t)&&m[t]>=4);total++;}
   else for(int j=1;j<=1025;j++)if(!blocked[j]&&eraSpecies(playing,j,&a,&b))assert(m[a]<4&&(b>=18||m[b]<4));
  }
 }
 playing=0;printf("%d valid regular recommendations across species and type pairs, no special attackers\n",total);
}
int main(){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;checkSuggestions();assert(!strcmp(species_name(669),"Flabebe"));
 int16_t audio[8960];int seen[1026]={0},banks[12]={0};
 for(int i=0;i<sizeof vocabulary/sizeof vocabulary[0];i++){
  int id=vocabulary[i].id,b=vocabulary[i].bank;
  assert(b>0&&b<=11&&++banks[b]<400);if(b==11){assert(id>=9000);continue;}
  if(id<=1025){assert(id>=1&&chart(id)[18]==b);seen[id]++;}
  act(id);if(id>=4000){assert(page==10&&bank()==10);render(0,NULL);}else if(id>2000&&id<=3025){assert(page==4&&number==id-2000&&gen==b);seen[number]+=100;}assert(number>=1&&number<=1025);
 }
 for(int i=1;i<=1025;i++){
  assert(seen[i]>=101&&seen[i]%100==seen[i]/100);enter(i);assert(gen>0&&gen<10);
  assert(record(i)[3]<18&&word(record(i)+250)<1025);
  for(page=0;page<8;page++)render(i,NULL);
  decode(i,audio);int peak=0;for(int j=0;j<8960;j++)if(abs(audio[j])>peak)peak=abs(audio[j]);assert(peak);
  digitsStart();for(int j=1000;j;j/=10)act(1124+i/j%10);
  assert(number==i&&page==0);
 }
 uint8_t m[18],rev[18];int atk=0;
 for(int a=0;a<18;a++)for(int b=0;b<18;b++){
  matchup(a,b,m);matchup(b,a,rev);assert(!memcmp(m,rev,18));
  int pick=suggest(m,1,&atk);assert(pick&&m[atk]>=4&&(record(pick)[3]==atk||record(pick)[4]==atk));
 }
 for(int i=1;i<=1025;i++){const uint8_t *r=record(i);matchup(r[3],r[4]==255?r[3]:r[4],m);assert(!memcmp(m,chart(i),18));}
 matchup(12,0,m);assert(m[6]==5&&!m[13]);
 act(3500);assert(bank()==10);clicks(1);assert(bank()!=10);
 assert(chart(25)[8]==4&&chart(6)[12]==5&&chart(6)[2]==4);
 enter(1025);clicks(1);assert(number==1);clicks(2);assert(number==1025);
 clicks(3);assert(page==7&&choice==16);for(int j=0;j<13;j++)clicks(1);clicks(2);assert(page==15);page=0;clicks(3);for(int j=0;j<7;j++)clicks(1);clicks(2);assert(page==1);
 for(int i=0;i<9;i++){act(1115+i);assert(gen==i+1);}
 digitsStart();for(int i=0;i<4;i++)act(1133);assert(page==5&&!place);
 digitsStart();clicks(2);clicks(2);clicks(1);clicks(1);clicks(2);for(int i=0;i<5;i++)clicks(1);clicks(2);assert(number==25);
 assert(shutdown_progress(0)==0&&shutdown_progress(2999)==99&&shutdown_progress(3000)==100);
 page=0;clicks(3);for(int i=0;i<19;i++)clicks(1);clicks(2);assert(page==8);
 for(int i=0;i<=100;i++)power_screen(i);
 clicks(1);assert(page==0);
 for(int i=0;i<sizeof ranges/sizeof *ranges;i++){
  game=ranges[i].game;enter(ranges[i].species);act(6000);assert(areaRow()==i);
  for(int j=0;j<ranges[i].count;j++){assert(locationIndex==j);render(0,NULL);clicks(1);}assert(!locationIndex);
 }
 for(game=1;game<=53;game++){
  lastGame=step=0;page=12;render(0,NULL);
  for(int i=0;i<routeLength();i++){assert(step==i);render(0,NULL);clicks(1);}
  assert(step==0);clicks(2);assert(page==13);clicks(2);assert(page==12);
 }
 act(8010);assert(page==12&&game==9&&step==3);
 optionCount=3;optionIndex=0;optionsId[0]=25;optionsId[1]=2025;optionsId[2]=8010;page=14;
 clicks(1);clicks(2);assert(page==4&&number==25);page=14;clicks(3);assert(!page);
 for(int t=0;t<110;t++)stripe(t);
 openIndex();for(int i=0;i<homePos(1);i++)dexPress(true,1);assert(homeCursor==1);dexPress(false,1);assert(page==15);
 openIndex();dexPress(false,2);assert(page==QUICK);dexPress(false,2);assert(page==HOME);for(int i=0;i<homePos(2);i++)dexPress(true,1);assert(homeCursor==2);dexPress(false,1);assert(page==13);render(0,NULL);clicks(2);assert(page==READER&&step==3);
 openIndex();dexPress(false,1);assert(!page);dexPress(true,1);int selected=number;dexPress(false,1);assert(page==1&&number==selected);
 dexPress(false,3);assert(page==7);dexPress(true,1);assert(choice==17);dexPress(true,1);assert(choice==3);for(int i=0;i<12;i++)dexPress(true,1);assert(choice==18);dexPress(false,1);assert(page==HOME);
 digitsStart();dexPress(true,1);dexPress(false,1);assert(place==1&&digits[0]==1);
 enter(25);choice=16;
 f=fopen("screens.raw","wb");assert(f);
 for(int i=-2;i<=7;i++){
  if(i==-2)stripe(0);else if(i==-1)scan(6,12);else {page=i;render(2,NULL);}
  fwrite(display,1,sizeof display,f);
 }
 act(3500);render(0,NULL);fwrite(display,1,sizeof display,f);
 act(4000+12*18);render(0,NULL);fwrite(display,1,sizeof display,f);
 power_screen(66);fwrite(display,1,sizeof display,f);
 act(8010);render(0,NULL);fwrite(display,1,sizeof display,f);
 act(6000);render(0,NULL);fwrite(display,1,sizeof display,f);
 page=14;render(0,NULL);fwrite(display,1,sizeof display,f);
 fclose(f);
 puts("1025 species, names, clips, 8200 page draws, 1025 number searches, wrap and menu passed");
 return 0;
}
