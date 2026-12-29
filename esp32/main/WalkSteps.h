#pragma once
#include "model.h"
namespace FieldWalk {
struct Counter {
 uint16_t base{};
 uint64_t when{};
 bool valid=false;
 uint32_t delta(uint16_t value,uint64_t now){
    uint16_t inc=uint16_t(value-base);
    bool plausible=valid&&now>=when&&inc<=(now-when)/150+16;
    base=value;when=now;valid=true;
    return plausible?inc:0;
 }
};
struct Ledger {
 // Keep the original ledger size and all offsets, including for old trips.
 enum Mode:uint32_t { ALL=0x46574b31, ACTIVE, RETURNED, ASK };
 uint32_t schema=ALL;
 bool away()const{return owner.id&&schema!=RETURNED;}
 bool sleepSteps()const{return !away()||schema!=ACTIVE;}
 WlBinding owner{};
 WlEntry partner{},requested{};
 WlOffer pending{};
 uint32_t total=0;
 bool record(uint32_t n){
    if(!away()||n>UINT32_MAX-total)return false;
    total+=n;return true;
 }
 bool matches(WlBinding b) const {
    return owner.id==b.id&&owner.trip==b.trip&&owner.credited==b.credited;
 }
 bool pendingMatches(WlBinding b) const {
    if(!pending.to)return false;
    WlBinding predicted{};uint32_t delta=0;
    return wlPlan(owner,pending,&predicted,&delta)!=WL_BAD&&predicted.id==b.id&&predicted.trip==b.trip&&predicted.credited==b.credited;
 }
 bool accept(WlBinding b,WlEntry entry){
    if(!pendingMatches(b)||entry.id!=pending.to||pending.total>total)return false;
    if(owner.id!=b.id)total-=pending.total;
    owner=b;partner=entry;pending={};requested={};return true;
 }
};
}
