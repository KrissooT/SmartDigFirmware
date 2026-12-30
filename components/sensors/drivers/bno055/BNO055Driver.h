#ifndef BNO055_DRIVER_H
#define BNO055_DRIVER_H

#include <cstdint>

#include "SensorData.h"
#include "driver/i2c_master.h"

namespace SmartDig
{
    namespace Sensor
    {
        class BNO055Driver
        {
        public:
            bool initialize();
            bool isConnected() const;
            bool readData(SensorData& data);

        private:
            static constexpr uint8_t DEFAULT_I2C_ADDRESS = 0x28;

            static constexpr uint8_t CHIP_ID_REGISTER = 0x00;
            static constexpr uint8_t EXPECTED_CHIP_ID = 0xA0;

            i2c_master_dev_handle_t deviceHandle = nullptr;

            bool connected = false;
        };
    }
}

#endif // !BNO055_DRIVER_H