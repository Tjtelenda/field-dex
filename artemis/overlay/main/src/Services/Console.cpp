#include "Console.h"
#include "FieldWalk.h"
#include "BLE/ConMan.h"
#include "Time.h"
#include "StatusCenter.h"
#include "Devices/IMU.h"
#include "Util/Services.h"
#include "esp_timer.h"
#include "nvs.h"
#include <lvgl.h>
#include <cmath>
#include <cstring>
namespace Console {
bool openAuth=false;
std::atomic<bool> theater{false};
Options opts;
std::atomic<int> profile{1};
std::atomic<bool> down{false};
uint32_t steps=0,history[12]{},runtime=0,minutes=0,sample=0;
int64_t timerEnd=0;
int timerMode=0;
float normal=0,twistZ=0;
float roll=0,pitch=0,spin=0,turn=0,impact=1;
static int lastAlarm[3]={-1,-1,-1};
static void config(bool write){
    nvs_handle_t h;
    if(!nvs_open("cassette",write?NVS_READWRITE:NVS_READONLY,&h)){
        if(write){
            if(!nvs_set_blob(h,"options",&opts,sizeof(opts)))nvs_commit(h);
        }else{
            size_t n=sizeof(opts);Options temp;
            if(!nvs_get_blob(h,"options",&temp,&n) && n==sizeof(opts) && temp.profile<4 &&
               temp.alarm[0]<1440 && temp.alarm[1]<1440 && temp.alarm[2]<1440)opts=temp;
        }
        nvs_close(h);
    }
    profile=opts.profile;
}
void save(){config(true);}
bool timed(){return !theater && (opts.enabled || timerEnd);}
static int alarmHit(){
    auto clock=static_cast<Time*>(Services.get(Service::Time));
    if(!clock || !opts.enabled)return -1;
    auto t=clock->getTime();
    int day=t.tm_year*366+t.tm_yday;
    for(int i=0;i<3;i++)if((opts.enabled&(1<<i)) && t.tm_hour*60+t.tm_min==opts.alarm[i] && lastAlarm[i]!=day)return i;
    return -1;
}
bool due(){return (timerEnd && esp_timer_get_time()>=timerEnd) || alarmHit()>=0;}
void signal(int type){
    auto status=static_cast<StatusCenter*>(Services.get(Service::Status));
    if(status)status->pulse(type);
}
static lv_obj_t* banner=nullptr;
static uint32_t until=0;
static void show(const char* text,uint32_t now,int type){
    if(theater)return;
    if(!banner){
        banner=lv_label_create(lv_layer_top());
        lv_obj_set_width(banner,124);lv_obj_align(banner,LV_ALIGN_TOP_MID,0,2);
        lv_obj_set_style_bg_opa(banner,LV_OPA_COVER,0);
        lv_obj_set_style_bg_color(banner,lv_color_hex(0xffbc48),0);
        lv_obj_set_style_text_color(banner,lv_color_hex(0x0a111d),0);
        lv_obj_set_style_text_align(banner,LV_TEXT_ALIGN_CENTER,0);
        lv_obj_set_style_pad_all(banner,4,0);
    }
    lv_label_set_text(banner,text);until=now+7000;signal(type);
}
void tick(){
    static bool init=false;
    if(!init){config(false);init=true;}
    uint32_t now=esp_timer_get_time()/1000;
    if(banner && (theater || int32_t(now-until)>=0)){lv_obj_del(banner);banner=nullptr;}
    static uint32_t slow=0;
    if(now-slow>=500){
        slow=now;
        int a=alarmHit();
        if(a>=0){
            auto t=static_cast<Time*>(Services.get(Service::Time))->getTime();
            lastAlarm[a]=t.tm_year*366+t.tm_yday;
            show(a==0?"ALARM 01":a==1?"ALARM 02":"ALARM 03",now,6);
        }
        if(timerEnd && esp_timer_get_time()>=timerEnd){
            timerEnd=0;show(timerMode?"BREAK COMPLETE":"FOCUS COMPLETE",now,6);
            timerMode=1-timerMode;
        }
        auto battery=static_cast<Battery*>(Services.get(Service::Battery));
        static int start=-1;static uint32_t since=0;
        if(battery){
            int pct=battery->getPerc();
            if(battery->getChargingState()!=Battery::ChargingState::Unplugged){start=-1;runtime=0;}
            else if(start<0 || pct>start){start=pct;since=now;runtime=0;}
            else if(start-pct>=3 && now-since>=300000)runtime=(now-since)/1000ULL*pct/(start-pct)/60;
        }
        static uint32_t lost=0;static bool linked=false;
        auto phone=static_cast<Phone*>(Services.get(Service::Phone));
        static uint32_t diag=0;
        if(battery && phone && now-diag>4000 && battery->getChargingState()!=Battery::ChargingState::Unplugged){
            diag=now;
            printf("TL STATUS bt=%d phone=%d pct=%d acc_mg=%d,%d,%d\n",int(ConMan.hasTransport()),int(phone->getPhoneType()==Phone::PhoneType::IPhone),int(battery->getPerc()),int(pitch*1000),int(roll*1000),int(normal*1000));
        }
        if(phone && phone->isConnected()){linked=true;lost=0;}
        else if(linked){
            if(!lost)lost=now;
            if(now-lost>10000){linked=false;if(opts.separation)show("PHONE LOST",now,5);}
        }
    }
    auto imu=static_cast<IMU*>(Services.get(Service::IMU));
    if(!imu || now-sample<32)return;
    sample=now;
    auto s=imu->getSample();
    normal=s.accelZ;twistZ=s.gyroZ;roll=s.accelY;pitch=s.accelX;spin=s.gyroX;turn=s.gyroY; // X twists across the wrist. Y is the perpendicular axis.
    impact=sqrtf(roll*roll+pitch*pitch+s.accelZ*s.accelZ);
    down=opts.motion && s.accelZ<-.78;
    static uint32_t period=0;
    if(now/300000!=period){
        uint32_t gap=now/300000-period;period=now/300000;
        for(int i=11;i>=0;i--)history[i]=gap<=unsigned(i)?history[i-gap]:0;
    }
    FieldWalk::sample(*imu);
    minutes=now/60000;
}
}
