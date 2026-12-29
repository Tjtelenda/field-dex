#include "Notifs/Phone.h"
#include "Services/Console.h"
#include "Item.h"
#include <regex>
#include "Filepaths.hpp"
#include "Settings/Settings.h"
#include "Util/Services.h"

Item::Item(lv_obj_t* parent, std::function<void()> dismiss) : LVSelectable(parent), onDismiss(dismiss){
	Settings* settings = (Settings*) Services.get(Service::Settings);
	if(settings == nullptr){
		return;
	}

	const ThemeStruct themeData = settings->get().themeData;

	initStyle();

	lv_obj_set_size(*this, lv_pct(100), LV_SIZE_CONTENT);
	lv_obj_set_flex_flow(*this, LV_FLEX_FLOW_COLUMN);

	lv_obj_add_flag(*this, LV_OBJ_FLAG_CLICKABLE);

	lv_obj_add_style(*this, standard, LV_STATE_DEFAULT);
	lv_obj_add_style(*this, focused, LV_STATE_FOCUSED);

	top = lv_obj_create(*this);
	lv_obj_set_size(top, lv_pct(100), 11);
	lv_obj_set_flex_flow(top, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(top, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	auto iconCont = lv_obj_create(top);
	lv_obj_set_size(iconCont, 13, 11); // maybe
	lv_obj_set_flex_flow(iconCont, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(iconCont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);
	icon = lv_img_create(iconCont);

	label = lv_label_create(top);
	lv_obj_set_flex_grow(label, 1);
	lv_obj_set_size(label, lv_pct(100), LabelHeight);
	lv_obj_set_style_pad_left(label, 4, 0);
	lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL);
	lv_obj_set_style_text_color(label, themeData.highlightColor, 0);

	bot = lv_obj_create(*this);
	lv_obj_set_size(bot, lv_pct(100), LV_SIZE_CONTENT);

	body = lv_label_create(bot);
	lv_obj_set_size(body, lv_pct(100), LabelHeight);
	lv_obj_set_style_max_height(body, 34, 0);
	lv_obj_set_style_pad_hor(body, 2, 0);
	lv_obj_set_style_text_color(body, themeData.theme==Theme::Theme1?lv_color_hex(0xf7e8bc):themeData.highlightColor, 0);
	lv_label_set_long_mode(body, LV_LABEL_LONG_DOT);

	lv_obj_add_event_cb(*this, [](lv_event_t* evt){
		auto item = static_cast<Item*>(evt->user_data);
		lv_obj_set_size(item->body, lv_pct(100), LabelHeight);

		item->createControls();
		lv_group_focus_obj(item->canc);
		lv_obj_scroll_to_view(*item, LV_ANIM_ON);
	}, LV_EVENT_CLICKED, this);

	lv_obj_add_event_cb(*this, [](lv_event_t* evt){
		auto item = static_cast<Item*>(evt->user_data);
		lv_obj_set_size(item->body, lv_pct(100), LabelHeight);

		item->delControls();
	}, LV_EVENT_READY, this);

	lv_obj_add_event_cb(*this, [](lv_event_t* evt){
		auto item = static_cast<Item*>(evt->user_data);
		lv_label_set_long_mode(item->label, LV_LABEL_LONG_SCROLL);
		lv_label_set_long_mode(item->body, LV_LABEL_LONG_SCROLL);
	}, LV_EVENT_FOCUSED, this);

	lv_obj_add_event_cb(*this, [](lv_event_t* evt){
		auto item = static_cast<Item*>(evt->user_data);
		lv_label_set_long_mode(item->label, LV_LABEL_LONG_DOT);
		lv_label_set_long_mode(item->body, LV_LABEL_LONG_DOT);

		if(item->isActive()){
			item->deselect();
		}
	}, LV_EVENT_DEFOCUSED, this);
}

Item::~Item(){
	while(lv_obj_remove_event_cb(*this, nullptr)){}
}

void Item::update(const Notif& notif){
	latest=notif;
    notifIcon = ::notifIcon(notif);
    unsigned shade=0x78d6e6;
    switch(notif.category){
        case Notif::Category::IncomingCall:case Notif::Category::MissedCall:shade=0xff955f;break;
        case Notif::Category::Schedule:shade=0xc39aff;break;
        case Notif::Category::HealthAndFitness:shade=0xdcf56d;break;
        case Notif::Category::Email:shade=0xffdc76;break;
        case Notif::Category::Social:shade=0xf483ab;break;
        default:break;
    }
    if(notif.title=="ARTEMIS REQUEST")shade=0xffb342;
    lv_obj_set_style_text_color(label,lv_color_hex(shade),0);
    lv_obj_set_style_text_color(body,lv_color_hex(0xffebbf),0);
    lv_obj_set_style_border_side(*this,LV_BORDER_SIDE_LEFT,0);
    lv_obj_set_style_border_width(*this,2,0);
    lv_obj_set_style_border_color(*this,lv_color_hex(shade),0);
    lv_obj_set_style_border_opa(*this,LV_OPA_COVER,0);
    lv_obj_set_style_bg_color(*this,lv_color_hex(0x101d31),0);
    lv_obj_set_style_bg_opa(*this,LV_OPA_COVER,0);
    lv_obj_set_style_border_color(*this,lv_color_hex(shade),LV_STATE_FOCUSED);
    lv_obj_set_style_border_side(*this,LV_BORDER_SIDE_FULL,LV_STATE_FOCUSED);
    lv_obj_set_style_bg_color(*this,lv_color_hex(0x223952),LV_STATE_FOCUSED);
    lv_obj_set_style_bg_opa(*this,LV_OPA_COVER,LV_STATE_FOCUSED);
	lv_img_set_src(icon, ::iconPath(notifIcon, true));

	if(notif.category == Notif::Category::IncomingCall){
		lv_label_set_text(label, "Incoming call");
		lv_label_set_text_fmt(body, "%s (%s)", notif.title.c_str(), notif.message.c_str());

		return;
	}

	lv_label_set_text(label, notif.title.c_str());

	auto copy = notif.message;
	copy = std::regex_replace(copy, std::regex("\\n"), "  ");

	lv_label_set_text(body, copy.c_str());
}

NotifIcon Item::getNotifIcon(){
	return notifIcon;
}

void Item::createControls(){
	if(ctrl) return;

	Settings* settings = (Settings*) Services.get(Service::Settings);
	if(settings == nullptr){
		return;
	}

	const ThemeStruct themeData = settings->get().themeData;

	ctrl = lv_obj_create(*this);
	lv_obj_set_size(ctrl, lv_pct(100), LV_SIZE_CONTENT);
	lv_obj_set_style_bg_color(ctrl, themeData.backgroundColor, 0);
	lv_obj_set_style_bg_opa(ctrl, LV_OPA_50, 0);
	lv_obj_set_flex_flow(ctrl, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_flex_align(ctrl, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
	lv_obj_set_style_radius(ctrl, 3, 0);

	shown=latest;
    auto button=[&](const char* title){
        auto b=lv_label_create(ctrl);
        lv_obj_set_width(b,lv_pct(100));
        lv_obj_set_style_text_align(b,LV_TEXT_ALIGN_CENTER,0);
        lv_obj_set_style_bg_opa(b,LV_OPA_COVER,0);
        lv_obj_set_style_bg_color(b,lv_color_hex(0x152636),0);
        lv_obj_set_style_bg_color(b,lv_color_hex(0xffbc48),LV_STATE_FOCUSED);
        lv_obj_set_style_text_color(b,lv_color_hex(0xf7e8bc),0);
        lv_obj_set_style_text_color(b,lv_color_hex(0x0a111d),LV_STATE_FOCUSED);
        lv_label_set_text(b,title);
        lv_obj_add_event_cb(b,[](lv_event_t* e){
            auto self=static_cast<Item*>(e->user_data);
            auto b=lv_event_get_target(e);
            auto phone=static_cast<Phone*>(Services.get(Service::Phone));
            if(b==self->review)Console::openAuth=true;
            if(phone && b==self->clear)phone->clearAlert(self->shown.uid);
            if(phone && (b==self->pos || b==self->neg))phone->respond(self->shown,b==self->pos);
            self->deselect();
        },LV_EVENT_CLICKED,this);
        lv_group_add_obj(inputGroup,b);
        return b;
    };
    canc=button("Back");
    if(shown.category!=Notif::Category::IncomingCall && shown.category!=Notif::Category::OutgoingCall){
        if(!shown.positive.empty())pos=button(shown.positive.c_str());
        if(!shown.negative.empty() && !shown.canDismiss)neg=button(shown.negative.c_str());
        clear=button("Clear");
    }
    lv_group_set_wrap(inputGroup,false);
}

void Item::delControls(){
    if(ctrl)lv_obj_del(ctrl);
    ctrl=canc=review=pos=neg=clear=nullptr;
    shown={};
}

void Item::initStyle(){
	Settings* settings = (Settings*) Services.get(Service::Settings);
	if(settings == nullptr){
		return;
	}

	const ThemeStruct themeData = settings->get().themeData;

	lv_style_set_radius(standard, 3);
	lv_style_set_pad_top(standard, 2);
	lv_style_set_pad_bottom(standard, 3);
	lv_style_set_pad_hor(standard, 3);
	lv_style_set_pad_gap(standard, 4);

	lv_style_set_border_width(standard, 1);
	lv_style_set_border_color(standard, themeData.primaryColor);
	lv_style_set_border_opa(standard, 100);

	lv_style_set_bg_color(focused, themeData.theme==Theme::Theme1?lv_color_hex(0x245656):themeData.primaryColor);
	lv_style_set_bg_opa(focused, 100);
	lv_style_set_border_opa(focused, LV_OPA_0);

	lv_style_set_radius(focused, 3);
	lv_style_set_pad_top(focused, 2);
	lv_style_set_pad_bottom(focused, 3);
	lv_style_set_pad_hor(focused, 3);
	lv_style_set_pad_gap(focused, 4);

	lv_style_set_border_width(focused, 1);
	lv_style_set_border_color(focused, themeData.primaryColor);
	lv_style_set_border_opa(focused, 100);
}
