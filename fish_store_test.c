#define main original_main
#include "research_test.c"
#undef main
#include "main/walk_adapter.h"
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();assert(!catchLongest().species&&!catchHeaviest().species);
 int i=recruitResident(129);assert(i);
 uint64_t walk=lifeID(&colony.member[i]);assert(wlCommit((WlBinding){walk,1,0},0,0));
 int base=lastColony;
 assert(flashmem[lastSlot*512+496]=='P'&&journalRead()&&!catchBest(129).mm&&wlTraining());
 assert(!catchRecord(0,1,1)&&!catchRecord(1026,1,1)&&!catchRecord(25,0,10));
 assert(catchRecord(129,548,3000)&&catchRecord(129,512,3040)&&catchRecord(129,630,2600));
 assert(catchDirty()&&pending&&journalAppend()&&lastColony!=base&&!catchDirty());
 assert(journalRead()&&catchBest(129).mm==630&&catchBest(129).grams==3040&&wlTraining());
 assert(!catchRecord(129,600,3000));int curr=lastColony;
 book.xp++;assert(journalAppend()&&lastColony==curr&&journalRead());
 for(lifeFault=1;lifeFault<=3;lifeFault++){
  assert(catchRecord(130,1200,1600)&&!journalAppend()&&catchDirty());
  assert(journalRead()&&!catchBest(130).mm&&catchBest(129).grams==3040&&wlTraining());
 }
 lifeFault=0;
 for(fault=1;fault<=2;fault++){
  assert(catchRecord(130,1200,1600)&&!journalAppend()&&journalRead()&&!catchBest(130).mm);
 }
 fault=0;assert(catchRecord(130,1200,1600)&&journalAppend());
 lifeFlash[lastColony*CSTRIDE+CATCH_OFFSET]^=1;
 assert(journalRead()&&!catchBest(130).mm&&catchBest(129).grams==3040&&wlTraining());
 for(int n=1;n<=CATCH_CAPACITY;n++){
  assert(catchRecord(n,10000+n,100000-n)&&journalAppend()&&journalRead());
  assert(catchBest(n).mm==10000+n&&catchBest(n).grams==100000-n);
 }
 assert(!catchRecord(200,10000,1200)&&catchRecord(1,1,UINT32_MAX)&&journalAppend());
 assert(journalRead()&&catchLongest().species==144&&catchHeaviest().species==1&&catchHeaviest().grams==UINT32_MAX);
 assert(wlCommit((WlBinding){walk,1,899},walk,899)&&journalRead()&&!wlTraining());
 assert(colony.member[i].steps==899&&catchBest(1).grams==UINT32_MAX);
 // Old reader still sees its exact original header, Colony bytes and journal.
 Block b;assert(jread(lastSlot,&b,sizeof b)&&validSlot(&b));
 assert(loadColony(b.words[118],b.words[119])&&colony.member[i].steps==899);
 printf("PASS legacy, 144 IDs, independent bests, cap, rollback, journal/stride wrap, header/body/trailer and journal faults, CRC fallback, watch. offset=%d end=%zu\n",CATCH_OFFSET,CATCH_OFFSET+sizeof catchRecords);
}
