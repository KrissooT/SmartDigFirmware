#ifndef I2C_MANAGER_H
#define I2C_MANAGER_H

#include "esp_err.h"
#include "driver/i2c_master.h"

namespace SmartDig {
    namespace System {

        class I2CManager {
        public:
            static esp_err_t initialize();

            static i2c_master_bus_handle_t getBusHandle();

            static esp_err_t scanDevices();

        private:
            static i2c_master_bus_handle_t busHandle;
        };

    }
}

#endif // !I2C_MANAGER_H