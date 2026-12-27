#include "includes/common.h"

static const char* TAG = "wifi-common";

void wifi_base_init(void){

    esp_err_t ret = nvs_flash_init(); //inizializza nvs
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND){
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_ERROR_CHECK(esp_event_loop_create_default()); // crea event loop di default
    wifi_init_config_t conf = WIFI_INIT_CONFIG_DEFAULT(); // configurazione di default per wifi
    ESP_ERROR_CHECK(esp_wifi_init(&conf));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_NULL));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_LOGI(TAG, "wifi default mode initialized");
}