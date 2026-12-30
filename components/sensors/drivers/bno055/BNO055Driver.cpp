
#include "BNO055Driver.h"
#include "I2CManager.h"

#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace SmartDig {
    namespace Sensor {

        namespace {
            constexpr char TAG[] = "BNO055Driver";
            constexpr int I2C_TIMEOUT_MS = 100;

            void cleanupDevice(i2c_master_dev_handle_t& deviceHandle) {
                if (deviceHandle != nullptr) {
                    i2c_master_bus_rm_device(deviceHandle);
                    deviceHandle = nullptr;
                }
            }
        }

        bool BNO055Driver::initialize() {

            if (connected) {
                ESP_LOGW(TAG, "BNO055 is already initialized.");
                return true;
            }

            i2c_master_bus_handle_t busHandle =
                System::I2CManager::getBusHandle();

            if (busHandle == nullptr) {
                ESP_LOGE(TAG, "I2C bus is not initialized.");
                return false;
            }

            i2c_device_config_t deviceConfig = {};

            deviceConfig.dev_addr_length = I2C_ADDR_BIT_LEN_7;
            deviceConfig.device_address = DEFAULT_I2C_ADDRESS;
            deviceConfig.scl_speed_hz = 100000;

            esp_err_t result = i2c_master_bus_add_device(
                busHandle,
                &deviceConfig,
                &deviceHandle
            );

            if (result != ESP_OK) {
                ESP_LOGE(TAG, "Failed to add BNO055 device: %s",
                    esp_err_to_name(result));
                return false;
            }

            uint8_t chipId = 0;

            result = i2c_master_transmit_receive(
                deviceHandle,
                &CHIP_ID_REGISTER,
                1,
                &chipId,
                1,
                I2C_TIMEOUT_MS
            );

            if (result != ESP_OK) {
                ESP_LOGE(TAG, "Failed to read BNO055 CHIP ID: %s",
                    esp_err_to_name(result));

                cleanupDevice(deviceHandle);
                return false;
            }

            if (chipId != EXPECTED_CHIP_ID) {
                ESP_LOGE(TAG, "Unexpected CHIP ID: 0x%02X", chipId);

                cleanupDevice(deviceHandle);
                return false;
            }

            if (!setOperationMode(CONFIG_MODE)) {
                cleanupDevice(deviceHandle);
                return false;
            }

            if (!setOperationMode(IMUPLUS_MODE)) {
                cleanupDevice(deviceHandle);
                return false;
            }

            connected = true;

            ESP_LOGI(TAG, "BNO055 detected. CHIP ID: 0x%02X", chipId);

            return true;
        }

        bool BNO055Driver::isConnected() const {
            return connected;
        }

        bool BNO055Driver::setOperationMode(uint8_t mode) {

            if (deviceHandle == nullptr) {
                ESP_LOGE(TAG, "Cannot set operation mode: device is not initialized.");
                return false;
            }

            uint8_t command[] = {
                OPERATION_MODE_REGISTER,
                mode
            };

            esp_err_t result = i2c_master_transmit(
                deviceHandle,
                command,
                sizeof(command),
                I2C_TIMEOUT_MS
            );

            if (result != ESP_OK) {
                ESP_LOGE(TAG, "Failed to set operation mode: %s",
                    esp_err_to_name(result));
                return false;
            }

            uint32_t delayMs = (mode == CONFIG_MODE)
                ? CONFIG_MODE_DELAY_MS
                : OPERATION_MODE_DELAY_MS;

            vTaskDelay(pdMS_TO_TICKS(delayMs));

            uint8_t currentMode = 0;

            esp_err_t readResult = i2c_master_transmit_receive(
                deviceHandle,
                &OPERATION_MODE_REGISTER,
                1,
                &currentMode,
                1,
                I2C_TIMEOUT_MS
            );

            if (readResult != ESP_OK) {
                ESP_LOGE(TAG, "Failed to verify operation mode: %s",
                    esp_err_to_name(readResult));
                return false;
            }

            if ((currentMode & OPERATION_MODE_MASK) != mode) {
                ESP_LOGE(TAG, "Operation mode verification failed. Expected: 0x%02X, Actual: 0x%02X",
                    mode, currentMode);
                return false;
            }

            ESP_LOGI(TAG, "BNO055 operation mode set to 0x%02X", mode);

            return true;
        }

        bool BNO055Driver::readData(SensorData& data) {

            if (!connected || deviceHandle == nullptr) {
                ESP_LOGE(TAG, "BNO055 is not initialized.");
                return false;
            }

            uint8_t buffer[8] = {};

            esp_err_t result = i2c_master_transmit_receive(
                deviceHandle,
                &QUATERNION_DATA_REGISTER,
                1,
                buffer,
                sizeof(buffer),
                I2C_TIMEOUT_MS
            );

            if (result != ESP_OK) {
                ESP_LOGE(TAG, "Failed to read Quaternion data: %s",
                    esp_err_to_name(result));

                return false;
            }

            int16_t w = static_cast<int16_t>(
                static_cast<uint16_t>(buffer[0]) |
                (static_cast<uint16_t>(buffer[1]) << 8)
            );
            int16_t x = static_cast<int16_t>(
                static_cast<uint16_t>(buffer[2]) |
                (static_cast<uint16_t>(buffer[3]) << 8)
            );

            int16_t y = static_cast<int16_t>(
                static_cast<uint16_t>(buffer[4]) |
                (static_cast<uint16_t>(buffer[5]) << 8)
            );

            int16_t z = static_cast<int16_t>(
                static_cast<uint16_t>(buffer[6]) |
                (static_cast<uint16_t>(buffer[7]) << 8)
             );

             constexpr float QUATERNION_SCALE = 16384.0f;

            data.orientation.w = static_cast<float>(w) / QUATERNION_SCALE;
            data.orientation.x = static_cast<float>(x) / QUATERNION_SCALE;
            data.orientation.y = static_cast<float>(y) / QUATERNION_SCALE;
            data.orientation.z = static_cast<float>(z) / QUATERNION_SCALE;

            data.timestampUs = esp_timer_get_time();

            return true;
        }
    }
}
