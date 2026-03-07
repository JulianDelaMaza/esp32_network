#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_http_server.h"
#include "esp_netif.h"
#include "esp_spiffs.h"
#include "esp_log.h"

#include <string.h>

static const char *TAG = "example";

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
//Method for initating spiffs, used to flash files into the storage of the ESP32
void init_spiffs(void)
{
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/spiffs",
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = true
    };

    esp_err_t ret = esp_vfs_spiffs_register(&conf);

    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error mounting SPIFFS");
    } else {
        ESP_LOGI(TAG, "SPIFFS mounted correctly");
    }
}

//Function used to respond to a http request
esp_err_t mi_handler(httpd_req_t *req){
        //Code for responding with an HTML, the HTML file is flashed into the ESP32 using spiffs
        FILE* file = fopen("/spiffs/web.html", "r");

        if (file == NULL) {
        ESP_LOGE(TAG, "Failed to open web.html");
        return ESP_ERR_ESP_NETIF_BASE;
        }else{

        char buffer[1024];
        size_t read_bytes = fread(buffer, 1, sizeof(buffer)-1, file);
        buffer[read_bytes] = '\0';

        fclose(file);
        httpd_resp_send(req, buffer, HTTPD_RESP_USE_STRLEN);

        }
        return ESP_OK;
}
//Function to start a web server under the default URL (192.168.4.1)
httpd_handle_t start_webserver(void){
httpd_config_t config = HTTPD_DEFAULT_CONFIG();

httpd_handle_t server = NULL;
//Defining both get and post method
httpd_uri_t uri_get = {
    .uri = "/hello_world",
    .handler = mi_handler,
    .method = HTTP_GET,
    .user_ctx = NULL
};

httpd_uri_t uri_post = {
    .uri = "/post",
    .handler = mi_handler,
    .method = HTTP_POST,
    .user_ctx = NULL
};

if (httpd_start(&server, &config) == ESP_OK) {
// Register URI handlers
         httpd_register_uri_handler(server, &uri_get);
         httpd_register_uri_handler(server, &uri_post);
     }
// If server failed to start, handle will be NULL
return server;
}

//The function just prints if a device is connected or disconnected to the ESP32 AP
void run_on_event(void* handler_arg, esp_event_base_t base, int32_t id, void* event_data)
{
   if(id == WIFI_EVENT_AP_STACONNECTED){

    wifi_event_ap_staconnected_t* data = (wifi_event_ap_staconnected_t*)event_data;

    printf("DEVICE %d CONNECTED\n", data->aid);

   }else if(id == WIFI_EVENT_AP_STADISCONNECTED){

    wifi_event_ap_stadisconnected_t* data = (wifi_event_ap_stadisconnected_t*)event_data;
    printf("DEVICE %d DISCONNECTED\n", data->aid);

   }
}


void app_main(void){
    // This activate non-volatile storage, which allows the ESP32 to storage information that will remain in memory despite getting turned off
    //Useful for saving some configuration such as wifi parameters
    esp_err_t ret = nvs_flash_init();

    //Starting netif which is used to "manage" the tcp/ip part of the ESP32
    esp_netif_init();

    //Starting spiffs, necessary for accesing and uploading files into the ESP32
    init_spiffs();
    
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();

    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    //An event loop is created to be inserted into a handler that will "handle" the wifi events
    
    esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, run_on_event, NULL);

    // The FIRST thing you must do is initialize the wifi, then use your configuration, but without this step the network will NOT start
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_init_AP();
    esp_wifi_start();
    start_webserver();
}