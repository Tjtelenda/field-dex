#pragma once
// Per stable colony slot, never keyed by species or by a changeable seat.
typedef struct {
 uint8_t routes,games,fish,season;
} TrailBadges;
typedef struct {
 uint32_t steps,partnerSerial,xp,coins;
 uint16_t species,egg,bond,berry,heat,guest;
 uint8_t route,clears,perks,ribbons,shiny,eggTrip,ore,shards,candy,uses;
} TrailReport;
typedef struct {
 TrailBadges badge[961]; // entry zero intentionally unused
 struct {
  uint16_t meters[6],visits[6];
  uint32_t trip;
  uint8_t active,route,fragments,stones;
  uint16_t eggsIssued,bonusHatched;
  uint8_t discovered[56];
  TrailReport report;
 } log;
} TrailData;
_Static_assert(sizeof(TrailData)<=4096,"trail archive");
enum { TRAIL_SPECIAL=0x20000000,TRAIL_MASK=63,TRAIL_CHAMPION=64 };
