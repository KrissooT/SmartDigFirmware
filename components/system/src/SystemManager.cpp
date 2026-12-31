#include "SystemManager.h"
#include "SystemConfig.h"
#include "I2CManager.h"
#include "BNO055Driver.h"
#include "esp_log.h"

namespace SmartDig {
    namespace System {

        namespace {
            SmartDig::Sensor::BNO055Driver bno055;
        }

        void SystemManager::initialize() {
            ESP_LOGI("SystemManager", "System initialization started.");
            ESP_LOGI("SystemManager", "Serial baud rate: %lu",
                    static_cast<unsigned long>(SystemConfig::SERIAL_BAUD_RATE));

            if (I2CManager::initialize() != ESP_OK) {
                ESP_LOGE("SystemManager", "I2C initialization failed.");
                return;
            }    
            
            if (I2CManager::scanDevices() != ESP_OK) {
                ESP_LOGE("SystemManager", "I2C device scan failed.");
                return;
            }

            if (!bno055.initialize(I2CManager::getBusHandle())) {
                ESP_LOGE("SystemManager", "BNO055 initialization failed.");
                return;
            }

            ESP_LOGI("SystemManager", "BNO055 initialized successfully.");

        }
    }
}