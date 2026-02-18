#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include <string.h>

void wifi_init_AP(){

    // Configured the ESP to enter an ACCESS POINT mode, like a regular switch
    esp_wifi_set_mode(WIFI_MODE_AP);

    //Writing the configuration for the net is really important
    //Ssid is mandatory. Authorization mode is not necesary but recommended, and a password is needed if set (in this case 8 characters long as stipulated by the WPA2 standar)
    //Maximum connection is not necesary either, but the network sometime fails to let some devices in so its a fail-safe
    wifi_config_t wifi_config = {
          .ap = {
               .ssid = "ESP32_J",
               .password = "12345678",
               .max_connection = 4,
               .authmode = WIFI_AUTH_WPA2_PSK
          }
    };

    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
}

void app_main(void){
    // TBD
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    // The FIRST thing you must do is initialize the wifi, then use your configuration, but without this step the network will NOT start
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_init_AP();
    esp_wifi_start();
}