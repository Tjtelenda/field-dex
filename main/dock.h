#pragma once
// Live host traffic, not USB power alone. Suppress momentary SOF dropouts.
static uint32_t lastHostTick;
static bool hostSeen;
static bool dockUpdate(uint32_t ms,bool sof){
 if(sof){lastHostTick=ms;hostSeen=true;}
 else if(hostSeen&&ms-lastHostTick>=2500)hostSeen=false;
 return hostSeen;
}
static inline bool idleSleep(bool docked,uint32_t elapsed,bool requested){
 return requested||(!docked&&elapsed>=30000);
}
