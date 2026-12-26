#include <stdio.h>
#include "esp_log.h"
#include "../components/sniffer/sniffer.h"
#include "../components/detector/detector.h"
#include "../components/test/test.h"
#include "../components/webService/webService.h"
static const char* TAG = "main";

void app_main(void)
{
    ESP_LOGI(TAG, "boot successful");

    sniffer_start();
    detector_start(); 
    test_start();
    webService_start();
}
