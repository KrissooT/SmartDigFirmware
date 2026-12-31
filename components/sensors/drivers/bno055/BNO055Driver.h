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
            bool initialize(i2c_master_bus_handle_t busHandle);
            bool isConnected() const;
            bool readData(SensorData& data);

        private:
            static constexpr uint8_t DEFAULT_I2C_ADDRESS = 0x28;

            static constexpr uint8_t CHIP_ID_REGISTER = 0x00;
            static constexpr uint8_t EXPECTED_CHIP_ID = 0xA0;

            static constexpr uint8_t QUATERNION_DATA_REGISTER = 0x20;

            static constexpr uint8_t OPERATION_MODE_REGISTER = 0x3D;
            static constexpr uint8_t OPERATION_MODE_MASK = 0x0F;
            static constexpr uint8_t IMUPLUS_MODE = 0x08;

            static constexpr uint8_t CONFIG_MODE = 0x00;

            static constexpr uint32_t CONFIG_MODE_DELAY_MS = 25;
            static constexpr uint32_t OPERATION_MODE_DELAY_MS = 10;

            bool setOperationMode(uint8_t mode);

            i2c_master_dev_handle_t deviceHandle = nullptr;

            bool connected = false;
        };
    }
}

#endif // !BNO055_DRIVER_H