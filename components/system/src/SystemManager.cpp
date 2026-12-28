#include "SystemManager.h"
#include "SystemConfig.h"
#include "esp_log.h"

namespace SmartDig {
    namespace System {

        void SystemManager::initialize() {
            ESP_LOGI("SystemManager", "System initialization started.");
            ESP_LOGI("SystemManager", "Serial baud rate: %lu",
                    static_cast<unsigned long>(SystemConfig::SERIAL_BAUD_RATE));
        }

    }
}