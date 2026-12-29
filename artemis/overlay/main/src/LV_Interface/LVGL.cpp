#include "LVGL.h"
#include "Services/Console.h"
#include "Screens/Radio.h"
#include <lvgl.h>
#include "LVScreen.h"
#include "InputLVGL.h"
#include "Util/Services.h"
#include "Services/SleepMan.h"

LVGL::LVGL(Display& display) : Threaded("LVGL", 13 * 1024, 6, 1), display(display){
	lv_init();
	lv_disp_draw_buf_init(&lvDrawBuf, drawBuffer, nullptr, sizeof(drawBuffer) / 2);

	lv_disp_drv_init(&lvDispDrv);
	lvDispDrv.hor_res = 128;
	lvDispDrv.ver_res = 128;
	lvDispDrv.flush_cb = flush;
	lvDispDrv.draw_buf = &lvDrawBuf;
	lvDispDrv.user_data = this;
	lvDisplay = lv_disp_drv_register(&lvDispDrv);
}

LVGL::~LVGL(){
	stop();
}

void LVGL::flush(lv_disp_drv_t* dispDrv, const lv_area_t* area, lv_color_t* pixels){
	auto lvgl = static_cast<LVGL*>(dispDrv->user_data);
	auto lgfx = lvgl->display.getLGFX();

	auto x = area->x1;
	auto y = area->y1;
	auto w = (area->x2 - area->x1 + 1);
	auto h = (area->y2 - area->y1 + 1);
	// Wipe the dirty region of the final display buffer in place. No extra
    // LVGL object, image decoding, intermediate drawing or mask allocations.
    if(lvgl->sweeping && w>0 && h>0 && w*h<=128*Rows){
        unsigned age=lv_tick_get()-lvgl->sweepStart;
        if(age<156){
            int left=185-int((155-age)*(155-age)/118);
            for(int row=0;row<h;row++){
                int edge=left-((row+y)/8)*2;
                for(int col=0;col<w;col++){
                    int distance=x+col-edge;
                    if(distance>=-6)pixels[row*w+col]=lv_color_hex(distance>=0?0x080e1b:distance>=-2?0xf56631:distance>=-5?0xffb342:0xffebbf);
                }
            }
        }
    }
    auto data = &pixels->full;

	lgfx.pushImage(x, y, w, h, data);

	lv_disp_flush_ready(dispDrv);
}

void LVGL::loop(){
    radioIdle();Console::tick();
	auto sleep = (SleepMan*) Services.get(Service::Sleep);
	if(sleep){
		sleep->loop();
	}

	// TODO this rly should have a lock on it, but unfortunately the system is made this way:
	// TODO screens start other screens in their own loop which would lock the thread forever, should ideally be some kind of a queue that automatically starts new after looping current
	if(currentScreen){
		currentScreen->loop();
	}

	if(currentScreen && sweeping){
        auto age=lv_tick_get()-sweepStart;
        lv_obj_invalidate(*currentScreen);
        if(age>165)sweeping=false;
    }
    auto ttn = lv_timer_handler();
	if(ttn <= 0 || ttn > LV_DISP_DEF_REFR_PERIOD) ttn = 1;
	vTaskDelay(ttn);
}

void LVGL::startScreen(std::function<std::unique_ptr<LVScreen>()> create){
    bool entering=currentScreen && currentScreen->isRunning();
    sweeping=false;
    stopScreen();

//	std::lock_guard lock(mutex);
	lv_obj_t* tmp = lv_obj_create(nullptr);
	lv_scr_load_anim(tmp, LV_SCR_LOAD_ANIM_NONE, 0, 0, false);

	currentScreen.reset();

	currentScreen = create();
	currentScreen->start(this);
    if(entering){sweepStart=lv_tick_get();sweeping=true;}
	lv_scr_load_anim(*currentScreen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
}

void LVGL::stopScreen(){
//	std::lock_guard lock(mutex);
	if(!currentScreen) return;
	currentScreen->stop();
	lv_indev_set_group(InputLVGL::getInstance()->getIndev(), nullptr);
}

lv_disp_t* LVGL::disp() const{
	return lvDisplay;
}

void LVGL::rotateScreen(bool rotation){
	display.setRotation(rotation);
}
