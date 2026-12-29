#pragma once
#include "LV_Interface/LVScreen.h"
#include "Util/Events.h"
#include "Devices/Input.h"
#include "StationArt.h"
#include "Attitude.h"
class Station final : public LVScreen{
    EventQueue queue{16};
    lv_obj_t* canvas;
    lv_color_t pixels[128*128];
    Reveal reveal;
    int slide=0; uint32_t clicked=0;
    Surface s;
    Attitude attitude;
    uint32_t retryAt=0;
    Games game;
    int first=0,count=1,page=0,edit=0,alarm=0,vol=0,shakes=0;
    bool active=false,hold=false,adjust=false,remoteOK=false;
    uint32_t last=0,pressed=0,gesture=0,shook=0,activity=0,remoteAt=0;
    int remoteKey=0;

    void draw(uint32_t now);
    void handle(int key,uint32_t now);
    void loop() override;
    void onStart() override;
    void onStop() override;
    void remote(uint32_t now);
    void leave();
public:
    explicit Station(int start=0,int length=1);
};
