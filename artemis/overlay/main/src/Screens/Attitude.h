#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>
// Gravity expressed in sensor coordinates. No magnetic heading.
struct Attitude {
 float x=0,y=0,z=0,bank=0,elevation=0;
 uint32_t last=0,good=0;
 bool ready=false;
 void step(uint32_t now,float a,float b,float c,float gx,float gy,float gz,bool flip){
    float dt=(now-last)*.001f;last=now;
    float g=sqrtf(a*a+b*b+c*c);
    bool stable=g>.87f && g<1.13f;
    if(dt>.18f || now-good>350)ready=false;
    if(!ready){
        if(!stable)return;
        x=a/g;y=b/g;z=c/g;
    }else{
        float u=x+dt*(y*gz-z*gy),v=y+dt*(z*gx-x*gz),w=z+dt*(x*gy-y*gx);
        float f=stable?dt/(.24f+dt):0;
        x=u*(1-f)+(stable?f*a/g:0);
        y=v*(1-f)+(stable?f*b/g:0);
        z=w*(1-f)+(stable?f*c/g:0);
    }
    float n=sqrtf(x*x+y*y+z*z);
    if(!(n>.5f)){ready=false;return;}
    x/=n;y/=n;z/=n;
    if(stable)good=now;
    ready=true;
    float dir=flip?-1.f:1.f;
    bank=atan2f(-dir*x,-dir*y);
    elevation=atan2f(z,hypotf(x,y));
 }
 bool valid()const{return ready && hypotf(x,y)>.16f;}
};
