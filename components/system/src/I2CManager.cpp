#include "I2CManager.h"
#include "SystemConfig.h"
#include "esp_log.h"

namespace SmartDig {
    namespace System {

        namespace {
            constexpr char TAG[] = "I2CManager";
            constexpr int I2C_PROBE_TIMEOUT_MS = 50;
        }

        i2c_master_bus_handle_t I2CManager::busHandle = nullptr;

        esp_err_t I2CManager::initialize() {

            if (busHandle != nullptr) {
                ESP_LOGW(TAG, "I2C bus is already initialized.");
                return ESP_OK;
            }

            i2c_master_bus_config_t busConfig = {};

            busConfig.i2c_port = I2C_NUM_0;
            busConfig.sda_io_num = static_cast<gpio_num_t>(SystemConfig::I2C_SDA_PIN);
            busConfig.scl_io_num = static_cast<gpio_num_t>(SystemConfig::I2C_SCL_PIN);
            busConfig.clk_source = I2C_CLK_SRC_DEFAULT;
            busConfig.glitch_ignore_cnt = 7;
            busConfig.flags.enable_internal_pullup = true;

            esp_err_t result = i2c_new_master_bus(&busConfig, &busHandle);

            if (result != ESP_OK) {
                ESP_LOGE(TAG, "Failed to initialize I2C bus: %s", esp_err_to_name(result));
                return result;
            }

            ESP_LOGI(TAG, "I2C bus initialized successfully.");
            ESP_LOGI(TAG, "SDA: GPIO %d", SystemConfig::I2C_SDA_PIN);
            ESP_LOGI(TAG, "SCL: GPIO %d", SystemConfig::I2C_SCL_PIN);

            return ESP_OK;
        }

        i2c_master_bus_handle_t I2CManager::getBusHandle() {
            return busHandle;
        }

        esp_err_t I2CManager::scanDevices() {

            if (busHandle == nullptr) {
                ESP_LOGE(TAG, "I2C bus is not initialized.");
                return ESP_ERR_INVALID_STATE;
            }

            ESP_LOGI(TAG, "Starting I2C device scan...");

            uint8_t foundDevices = 0;

            for (uint8_t address = 0x08; address <= 0x77; ++address) {

                esp_err_t result = i2c_master_probe(busHandle, address, I2C_PROBE_TIMEOUT_MS);

                if (result == ESP_OK) {

                    ESP_LOGI(TAG, "I2C device found at address: 0x%02X", address);

                    ++foundDevices;
                }
                else if (result != ESP_ERR_NOT_FOUND) {

                    ESP_LOGE(TAG, "I2C probe failed at 0x%02X: %s",
                        address, esp_err_to_name(result));

                    return result;
                }
            }

            ESP_LOGI(TAG, "I2C scan completed. Found %u device(s).",
                foundDevices);

            return ESP_OK;
        }
    }
}