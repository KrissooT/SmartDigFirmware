#include "esp_log.h"

namespace {
   static constexpr char TAG[] = "SmartDig";
}

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "SmartDigFirmware started!");
    ESP_LOGI(TAG, "ESP32-S3 initialization complete.");
}