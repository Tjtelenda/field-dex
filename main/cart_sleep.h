#pragma once
// RTC memory only identifies the verified snapshot. A cold boot never auto-launches.
typedef struct {uint32_t magic,cart,seq,check;} SleepTicket;
static SleepTicket ticketFor(uint32_t cart,uint32_t seq){
 SleepTicket t={0x44585331,cart,seq,0};
 t.check=cartCRC(0,&t,12);return t;
}
static bool matchTicket(SleepTicket t,uint32_t cart,uint32_t seq){
 return t.magic==0x44585331&&t.cart==cart&&t.seq==seq&&t.check==cartCRC(0,&t,12);
}
#ifdef ESP_PLATFORM
static RTC_DATA_ATTR SleepTicket sleepTicket;
static SleepTicket wakingGame;
static void takeTicket(void){
 if(esp_sleep_get_wakeup_cause()==ESP_SLEEP_WAKEUP_EXT0&&
    matchTicket(sleepTicket,sleepTicket.cart,sleepTicket.seq))wakingGame=sleepTicket;
 sleepTicket=(SleepTicket){0};
}
static bool suspendGame(void){
 // Keep the battery latch asserted. Power Down deliberately releases it.
 if(storageFault||left_key()||button())return false;
 if(esp_sleep_enable_ext0_wakeup(GPIO_NUM_1,0)!=ESP_OK)return false;
 if(rtc_gpio_init(GPIO_NUM_1)||rtc_gpio_set_direction(GPIO_NUM_1,RTC_GPIO_MODE_INPUT_ONLY)||
    rtc_gpio_pulldown_dis(GPIO_NUM_1)||rtc_gpio_pullup_en(GPIO_NUM_1)||
    rtc_gpio_set_level(GPIO_NUM_10,1)||rtc_gpio_hold_en(GPIO_NUM_10)){
  rtc_gpio_deinit(GPIO_NUM_1);gpio_set_direction(GPIO_NUM_1,GPIO_MODE_INPUT);
  gpio_pullup_en(GPIO_NUM_1);esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_EXT0);return false;
 }
 sleepTicket=ticketFor(ACTIVE_CRC,pocketSeq);
 header("SUSPENDED");text(-1,53,"TAP L TO RESUME",1,SUN);flush();WAIT(450);
 gpio_set_level(9,0);if(codec)esp_codec_dev_close(codec);
 gpio_set_level(3,0);cmd(0x28);cmd(0x10);WAIT(125);
 gpio_hold_en(GPIO_NUM_3);gpio_hold_en(GPIO_NUM_9);gpio_deep_sleep_hold_en();
 esp_deep_sleep_start();
 return false;
}
#endif
