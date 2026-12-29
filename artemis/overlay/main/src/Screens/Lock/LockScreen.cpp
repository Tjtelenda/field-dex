#include <cmath>
#include "Screens/TLCanvas.h"
#include "Services/StatusCenter.h"
#include "Services/BacklightBrightness.h"
#include "Screens/Station.h"
#include "Services/Console.h"

#include "LockScreen.h"
#include "Util/Services.h"
#include "Theme/theme.h"
#include "Services/Time.h"
#include "Util/stdafx.h"
#include "Screens/MainMenu/MainMenu.h"
#include "Screens/CallScreen.h"
#include "Services/SleepMan.h"
#include "LV_Interface/FSLVGL.h"
#include "LV_Interface/InputLVGL.h"

LockScreen::LockScreen() : ts(*((Time*) Services.get(Service::Time))), phone(*((Phone*) Services.get(Service::Phone))), queue(24){
	if(!Console::theater && phone.getCall().category == Notif::Category::IncomingCall){
		lv_async_call([](void* data){
			auto scr = (LockScreen*) data;
			scr->transition([](){ return std::make_unique<CallScreen>(); });
		}, this);
		return;
	}

	buildUI();

	if(skin != nullptr && skin->getMain() != nullptr){
		lv_obj_add_event_cb(skin->getMain(), [](lv_event_t* evt){
			auto scr = static_cast<LockScreen*>(evt->user_data);
			scr->setSleep(true);
		}, LV_EVENT_FOCUSED, this);

		lv_obj_add_event_cb(skin->getMain(), [](lv_event_t* evt){
			auto scr = static_cast<LockScreen*>(evt->user_data);
			scr->setSleep(false);

			if(scr->skin != nullptr && scr->skin->getLocker() != nullptr){
				scr->skin->getLocker()->stop();
			}
		}, LV_EVENT_DEFOCUSED, this);
	}
}

void LockScreen::onStarting(){
	prepare();
}

void LockScreen::onStart(){
	queue.reset();
	Events::listen(Facility::Phone, &queue);
	Events::listen(Facility::Time, &queue);
	Events::listen(Facility::Input, &queue);
	setSleep(true);
}

void LockScreen::onStop(){
    closeClear();
	if(skin != nullptr){
		lv_group_focus_obj(skin->getMain());
	}
	Events::unlisten(&queue);
	setSleep(false);
}

void LockScreen::setSleep(bool en){
	auto sleep = (SleepMan*) Services.get(Service::Sleep);
	if(!sleep) return;
	sleep->enAltLock(en);
}

void LockScreen::prepare(){
    closeClear();
	if(skin != nullptr){
		skin->prepare();
	}

	updateTime(ts.getTime());
	queue.reset();
}

void LockScreen::loop(){
	
    checkClear();
    cinemaTick();
    if(!Console::theater && !cinemaHeld && Console::opts.motion && !held && !prompt && skin && !skin->getMedia()->isActive() &&
       InputLVGL::getInstance()->getIndev()->group==inputGroup){
        static uint32_t hit=0,quiet=0;
        uint32_t now=millis();
        if(now-quiet>950){
            if(Console::impact>2.1f && now-hit>120){
                if(hit && now-hit<460){
                    hit=0;quiet=now;transition([](){return std::make_unique<Station>(5,1);});return;
                }
                hit=now;
            }else if(fabsf(Console::spin)>3.2f && phone.getNotifsCount()){
                if(Console::spin<0)lv_group_focus_next(inputGroup);else lv_group_focus_prev(inputGroup);
                quiet=now;
            }
        }
    }
	if(skin != nullptr){
		skin->loop();

		if(skin->getLocker() != nullptr && skin->getLocker()->t() >= 1){
			transition([](){ return std::make_unique<MainMenu>(); });
			return;
		}
	}

	if(millis() - lastTimeUpdate > TimeUpdateInterval){
		updateTime(ts.getTime());
	}

	Event evt;
	while(queue.get(evt, 0)){
		if(evt.facility == Facility::Phone){
			auto data = (Phone::Event*) evt.data;
			processEvt(*data);
		}else if(evt.facility == Facility::Time){
			auto data = (Time::Event*) evt.data;
			if(data->action == Time::Event::Updated){
				updateTime(data->updated.time);
			}
		}else if(evt.facility == Facility::Input){
			auto data = (Input::Data*) evt.data;
			processInput(*data);
		}
		free(evt.data);
	}
}

void LockScreen::processInput(const Input::Data& evt){
	if(skin == nullptr){
		return;
	}

	if(prompt){
        if(clearing)return;
        if(evt.btn==Input::Select && evt.action==Input::Data::Release)released=true;
        if(evt.action==Input::Data::Press){
            if(evt.btn==Input::Alt){closeClear();return;}
            if(evt.btn==Input::Select && released){
                clearing=true;
                nextClear=millis();
                lv_group_focus_obj(skin->getMain());
                lv_label_set_text(lv_obj_get_child(prompt,1),"CLEARING...");
                lv_label_set_text(lv_obj_get_child(prompt,2),"Please wait");
                lv_label_set_text(lv_obj_get_child(prompt,3),"");
            }
        }
        return;
    }
    if(evt.btn==Input::Alt && evt.action==Input::Data::Release)cinemaHeld=false;
    if(evt.action==Input::Data::Press || evt.btn==Input::Select)held=false;
    if(evt.btn==Input::Select && evt.action==Input::Data::Press &&
       skin->onAlert(lv_group_get_focused(inputGroup)) &&
       InputLVGL::getInstance()->getIndev()->group==inputGroup){
        held=true;holdStart=millis();
    }
    auto* settings = (Settings*) Services.get(Service::Settings);
	if(skin->getMedia()->isActive()){
		if(evt.action == Input::Data::Press){
			if(evt.btn == Input::Alt){
				skin->getMedia()->deselect();
			}else if(evt.btn == Input::Select){
				skin->getMedia()->playPause();
			}else if(evt.btn == Input::Up){
				settings->get().screenRotate ? skin->getMedia()->next() : skin->getMedia()->prev();
			}else if(evt.btn == Input::Down){
				settings->get().screenRotate ? skin->getMedia()->prev() : skin->getMedia()->next();
			}
		}
		return;
	}

	if(evt.btn == Input::Alt && evt.action == Input::Data::Press && lv_group_get_focused(inputGroup) != skin->getMain()){
		lv_group_focus_obj(skin->getMain());
		return;
	}

	if(lv_group_get_focused(inputGroup) != skin->getMain()) return;

	if(evt.btn==Input::Alt && evt.action==Input::Data::Press && !cinemaEnd){
        cinemaHeld=true;cinemaStart=millis();cinemaFrame=0;
        return;
    }
    if(evt.btn == Input::Select){
        if(evt.action == Input::Data::Press){
			skin->getLocker()->start();
		}else if(evt.action == Input::Data::Release){
			bool hide = skin->getLocker()->t() < 0.05;
			skin->getLocker()->stop();
			if(hide){
				skin->getLocker()->hide();
			}
		}
	}
}

void LockScreen::processEvt(const Phone::Event& evt){
    if(evt.action==Phone::Event::Disconnected || evt.action==Phone::Event::Cleared)closeClear();
	if(skin == nullptr){
		return;
	}

	if(evt.action == Phone::Event::Added || evt.action == Phone::Event::Changed){
		auto notif = phone.getNotif(evt.data.addChgRem.id);
        if(notif.title.empty() && notif.message.empty())return;
		if(!Console::theater && notif.category == Notif::Category::IncomingCall){
			lv_async_call([](void* d){
				auto scr = (LockScreen*) d;
				scr->transition([](){ return std::make_unique<CallScreen>(); });
			}, this);
			return;
		}
		skin->notifAdd(notif);
	}else if(evt.action == Phone::Event::Removed){
		skin->notifRem(evt.data.addChgRem.id);
	}else if(evt.action == Phone::Event::Cleared){
		skin->notifsClear();
	}else if(evt.action == Phone::Event::MediaInfo){
		skin->mediaInfo(phone.getMedia());
	}else if(evt.action == Phone::Event::MediaState){
		skin->mediaState(evt.data.mediaState);
	}else if(evt.action == Phone::Event::Disconnected || evt.action == Phone::Event::MediaDisconnected){
		skin->mediaState(MediaState::Stopped);
	}
}

void LockScreen::updateTime(const tm& time){
	lastTimeUpdate = millis();

	// Update any date/time in UI here

	char dateText[128];

	static const char* Months[] = { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
	const int dayLd = time.tm_mday - (time.tm_mday / 10) * 10;
	const char* daySuff;
	if(time.tm_mday == 11 || time.tm_mday == 12) daySuff = "th";
	else if(dayLd == 1) daySuff = "st";
	else if(dayLd == 2) daySuff = "nd";
	else if(dayLd == 3) daySuff = "rd";
	else daySuff = "th";

	snprintf(dateText, sizeof(dateText), "%s %d%s, %d", Months[time.tm_mon % 12], time.tm_mday, daySuff, 1900 + time.tm_year);
}

void LockScreen::buildUI(){
	skin = new LockSkin(*this, inputGroup);

	lv_obj_add_flag(*this, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_set_flex_flow(*this, LV_FLEX_FLOW_COLUMN);
}

void LockScreen::showClear(){
    held=false;remaining=0;
    for(const auto& n:phone.getNotifs()){
        if(n.category!=Notif::Category::IncomingCall && n.category!=Notif::Category::OutgoingCall && remaining<Phone::MaxNotifs)
            batch[remaining++]=n.uid;
    }
    if(!remaining)return;
    auto dev=InputLVGL::getInstance()->getIndev();
    lv_indev_wait_release(dev);
    lv_indev_enable(dev,false);
    released=clearing=false;promptAt=millis();
    prompt=lv_obj_create(*this);
    lv_obj_add_flag(prompt,LV_OBJ_FLAG_FLOATING);
    lv_obj_set_size(prompt,124,112);
    lv_obj_center(prompt);
    lv_obj_set_style_bg_color(prompt,lv_color_hex(0x0a111d),0);
    lv_obj_set_style_bg_opa(prompt,LV_OPA_COVER,0);
    lv_obj_set_style_border_color(prompt,lv_color_hex(0xffbc48),0);
    lv_obj_set_style_border_width(prompt,2,0);
    lv_obj_set_style_border_opa(prompt,LV_OPA_COVER,0);
    auto row=[this](const char* title,int y,uint32_t color){
        auto label=lv_label_create(prompt);
        lv_label_set_text(label,title);
        lv_obj_set_style_text_color(label,lv_color_hex(color),0);
        lv_obj_set_style_text_align(label,LV_TEXT_ALIGN_CENTER,0);
        lv_obj_align(label,LV_ALIGN_TOP_MID,0,y);
        return label;
    };
    row("ALERT QUEUE",5,0x78d6e6);
    char title[40];snprintf(title,sizeof(title),"Clear all %u?",unsigned(remaining));
    row(title,26,0xf7e8bc);
    row("SELECT  Yes",69,0x43ccae);
    row("BACK  Cancel",87,0xf7e8bc);
    clearTotal=remaining;
    countdown=lv_bar_create(prompt);
    lv_obj_set_size(countdown,96,5);lv_obj_align(countdown,LV_ALIGN_TOP_MID,0,48);
    lv_obj_set_style_bg_color(countdown,lv_color_hex(0x223952),0);
    lv_obj_set_style_bg_opa(countdown,LV_OPA_COVER,0);
    lv_obj_set_style_bg_color(countdown,lv_color_hex(0xffb342),LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(countdown,LV_OPA_COVER,LV_PART_INDICATOR);
    lv_bar_set_value(countdown,100,LV_ANIM_OFF);
}
void LockScreen::closeClear(){
    held=false;remaining=0;clearing=false;
    if(!prompt)return;
    lv_obj_del(prompt);prompt=countdown=nullptr;
    auto dev=InputLVGL::getInstance()->getIndev();
    lv_indev_wait_release(dev);
    lv_indev_enable(dev,true);
}
void LockScreen::checkClear(){
    if(!skin)return;
    uint32_t now=millis();
    if(prompt){
        if(countdown){
            int val=clearing?(clearTotal-remaining)*100/clearTotal:100-int((now-promptAt)/120);
            lv_bar_set_value(countdown,val<0?0:val,LV_ANIM_OFF);
        }
        if(clearing){
            if(int32_t(now-nextClear)>=0){
                if(remaining){phone.clearAlert(batch[--remaining]);nextClear=now+180;}
                else closeClear();
            }
        }else if(now-promptAt>12000)closeClear();
        return;
    }
    if(!held)return;
    auto input=static_cast<Input*>(Services.get(Service::Input));
    if(!input || !input->getState(Input::Select) || !skin->onAlert(lv_group_get_focused(inputGroup)) ||
        InputLVGL::getInstance()->getIndev()->group!=inputGroup){held=false;return;}
    if(now-holdStart>=2200)showClear();
}

void LockScreen::cinemaTick(){
    if(!skin)return;
    const uint32_t now=millis();
    const bool face=lv_group_get_focused(inputGroup)==skin->getMain() && !prompt && !skin->getMedia()->isActive();
    if(!face || !static_cast<Input*>(Services.get(Service::Input))->getState(Input::Alt))cinemaHeld=false;
    if(cinemaHeld && now-cinemaStart>=1050){
        cinemaHeld=false;cinemaEnd=now;
        Console::theater=!Console::theater.load();
        auto status=static_cast<StatusCenter*>(Services.get(Service::Status));
        if(status)status->updateLED();
        auto audio=static_cast<ChirpSystem*>(Services.get(Service::Audio));
        if(audio && Console::theater)audio->stop();
        auto bl=static_cast<BacklightBrightness*>(Services.get(Service::Backlight));
        if(bl)bl->setBrightness(static_cast<Settings*>(Services.get(Service::Settings))->get().screenBrightness);
    }
    if(cinemaEnd && (now-cinemaEnd>990 || !face))cinemaEnd=0;
    bool preview=cinemaHeld && now-cinemaStart>=260;
    if(preview || cinemaEnd){
        if(!curtain)curtain=TL::panel(*this,128,128);
        if(curtain && now-cinemaFrame>=36){
            cinemaFrame=now;
            int p=cinemaEnd?100:std::min<int>(99,(now-cinemaStart-260)*100/790);
            TL::paint(curtain,(now/45)%1000).cinema(p,cinemaEnd?Console::theater.load():!Console::theater.load());
        }
    }else if(curtain){lv_obj_del(curtain);curtain=nullptr;}
    bool tag=Console::theater && face && !curtain;
    if(tag && !cinemaTag){
        cinemaTag=TL::panel(*this,98,13,15,114);
        if(cinemaTag){auto a=TL::paint(cinemaTag,0);a.clear(TL::Plum);a.center(3,"HOLD BACK: EXIT",TL::Peach);}
    }else if(!tag && cinemaTag){lv_obj_del(cinemaTag);cinemaTag=nullptr;}
}
