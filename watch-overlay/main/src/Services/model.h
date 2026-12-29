#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
typedef struct {uint64_t id; uint16_t species; uint8_t egg,shiny; char name[14];} WlEntry;
typedef struct {uint64_t id; uint32_t trip,credited;} WlBinding;
typedef struct {uint64_t id,to; uint32_t trip,total;} WlOffer;
enum {WL_BAD, WL_REPEAT, WL_UPDATE};
// Cumulative totals. Exactly one outstanding owner change can be recovered after a lost ACK.
// A trip number is monotonic and never reused (including when switching back).
static inline int wlPlan(WlBinding b,WlOffer in,WlBinding *next,uint32_t *delta){
    *next=b;*delta=0;
    if(!in.to||(!in.id&&(in.total||in.trip))||(in.id&&!in.trip))return WL_BAD;
    if(in.id!=b.id||in.trip!=b.trip){
        return in.id!=in.to&&in.to==b.id&&in.trip!=UINT32_MAX&&b.trip==in.trip+1&&!b.credited?WL_REPEAT:WL_BAD;
    }
    if(in.total<b.credited)return WL_BAD;
    *delta=in.total-b.credited;
    if(in.to==b.id){
        next->credited=in.total;
        return *delta?WL_UPDATE:WL_REPEAT;
    }
    if(b.trip==UINT32_MAX)return WL_BAD;
    next->id=in.to;next->trip=b.trip+1;next->credited=0;
    return WL_UPDATE;
}
