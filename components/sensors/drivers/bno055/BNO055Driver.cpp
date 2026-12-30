#include "BNO055Driver.h"
#include "I2CManager.h"

#include "esp_log.h"
#include "esp_err.h"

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

            connected = true;

            ESP_LOGI(TAG, "BNO055 detected. CHIP ID: 0x%02X", chipId);

            return true;
        }

        bool BNO055Driver::isConnected() const {
            return connected;
        }
    }
}
