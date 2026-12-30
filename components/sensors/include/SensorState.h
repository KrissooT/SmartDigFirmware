#ifndef SENSOR_STATE_H
#define SENSOR_STATE_H

#include <cstdint>

namespace SmartDig
{
    namespace Sensor {
        struct SensorState
        {

            bool isConnected = false;
            bool isDataValid = false;
            uint32_t consecutiveErrors = 0;
            uint64_t lastSuccessfulReadTimeUs = 0;

        };
    }
}

#endif // !SENSOR_STATE_H