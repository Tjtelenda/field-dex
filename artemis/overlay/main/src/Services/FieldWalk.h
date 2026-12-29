#pragma once
#include <stdint.h>
class IMU;
struct Surface;
namespace FieldWalk {
void sample(IMU& imu,bool force=false);
void standby(IMU& imu,bool entering);
void beforeReset(IMU& imu);
void checkpoint(IMU& imu);
void open();
void close();
void press(int direction,uint32_t now);
void tick(uint32_t now);
bool busy();
bool counterOK();
const char* draw(Surface& s,uint32_t now);
}
