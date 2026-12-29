#pragma once
#include "catch_records.h"
static uint32_t fishMM,fishGrams;
static bool recordLength,recordMass,lakeLength,lakeMass;
static void rollFish(int slot){
 const uint8_t *r=record(shoalDex[slot]);
 // Two independent triangular size rolls, 80..120% of the species base.
 // The weight scalar multiplies the size-adjusted base. Integer nearest rounding.
 uint64_t a=510+dice(128)+dice(129),b=510+dice(128)+dice(129);
 fishMM=(word(r+6)*100u*a*2+637)/1275;
 fishGrams=(word(r+8)*100u*a*b*4+812812)/1625625;
 tr.catchSize=(fishMM+5)/10;
 recordLength=recordMass=lakeLength=lakeMass=false;
}
static bool recordFish(int slot){
 int id=shoalDex[slot];CatchRecord old=catchBest(id);
 bool first=!old.mm;
 if(slot<FISH_REGULAR){
  first=!(book.net[slot/8]&(1u<<(slot%8)));
  book.net[slot/8]|=1u<<(slot%8);
 }
 recordLength=fishMM>old.mm;recordMass=fishGrams>old.grams;
 lakeLength=fishMM>catchLongest().mm;lakeMass=fishGrams>catchHeaviest().grams;
 catchRecord(id,fishMM,fishGrams);
 return first;
}
