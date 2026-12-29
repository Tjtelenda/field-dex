#include "Console.h"
#include "StatusCenter.h"
#include "Util/Services.h"
#include "SleepMan.h"
#include "Pins.hpp"

StatusCenter::StatusCenter() : Threaded("Status", 6144), events(12),
chirp(*((ChirpSystem*) Services.get(Service::Audio))),
settings(*((Settings*) Services.get(Service::Settings)))
{
	Events::listen(Facility::Phone, &events);
	Events::listen(Facility::Battery, &events);

	auto pwmR = new PWM(Pins::get(Pin::Rgb_r), LEDC_CHANNEL_2, true);
	auto pwmG = new PWM(Pins::get(Pin::Rgb_g), LEDC_CHANNEL_3, true);
	auto pwmB = new PWM(Pins::get(Pin::Rgb_b), LEDC_CHANNEL_4, true);

	led = new RGBLEDController(*pwmR, *pwmG, *pwmB);
	led->begin();

	singleLeds[0] = std::make_shared<DigitalLEDController>((gpio_num_t) Pins::get(Pin::Led_1));
	singleLeds[1] = std::make_shared<DigitalLEDController>((gpio_num_t) Pins::get(Pin::Led_2));
	singleLeds[2] = std::make_shared<DigitalLEDController>((gpio_num_t) Pins::get(Pin::Led_3));
	singleLeds[3] = std::make_shared<DigitalLEDController>((gpio_num_t) Pins::get(Pin::Led_4));
	singleLeds[4] = std::make_shared<DigitalLEDController>((gpio_num_t) Pins::get(Pin::Led_5));
	singleLeds[5] = std::make_shared<DigitalLEDController>((gpio_num_t) Pins::get(Pin::Led_6));

	for(const std::shared_ptr<DigitalLEDController>& singleLed : singleLeds){
		singleLed->begin();
		singleLed->setSolid(0);
	}

	updateLED();
	start();
}

StatusCenter::~StatusCenter(){
	Events::unlisten(&events);
}

void StatusCenter::loop(){
	Event evt;
	if(!events.get(evt, portMAX_DELAY)) return;

	if(evt.facility == Facility::Phone){
		auto data = (Phone::Event*) evt.data;
		processPhone(*data);
	}else if(evt.facility == Facility::Battery){
		auto data = (Battery::Event*) evt.data;
		processBatt(*data);
	}

	free(evt.data);
}

void StatusCenter::processPhone(const Phone::Event& evt){
	auto phone = (Phone*) Services.get(Service::Phone);
	hasNotifs=phone->getNotifsCount()!=0;
    if(evt.action!=Phone::Event::Added)return;
    auto n=phone->getNotif(evt.data.addChgRem.id);
    if(n.category==Notif::Category::OutgoingCall)return;
    pulse(n.category==Notif::Category::IncomingCall?1:n.title=="ARTEMIS REQUEST"?2:0);
}
void StatusCenter::pulse(int k){
    if(Console::theater)return;
    int p=Console::profile;
    bool urgent=k==1 || k==2 || k==5 || k==6;
    if(p==0 || (p==2 && !urgent))return;
    auto prefs=settings.get();
    // Suppress a replay burst when the phone reconnects. Alarms and calls stay independent.
    static int64_t nextMessage=0;
    auto now=esp_timer_get_time();
    bool allowed=k!=0 || (now>=nextMessage && now>=15000000);
    if(k==0)nextMessage=now+8000000;
    if(allowed && prefs.notificationSounds && !audioBlocked && !Console::down && (p!=3 || k==6)){
        switch(k){
            case 1:chirp.play({{950,1650,140},{0,0,70},{950,1650,140}});break;
            case 2:chirp.play({{740,1480,90},{0,0,40},{1480,850,100}});break;
            case 3:chirp.play({{1200,540,80},{0,0,30},{450,380,50}});break;
            case 4:chirp.play({{350,1380,160}});break;
            case 5:chirp.play({{810,300,180},{0,0,60},{810,300,180}});break;
            case 7:chirp.play({{1000,1260,35}});break;
            case 6:chirp.play({{510,1750,220},{0,0,90},{510,1750,220}});break;
            default:chirp.play({{740,740,22}});
        }
    }
    if(!prefs.ledEnable || p==3)return;
    if(k==5)led->blinkTwice({240,35,0});
    else if(k==2 || k==3)led->blinkTwice({255,140,0});
    else if(k==1)led->blinkTwice({0,135,255});
    else led->blink({0,200,145});
    if(k==7)return;
    if(k==1 || k==6)blinkAllTwice();
    else if(k==0)circularBlink();
    else for(int i=0;i<6;i++)if((i+k)%2==0)singleLeds[i]->blinkTwice(255,70,100);
}

void StatusCenter::processBatt(const Battery::Event& evt){
	if(evt.action == Battery::Event::Charging){
		if(evt.chargeStatus == Battery::ChargingState::Full){
			battState = Full;
		}else if(evt.chargeStatus == Battery::ChargingState::Charging){
			battState = Charging;
		}
	}else{
		auto level = evt.level;

		if(level == Battery::Critical){
			shutdown();
			stop(0);
			return;
		}else if(level == Battery::VeryLow){
			battState = Empty;
		}else{
			battState = Ok;
		}
	}

	updateLED();
}

void StatusCenter::updateLED(){
	if(Console::theater || !settings.get().ledEnable){
		led->clear();
		for(const std::shared_ptr<DigitalLEDController>& singleLed : singleLeds){
			singleLed->clear();
		}
		return;
	}

	if(battState == Empty){
		led->blinkContinuous({ 255, 0, 0 }, -1, 100, 3000);
	}else if(battState == Charging){
		led->breathe({ 100, 10, 0 }, { 150, 50, 0 }, 3000);
	}else if(battState == Full){
		led->breathe({ 0, 50, 0 }, { 0, 150, 0 }, 3000);
	}else if(battState == Ok){
		led->clear();
	}
}

void StatusCenter::blockAudio(bool block){
	this->audioBlocked = block;
}

void StatusCenter::blink(){
	if(Console::theater || !settings.get().ledEnable) return;

	led->blinkTwice({ 0, 0, 255 });

	for(const std::shared_ptr<DigitalLEDController>& singleLed : singleLeds){
		singleLed->blinkTwice(0xFF);
	}
}

void StatusCenter::circularBlink(){
	if(Console::theater || !settings.get().ledEnable) return;

	for(const std::shared_ptr<DigitalLEDController>& singleLed : singleLeds){
		singleLed->blinkTwice(0xFF, 100, 300);
		vTaskDelay(50);
	}
}

void StatusCenter::beep(){
	chirp.play({
		Chirp{ .startFreq = 600, .endFreq = 600, .duration = 50 },
		Chirp{ .startFreq = 0, .endFreq = 0, .duration = 100 },
		Chirp{ .startFreq = 400, .endFreq = 400, .duration = 50 }
	});
}

void StatusCenter::shutdown(){
	led->setSolid({ 150, 0, 0 });
	vTaskDelay(SleepMan::ShutdownTime-100);

	led->breathe({ 150, 0, 0 }, { 0, 0, 0 }, 1000);
	vTaskDelay(500);

	for(const auto& singleLed : singleLeds){
		singleLed->clear();
	}
	led->clear();
}

void StatusCenter::blinkUp(){
	if(Console::theater || !settings.get().ledEnable) return;

	auto* settings = (Settings*) Services.get(Service::Settings);
	if(settings->get().screenRotate){
		singleLeds[4]->blink(0xff);
		singleLeds[5]->blink(0xff);
	}else{
		singleLeds[0]->blink(0xff);
		singleLeds[1]->blink(0xff);
	}
}

void StatusCenter::blinkDown(){
	if(Console::theater || !settings.get().ledEnable) return;

	auto* settings = (Settings*) Services.get(Service::Settings);
	if(settings->get().screenRotate){
		singleLeds[0]->blink(0xff);
		singleLeds[1]->blink(0xff);
	}else{
		singleLeds[4]->blink(0xff);
		singleLeds[5]->blink(0xff);
	}
}

void StatusCenter::blinkRand(){
	if(Console::theater || !settings.get().ledEnable) return;

	std::unordered_set<int> leds;
	while(leds.size() < 2){
		leds.insert(rand()%6);
	}

	for(int led : leds){
		singleLeds[led]->blink(0xff);
	}
}

void StatusCenter::blinkAll(){
	if(Console::theater || !settings.get().ledEnable) return;

	for(const auto& singleLed : singleLeds){
		singleLed->blink(0xff);
	}
}

void StatusCenter::blinkAllTwice(){
	if(Console::theater || !settings.get().ledEnable) return;

	for(const auto& singleLed : singleLeds){
		singleLed->blinkTwice(0xff);
	}
}
