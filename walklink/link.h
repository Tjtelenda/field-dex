#pragma once
#include "model.h"
static unsigned wlRoster(WlEntry out[25]);
static WlBinding wlCurrent(void);
static bool wlCommit(WlBinding next,uint64_t oldId,uint32_t delta);
#include "aipi.h"
