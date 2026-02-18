#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include <string.h>

void wifi_init_AP(){

    // Configura el modo AP
    esp_wifi_set_mode(WIFI_MODE_AP);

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
    // Inicializa NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    // Inicializa Wi-Fi
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_init_AP();
    esp_wifi_start();
}