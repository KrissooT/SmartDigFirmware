#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <cstdint>

    namespace SmartDig {
        namespace System {

            class SystemConfig {
            public:

                static constexpr uint32_t SERIAL_BAUD_RATE = 115200;
                static constexpr uint8_t I2C_SDA_PIN = 8;
                static constexpr uint8_t I2C_SCL_PIN = 9;
              
                static void initialize();

            };

        }
    }

#endif // !SYSTEM_CONFIG_H