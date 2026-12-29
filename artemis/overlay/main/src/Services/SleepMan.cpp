#include "SleepMan.h"
#include <esp_timer.h>
#include "Screens/Radio.h"
#include "Console.h"
#include "FieldWalk.h"
#include <esp_log.h>
#include "Screens/Lock/LockScreen.h"
#include "Util/Services.h"
#include "Screens/ShutdownScreen.h"
#include <esp_sleep.h>
#include <Util/stdafx.h>
#include "Screens/MainMenu/MainMenu.h"

static const char* tag = "SleepMan";

SleepMan::SleepMan(LVGL& lvgl) : events(12), lvgl(lvgl),
								 imu(*((IMU*) Services.get(Service::IMU))),
								 bl(*((BacklightBrightness*) Services.get(Service::Backlight))),
								 settings(*((Settings*) Services.get(Service::Settings))){

	const bool tiltDetect = settings.get().motionDetection;
	imu.enableTiltDetection(tiltDetect);
	if(tiltDetect){
		imu.setTiltDirection(IMU::TiltDirection::Lowered);

		if(checkIMUTilt(IMU::TiltDirection::Lowered)){
			waitForLower = false;
			imu.setTiltDirection(IMU::TiltDirection::Lifted);
			waitForLift = true;
			ESP_LOGI(tag, "startup while lowered!");

		}else{
			imu.setTiltDirection(IMU::TiltDirection::Lowered);
			waitForLift = false;
		}
	}

	Events::listen(Facility::Input, &events);
	Events::listen(Facility::Motion, &events);
	Events::listen(Facility::Battery, &events);


	actTime = millis();
}

SleepMan::~SleepMan(){
	Events::unlisten(&events);
}

void SleepMan::goSleep(){
    loweredAt=0;
	// TODO add control mechanism that will turn this service on or off
	auto battery = (Battery*) Services.get(Service::Battery);
	if(!battery || battery->isShutdown()) return;

	MainMenu::resetMenuIndex();

	lvgl.stopScreen();
    radioRelease(); // Release the radio heap before requesting sleep retention memory.

	if(settings.get().motionDetection){
		imu.init();
		delayMillis(10);

		if(waitForLower){
			imu.setTiltDirection(IMU::TiltDirection::Lowered);
		}else{
			imu.setTiltDirection(IMU::TiltDirection::Lifted);
		}
	}

	FieldWalk::standby(imu,true);
    const auto lastSteps=Console::steps;
    imu.gyroStandby(true);
    printf("TL STANDBY gyro=off lifts=%u\n",lifts);
    const auto offSince=esp_timer_get_time();
    wristWake=false;
    // A second edge during resume must never satisfy the next sleep.
    xSemaphoreTake(sleep.wakeSem,0);
    inSleep = true;

	bool buttonWakeWhileLowered = false;
	sleep.sleep([this, &buttonWakeWhileLowered](){

		if(checkIMUTilt(IMU::TiltDirection::Lowered)){
			buttonWakeWhileLowered = true;
			waitForLower = false;
			ESP_LOGI(tag, "button wake while lowered!");

		}else{
			buttonWakeWhileLowered = false;
		}

		if(!nsBlocked){
			lvgl.startScreen([](){ return std::make_unique<LockScreen>(); });
		}
		lv_timer_handler();
	});
	nsBlocked = inSleep = false;
    asleepMs+=(esp_timer_get_time()-offSince)/1000;
    if(wristWake)++lifts;
    printf("TL RESUME slept_ms=%llu lifts=%u\n",(unsigned long long)asleepMs,lifts);
    FieldWalk::standby(imu,false);
    if(battery->getChargingState()!=Battery::ChargingState::Unplugged)
        printf("TL PEDO ok=%d standby_ms=%llu delta=%u\n",int(FieldWalk::counterOK()),
               (unsigned long long)((esp_timer_get_time()-offSince)/1000),unsigned(Console::steps-lastSteps));
    imu.gyroStandby(false);

	if(settings.get().motionDetection){
		imu.init();
		delayMillis(10);

		if(buttonWakeWhileLowered){
			imu.setTiltDirection(IMU::TiltDirection::Lifted);
			waitForLift = true;
		}else{
			imu.setTiltDirection(IMU::TiltDirection::Lowered);
			waitForLift = false;
		}
		ESP_LOGD(tag, "wakeup! waitForLower: %d, waitForLift: %d", waitForLower, waitForLift);
	}

	wakeTime = actTime = millis();
	events.reset();
	waitForLower = false;
}

void SleepMan::wake(bool blockLock){
	if(!inSleep) return;
	nsBlocked = blockLock;
	xSemaphoreGive(sleep.wakeSem);
}

void SleepMan::shutdown(){
	bl.fadeOut();
	imu.shutdown();

	gpio_set_level((gpio_num_t) Pins::get(Pin::Pwdn), 0);
	const gpio_config_t cfg = {
			.pin_bit_mask = 1ULL << Pins::get(Pin::Pwdn),
			.mode = GPIO_MODE_OUTPUT
	};
	gpio_config(&cfg);
}

void SleepMan::loop(){
	checkAutoSleep();
	checkEvents();
}

void SleepMan::checkEvents(){
	Event evt;
	while(events.get(evt, 0)){
		if(evt.facility == Facility::Input){
			auto param = (Input::Data*) evt.data;
			handleInput(*param);
		}else if(evt.facility == Facility::Motion){
			auto param = (IMU::Event*) evt.data;
			handleMotion(*param);
		}

		free(evt.data);
	}
}

void SleepMan::checkAutoSleep(){
	if(!autoSleep){loweredAt=0;return;}
    if(Console::theater && altLock){
        loweredAt=0;
        if(millis()-actTime>=5500 && !static_cast<Input*>(Services.get(Service::Input))->getState(Input::Alt))goSleep();
        return;
    }
    if(wristWake && altLock && millis()-wakeTime>=8000 && settings.get().sleepTime!=0){
        waitForLower=checkIMUTilt(IMU::TiltDirection::Lifted);
        goSleep();return;
    }
    if(loweredAt){
        if(checkIMUTilt(IMU::TiltDirection::Lifted))loweredAt=0;
        else if(millis()-loweredAt>=3500){goSleep();return;}
        else return;
    }
    auto sti = settings.get().sleepTime;
	if(sti >= Settings::SleepSteps) return;

	auto sleepSeconds = Settings::SleepSeconds[settings.get().sleepTime];
	if(sleepSeconds == 0) return;

	if((millis() - actTime) / 1000 < sleepSeconds) return;

	if(checkIMUTilt(IMU::TiltDirection::Lifted)){
		waitForLower = true;
		waitForLift = false;
		ESP_LOGI(tag, "auto sleep while lifted!\n");
		ESP_LOGD(tag, "sleep! waitForLower: %d, waitForLift: %d", waitForLower, waitForLift);

	}
	goSleep();
}

void SleepMan::handleInput(const Input::Data& evt){
    wristWake=false;
    loweredAt=0;
	actTime = millis();

	if(evt.btn != Input::Alt || !altLock) return;

	if(evt.action == Input::Data::Press){
		if(millis() - wakeTime < WakeCooldown){altPress=0;return;}
		altPress = millis();
	}else if(altPress && millis() - altPress < AltHoldTime){
        altPress=0;
		if(checkIMUTilt(IMU::TiltDirection::Lifted)){
			waitForLower = true;
			waitForLift = false;
			ESP_LOGI(tag, "button sleep while lifted!\n");
			ESP_LOGD(tag, "sleep! waitForLower: %d, waitForLift: %d", waitForLower, waitForLift);
		}
		goSleep();
	}
}

void SleepMan::handleMotion(const IMU::Event& evt){
	if(evt.action == IMU::Event::WristTilt && evt.wristTiltDir == IMU::TiltDirection::Lifted && waitForLift){
		waitForLift = false;
		imu.setTiltDirection(IMU::TiltDirection::Lowered);
	}

	if(!autoSleep) return;

	const bool wristSleep = settings.get().motionDetection;

	if(evt.action==IMU::Event::WristTilt && wristSleep){
        loweredAt=evt.wristTiltDir==IMU::TiltDirection::Lowered?millis():0;
        actTime=millis();
    }
    if(evt.action == IMU::Event::DoubleTap && !Console::opts.motion){
		goSleep();
	}
}

void SleepMan::enAltLock(bool altLock){
	SleepMan::altLock = altLock;
}

void SleepMan::enAutoSleep(bool autoSleep){
	SleepMan::autoSleep = autoSleep;
}

void SleepMan::imuSignal(){
    if(!inSleep || Console::theater || !settings.get().motionDetection)return;
    if(!waitForLower){
        // Reject a falling edge, flat desk, or momentary bump. IMU worker, not ISR.
        auto lifted=[this](){
            const auto a=imu.getSample();
            double y=settings.get().screenRotate?-a.accelY:a.accelY;
            const double g2=a.accelX*a.accelX+y*y+a.accelZ*a.accelZ;
            return y<-.21 && g2>.49 && g2<1.69;
        };
        if(!lifted())return;
        delayMillis(90);
        if(!inSleep || Console::theater || !lifted())return;
        wristWake=true;
		wake();
		return;
	}

	imu.setTiltDirection(IMU::TiltDirection::Lifted);
	waitForLower = false;
}

bool SleepMan::checkIMUTilt(IMU::TiltDirection direction) const{
	static constexpr float LiftThreshold = IMU::DefaultTiltThreshold * 0.015625f;
	const auto rotation = settings.get().screenRotate;
	const auto sample = imu.getSample();

	if((direction == IMU::TiltDirection::Lowered) ^ rotation){
		return sample.accelY >= LiftThreshold;
	}else{
		return sample.accelY <= -LiftThreshold;
	}
}
