#include "esp_log.h"
#include "FirmwareInfo.h"
#include "Diagnostics.h"
#include "SystemManager.h"

namespace {
   static constexpr char TAG[] = "SmartDig";
}

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "Firmware: %s", SmartDig::System::FIRMWARE_NAME);
    ESP_LOGI(TAG, "Version: %s", SmartDig::System::FIRMWARE_VERSION);
    ESP_LOGI(TAG, "Hardware: %s", SmartDig::System::HARDWARE_NAME);

    SmartDig::System::SystemManager::initialize();

    SmartDig::Diagnostics::Monitor::logMemoryInfo();
}