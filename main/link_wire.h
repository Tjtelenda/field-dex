#pragma once
#include <stdint.h>
#include <stdbool.h>
enum {LC_READY=80,LC_CALL,LC_REPLY,LC_END,LC_ACK};
typedef struct {uint32_t sent,served;uint8_t reply;} LinkWire;
// The game chooses the clock for each transfer independently of pairing role.
// Advance the external-clock CPU once only, even if a response was lost.
static int lcCall(LinkWire *w,uint32_t seq,bool armed,uint8_t value){
 if(seq&&seq==w->served)return 1;
 if(!armed||!seq||seq!=w->served+1)return 0;
 w->served=seq;w->reply=value;return 2;
}
