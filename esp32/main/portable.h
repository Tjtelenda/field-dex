#pragma once
#include <stdint.h>
#include <math.h>
namespace FieldWalk {
enum Page { HOME, WAIT, MATCH, READ, CHOOSE, SEND_DATA, RESULT, FAILED, OPTIONS };
struct View { Page page; uint32_t code,total; char name[15]; int index,count; bool screenOff; const char* error; };
View view();
void open();
void press(int direction,uint32_t nowMs);
void tick(uint32_t nowMs);
void close();
void checkpoint();
void invalidate();
void steps(uint16_t cumulative,uint64_t nowMs);
void acceleration(float xG,float yG,float zG,uint64_t nowMs);
// Use one source only. Tune thresholds on your enclosure before relying on counts.
struct Peaks {
 float baseline=1;
 bool armed=false,valid=false;
 uint64_t last=0,peak=0;
 uint16_t total=0;
 bool sample(float x,float y,float z,uint64_t ms){
  float g=sqrtf(x*x+y*y+z*z);
  if(!isfinite(g)||g<0.3f||g>2.6f){armed=false;return false;}
  if(!valid||ms<last||ms-last>300){baseline=g;armed=false;valid=true;peak=ms;}
  last=ms;baseline+=0.045f*(g-baseline);
  if(g-baseline<-.055f)armed=true;
  if(!armed||g-baseline<.095f)return false;
  armed=false;
  if(ms-peak<260)return false;
  peak=ms;++total;return true;
 }
};
}
