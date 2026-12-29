#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#ifdef ESP_PLATFORM
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#endif
// Raw table and 12-bit, 12 dB ADC1/CH1 setup from Xorigin AIPI Lite:
// https://github.com/78/xiaozhi-esp32/tree/b6e44101f14df1fbe386b6236bfab41ae0dd59b1/main/boards/xorigin/aipi-lite
// This is a board-specific *estimate*, not a calibrated cell voltage.
// Do not use a USB host, voltage level, or unverified GPIO polarity as
// evidence of charge, battery presence, or completion. Never drive the latch.
typedef struct {
 uint32_t sampleTime,goodTime;
 int raw,percent,pin,sum,lo,hi;
 uint8_t count,pinCount;
 bool started;
 int candidate;
} BatteryState;
static BatteryState batteryState={.raw=-1,.percent=-1,.pin=-1,.candidate=-1};
static inline int batteryCurve(int value){
 static const uint16_t levels[]={1480,1581,1663,1750,1840,1980};
 if(value<levels[0]||value>levels[5])return -1;
 for(int i=1;i<=5;i++)if(value<=levels[i])
  return (i-1)*20+20*(value-levels[i-1])/(levels[i]-levels[i-1]);
 return -1;
}
static inline void batteryReset(void){
 batteryState=(BatteryState){.raw=-1,.percent=-1,.pin=-1,.candidate=-1};
}
static inline int batteryRaw(void){return batteryState.raw;}
static inline int batteryPercent(void){return batteryState.percent;}
static inline int batterySignal(void){return batteryState.pin;}
static inline int batteryCharging(void){
 // GPIO8 polarity conflicts between Xorigin and github.com/DaveMath/AIPI-Screen.
 // GPIO21 is also listed as CHRG by github.com/bcarroll/aipi-lite.
 return -1;
}
static inline const char *batteryLabel(void){
 static char label[8];
 int p=batteryPercent();
 if(p<0)return "--";
 snprintf(label,sizeof label,"E%u",(unsigned)p%101u);
 return label;
}
static inline bool batteryObserve(uint32_t ms,int raw,int level){
 BatteryState *b=&batteryState;
 const int old=b->percent;
 // Clear partial windows after long sleeps. Wrap-safe for the 32-bit ms clock.
 if(b->started&&ms-b->sampleTime>70000u){batteryReset();}
 b->started=true;b->sampleTime=ms;
 if(level<0||level>1||level!=b->candidate){
  b->pin=-1;b->candidate=level;b->pinCount=(level==0||level==1)?1:0;
 }else if(b->pinCount<3&&++b->pinCount==3)b->pin=level;
 b->raw=(raw>=0&&raw<=4095)?raw:-1;
 if(batteryCurve(b->raw)<0){
  b->count=0;b->percent=-1;
  return old!=b->percent;
 }
 if(!b->count){b->sum=0;b->lo=b->hi=raw;}
 if(raw<b->lo)b->lo=raw;
 if(raw>b->hi)b->hi=raw;
 b->sum+=raw;
 if(++b->count==3){
  // Reject unstable groups spanning more than the smallest raw calibration band.
  b->percent=b->hi-b->lo>82?-1:batteryCurve(b->sum/3);
  b->count=0;b->goodTime=ms;
 }
 return old!=b->percent;
}
static inline bool batteryDue(uint32_t ms){
 BatteryState *b=&batteryState;
 if(!b->started)return true;
 const uint32_t interval=b->count?1000u:b->percent<0?3000u:58000u;
 return ms-b->sampleTime>=interval;
}
#ifdef ESP_PLATFORM
static adc_oneshot_unit_handle_t batteryAdc;
static bool batteryPinReady;
#endif
static inline bool batteryInit(void){
 batteryReset();
#ifdef ESP_PLATFORM
 if(batteryAdc)return true;
 int pin=-1;
 if(adc_oneshot_channel_to_io(ADC_UNIT_1,ADC_CHANNEL_1,&pin)!=ESP_OK||pin!=2)return false;
 adc_oneshot_unit_init_cfg_t unit={.unit_id=ADC_UNIT_1};
 if(adc_oneshot_new_unit(&unit,&batteryAdc)!=ESP_OK){batteryAdc=NULL;return false;}
 adc_oneshot_chan_cfg_t cfg={.atten=ADC_ATTEN_DB_12,.bitwidth=ADC_BITWIDTH_12};
 if(adc_oneshot_config_channel(batteryAdc,ADC_CHANNEL_1,&cfg)!=ESP_OK){
  adc_oneshot_del_unit(batteryAdc);batteryAdc=NULL;return false;
 }
 // Passive diagnostic input. No pull-ups, interrupts, PWM, or power control.
 gpio_config_t io={.pin_bit_mask=1ULL<<GPIO_NUM_8,.mode=GPIO_MODE_INPUT,
  .pull_up_en=GPIO_PULLUP_DISABLE,.pull_down_en=GPIO_PULLDOWN_DISABLE,
  .intr_type=GPIO_INTR_DISABLE};
 batteryPinReady=gpio_config(&io)==ESP_OK;
 return true;
#else
 return false;
#endif
}
static inline bool batteryPoll(uint32_t ms){
#ifdef ESP_PLATFORM
 if(!batteryAdc||!batteryDue(ms))return false;
 int raw=-1;
 if(adc_oneshot_read(batteryAdc,ADC_CHANNEL_1,&raw)!=ESP_OK)raw=-1;
 return batteryObserve(ms,raw,batteryPinReady?gpio_get_level(GPIO_NUM_8):-1);
#else
 (void)ms;return false;
#endif
}
