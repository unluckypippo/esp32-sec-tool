idf_component_register(SRCS "common.c"
                       INCLUDE_DIRS "includes"
                       REQUIRES esp_event esp_wifi nvs_flash log)