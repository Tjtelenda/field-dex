#pragma once
#include "Services/PowerKey.h"
#include "Services/SleepMan.h"
#include "Services/Console.h"
#include "Services/StatusCenter.h"
#include "Screens/Radio.h"
#include "Screens/TLCanvas.h"
#include "Screens/MainMenu/MainMenu.h"
#include "Util/Services.h"
#include "Util/stdafx.h"
class PowerOff final:public LVScreen{
    lv_obj_t* art=nullptr;
    EventQueue queue{8};
    bool ready=false,held=false,failed=false;
    uint32_t start=0,last=0;
    void onStart() override{Events::listen(Facility::Input,&queue);}
    void onStop() override{Events::unlisten(&queue);}
    void loop() override{
        auto input=static_cast<Input*>(Services.get(Service::Input));
        if(!input)return;
        uint32_t now=millis();
        Event e{};
        while(queue.get(e,0)){
            auto k=*static_cast<Input::Data*>(e.data);free(e.data);
            if(k.btn==Input::Alt && k.action==Input::Data::Press){
                transition([](){return std::make_unique<MainMenu>();});return;
            }
            if(k.btn==Input::Select && k.action==Input::Data::Press && ready && !held && !failed && art){
                held=true;start=now;
            }else held=false;
        }
        if(!input->getState(Input::Select)){ready=true;held=false;}
        if(held && now-start>=1600){
            held=false;
            if(input->getState(Input::Alt) || !PowerKey::arm()){
                rtc_gpio_deinit(PowerKey::pin);failed=true;
            }else{
                radioRelease();
                auto bl=static_cast<BacklightBrightness*>(Services.get(Service::Backlight));
                auto audio=static_cast<ChirpSystem*>(Services.get(Service::Audio));
                if(audio){audio->setMute(true);audio->stop();}
                if(bl)bl->fadeOut();
                PowerKey::outputs(true);
                auto imu=static_cast<IMU*>(Services.get(Service::IMU));
                if(imu)imu->shutdown();
                esp_deep_sleep_start();
            }
        }
        if(art && now-last>=40){
            last=now;
            TL::paint(art,now/55%6000).power(held?(now-start)*100/1600:0,failed);
        }
    }
public:
    PowerOff(){art=TL::panel(*this,128,128);}
};
