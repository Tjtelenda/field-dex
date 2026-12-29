#ifndef ARTEMIS_FIRMWARE_CALLSCREEN_H
#define ARTEMIS_FIRMWARE_CALLSCREEN_H

#include "Notifs/Notif.h"
#include "LV_Interface/LVScreen.h"
#include "LV_Interface/LVStyle.h"
#include "Util/Events.h"

class CallScreen : public LVScreen {
public:
	CallScreen();
	~CallScreen() override;

private:
	LVStyle textStyle;
	LVStyle btnStyle;
	LVStyle btnStyleFocus;
	LVStyle btnStylePress;

	Notif notif;

	void onIgnore();
	void onReject();
    lv_obj_t *rejectButton=nullptr, *rejectLabel=nullptr;
    bool waiting=false;
    uint32_t sentAt=0;
    lv_obj_t* waves=nullptr;
    uint32_t lastWave=0;

	static constexpr uint32_t NotifInterval = 1000;
	uint32_t notifTime;
	void onStart() override;

	EventQueue evts;
	bool altPress = false;
	void loop() override;

	void buildUI();

};


#endif //ARTEMIS_FIRMWARE_CALLSCREEN_H
