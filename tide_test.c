#define main prior
#include "research_test.c"
#undef main
int main(){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();shots=fopen("private/tide.raw","wb");assert(shots);
 for(int i=0;i<FISH_COUNT;i++){
  int id=shoalDex[i];assert(frame_start[id]);
  uint32_t mm=word(record(id)+6)*100,g=word(record(id)+8)*100;
  assert(mm&&g);
  for(int j=0;j<2000;j++){
   rollFish(i);assert(fishMM>=mm*8/10&&fishMM<=mm*12/10&&fishGrams>=g*64/100&&fishGrams<=g*144/100);
  }
  campAt(FISH);liveStart();tr.catchId=i;tr.rarity=i<48?i%6:6;rollFish(i);tr.age=20;
  if(i==0)capture();
  tr.stage=1;if(i==0)capture();
  tr.stage=2;if(i==0){capture();tr.fightPhase=REEL_BURST;capture();}
  assert(recordFish(i));finishTrip(true);tr.age=20;researchDraw();
  if(i==0||i==55)capture();
  inputResearch(true);assert(tr.sel==1&&tr.scene==REPORT);researchDraw();
  if(i==0||i==55)capture();
  inputResearch(true);assert(tr.scene==REPORT&&tr.endPage==RESULT_CARD);for(int p=0;p<10&&tr.scene==REPORT;p++)inputResearch(true);assert(tr.scene==CAMP);
  assert(journalAppend()&&journalRead()&&catchBest(id).species==id);
 }
 campAt(ATLAS);goBrief();tr.sel=2;
 for(int i=0;i<=FISH_COUNT;i++){assert(tr.stage==i);researchDraw();if(!i||i==1||i==48||i==56)capture();inputResearch(false);}
 assert(!tr.stage);fclose(shots);
 puts("112000 measurement rolls, 56 species, all catch views, end cards, journal navigation and reload passed");
}
