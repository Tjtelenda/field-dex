#pragma once
#include "driver/rtc_io.h"
#include "driver/gpio.h"
#include "Pins.hpp"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
namespace PowerKey {
// Both Artemis hardware revisions route BtnAlt to active-high RTC GPIO21.
constexpr gpio_num_t pin=GPIO_NUM_21;
constexpr uint64_t mask=1ULL<<21;
inline void outputs(bool hold){
    // Backlight is active low. Use the selected revision, never the other board's power pin.
    for(auto line : {Pin::LedBl,Pin::Buzz}){
        auto n=static_cast<gpio_num_t>(Pins::get(line));
        gpio_sleep_sel_dis(n);
        gpio_set_level(n,line==Pin::LedBl);
        gpio_set_direction(n,GPIO_MODE_OUTPUT);
        if(hold)gpio_hold_en(n);else gpio_hold_dis(n);
    }
    if(hold)gpio_deep_sleep_hold_en();else gpio_deep_sleep_hold_dis();
}
inline bool arm(){
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
    if(esp_sleep_enable_ext1_wakeup(mask,ESP_EXT1_WAKEUP_ANY_HIGH)!=ESP_OK)return false;
    if(esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH,ESP_PD_OPTION_ON)!=ESP_OK)return false;
    return rtc_gpio_init(pin)==ESP_OK && rtc_gpio_set_direction(pin,RTC_GPIO_MODE_INPUT_ONLY)==ESP_OK &&
           rtc_gpio_pullup_dis(pin)==ESP_OK && rtc_gpio_pulldown_en(pin)==ESP_OK;
}
inline void checkBoot(){
    if(esp_sleep_get_wakeup_cause()!=ESP_SLEEP_WAKEUP_EXT1 || !(esp_sleep_get_ext1_wakeup_status()&mask))return;
    rtc_gpio_hold_dis(pin);
    if(arm()){
        int64_t start=esp_timer_get_time();
        while(esp_timer_get_time()-start<900000){
            if(!rtc_gpio_get_level(pin)){esp_deep_sleep_start();return;}
            vTaskDelay(pdMS_TO_TICKS(10)+1);
        }
    }
    rtc_gpio_deinit(pin);
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
}
}
