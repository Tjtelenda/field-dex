#pragma once
#include "families.h"
#include "biomes.h"
static uint8_t attention[8][3];
// Index in the sorted list of eligible species, zero denotes a vacancy.
static uint16_t homeIndex[8][3];
static int resident(int z,int slot){return residents[homeIndex[z][slot]];}
static int residentIndex(int species){
 for(int i=1;i<=988;i++)if(residents[i]==species)return i;
 return 0;
}
static int eggSpecies(uint32_t ordinal){
 return nurseryPool[(ordinal%442+book.seed%442)%442];
}
#include "individuals.h"
#ifndef ESP_PLATFORM
// Test fixtures follow the same slot ownership as a hatching.
static bool arrive(int z,int species){
 if(!residentIndex(species)||nativeArea[species]!=z||homeIndex[z][2]||colony.used>=MAX_PARTNERS)return false;
 int slot=++colony.used;
 colony.member[slot]=makeLife(species,0x80000000u+slot);
 return seatMember(z,slot);
}
#endif
