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

//The function just prints if a device is connected or disconnected to the ESP32 AP
void run_on_event(void* handler_arg, esp_event_base_t base, int32_t id, void* event_data)
{
   if(id == WIFI_EVENT_AP_STACONNECTED){
    printf("DEVICE CONNECTED\n");
   }else if(id == WIFI_EVENT_AP_STADISCONNECTED){
    printf("DEVICE DISCONNECTED\n");
   }
}

void app_main(void){
    // This activate non-volatile storage, which allows the ESP32 to storage information that will remain in memory despite getting turned off
    //Useful for saving some configuration such as wifi parameters
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    //An event loop is created to be inserted into a handler that will "handle" the wifi events
    esp_event_loop_create_default();
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, run_on_event, NULL);

    // The FIRST thing you must do is initialize the wifi, then use your configuration, but without this step the network will NOT start
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_init_AP();
    esp_wifi_start();
}