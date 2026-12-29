#include <assert.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include "main/battery.h"
int main(void){
 assert(!batteryInit()&&!batteryPoll(0));
 assert(batteryPercent()<0&&batteryRaw()<0&&batterySignal()<0&&batteryCharging()<0);
 assert(!strcmp(batteryLabel(),"--"));
 int adc[]={1480,1581,1663,1750,1840,1980};
 for(int i=0;i<6;i++)assert(batteryCurve(adc[i])==i*20);
 for(int i=-1;i<=4096;i++){
  if(i<1480||i>1980)assert(batteryCurve(i)==-1);
  else if(i>1480)assert(batteryCurve(i)>=batteryCurve(i-1));
 }
 assert(!batteryObserve(0,1750,0));
 assert(!batteryObserve(1000,1750,0));
 assert(batteryObserve(2000,1750,0));
 assert(!strcmp(batteryLabel(),"E60")&&batteryRaw()==1750);
 assert(batterySignal()==0&&batteryCharging()<0);
 assert(!batteryDue(59999)&&batteryDue(60000));
 assert(!batteryObserve(60000,1980,1)&&batterySignal()<0);
 assert(!batteryDue(60999)&&batteryDue(61000));
 assert(!batteryObserve(61000,1980,1));
 assert(batteryObserve(62000,1980,1)&&batterySignal()==1);
 assert(!strcmp(batteryLabel(),"E100")&&batteryCharging()<0);
 assert(batteryObserve(200000,1980,1)&&batteryPercent()<0);
 assert(!batteryObserve(201000,1510,0));
 assert(!batteryObserve(202000,1950,1)&&batteryPercent()<0&&batterySignal()<0);
 batteryReset();
 uint32_t start=UINT32_MAX-750;
 batteryObserve(start,1581,0);assert(!batteryDue(100)&&batteryDue(249));
 batteryObserve(249,1581,1);batteryObserve(1249,1581,1);
 assert(batteryPercent()==20&&batterySignal()==-1);
 assert(batteryObserve(1250,-1,-1)&&batteryRaw()==-1);
 assert(!batteryObserve(2500,4095,-1)&&batteryRaw()==4095&&batteryPercent()==-1);
 assert(!batteryObserve(3500,4096,-1)&&batteryRaw()==-1);
 assert(!batteryObserve(4500,0,-1)&&batteryRaw()==0&&batteryPercent()==-1);
 puts("Battery model: boundaries, monotonic ADC, noise, sleep, stale/error, ms wrap, charge ambiguity OK");
}
