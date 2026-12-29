#pragma once
#include <atomic>
#include <cstdint>
namespace Console {
struct Options {
    uint16_t alarm[3]={420,480,540};
    uint8_t enabled=0,profile=1,motion=0,separation=0;
};
extern bool openAuth;
extern std::atomic<bool> theater;
extern Options opts;
extern std::atomic<int> profile;
extern std::atomic<bool> down;
extern uint32_t steps,history[12],runtime,minutes;
extern int64_t timerEnd;
extern int timerMode;
extern float roll,pitch,spin,turn,impact;
extern uint32_t sample;
extern float normal,twistZ;
void tick();
bool due();
bool timed();
void save();
void signal(int type);
}
