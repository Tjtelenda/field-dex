#pragma once
// Keys are National IDs, independent of table order, edition and companion IDs.
// Each pair is two independent personal bests, not measurements of a single fish.
enum { CATCH_CAPACITY=144 };
typedef struct {uint32_t species,mm,grams;} CatchRecord;
static CatchRecord catchRecords[CATCH_CAPACITY];
static bool catchChanged;
static inline void catchReset(void){memset(catchRecords,0,sizeof catchRecords);catchChanged=false;}
static inline void catchPublished(void){catchChanged=false;}
static inline bool catchDirty(void){return catchChanged;}
static inline CatchRecord catchBest(int species){
 for(int i=0;i<CATCH_CAPACITY&&catchRecords[i].species;i++)
  if(catchRecords[i].species==(uint32_t)species)return catchRecords[i];
 return (CatchRecord){0};
}
static inline CatchRecord catchLongest(void){
 CatchRecord best={0};
 for(int i=0;i<CATCH_CAPACITY&&catchRecords[i].species;i++)
  if(catchRecords[i].mm>best.mm)best=catchRecords[i];
 return best;
}
static inline CatchRecord catchHeaviest(void){
 CatchRecord best={0};
 for(int i=0;i<CATCH_CAPACITY&&catchRecords[i].species;i++)
  if(catchRecords[i].grams>best.grams)best=catchRecords[i];
 return best;
}
static inline bool catchRecord(int species,uint32_t mm,uint32_t grams){
 if(species<1||species>1025||!mm||!grams)return false;
 for(int i=0;i<CATCH_CAPACITY;i++){
  CatchRecord *r=&catchRecords[i];
  if(r->species&&r->species!=(uint32_t)species)continue;
  if(mm<=r->mm&&grams<=r->grams)return false;
  r->species=species;
  if(mm>r->mm)r->mm=mm;
  if(grams>r->grams)r->grams=grams;
  pending=catchChanged=true;return true;
 }
 return false;
}
