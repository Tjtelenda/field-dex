#include "main/portable.h"
#include "main/WalkSteps.h"
#include <cassert>
#include <cstdio>
int main(){
 FieldWalk::Peaks p;
 for(unsigned i=0;i<250;i++)p.sample(0,0,1,i*40);
 assert(!p.total);
 for(unsigned i=0;i<250;i++)p.sample(0,1+.2*sin(i*6.283185307/12.5),0,10000+i*40);
 assert(p.total>=18&&p.total<=20);
 auto n=p.total;
 for(unsigned i=0;i<100;i++)p.sample(0,0,i%2?3:1,20000+i*40);
 assert(p.total==n);
 FieldWalk::Counter c;assert(!c.delta(65530,0)&&c.delta(4,5500)==10&&!c.delta(0,5540));
 puts("PASS stillness, cadence, impulse rejection, wrap and reset");
}
