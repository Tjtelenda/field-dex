#pragma once
#include "trainer_store.h"
typedef struct {
 Individual egg[8];
 uint16_t heat[8];
 uint8_t boost[8],shell[8],active,uses;
 uint32_t nextSerial,ordinal,savedTides;
} EggStore;
static EggStore eggStore;
