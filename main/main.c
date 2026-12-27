#include <stdio.h>
#include "esp_log.h"
#include "common.h"
#include "sniffer.h"
#include "detector.h"
#include "test.h"
#include "webService.h"
static const char* TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "boot successful");

    wifi_base_init();
    sniffer_start();
    detector_start(); 
    test_start();
    webService_start();
}
