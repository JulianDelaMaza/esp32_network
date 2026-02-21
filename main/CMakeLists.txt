idf_component_register(SRCS "server.c"
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES esp_wifi nvs_flash esp_http_server esp_netif
                    )
