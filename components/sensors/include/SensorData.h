#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <cstdint>

namespace SmartDig
{
    namespace Sensor {
        enum class SensorId : uint8_t
        {
            Unknown,
            Chassis,
            Boom,
            Arm,
            Bucket
        };

        struct Quaternion
        {
            float w = 1.0f;
            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;
        };


        struct SensorData
        {
            SensorId id = SensorId::Unknown;
            Quaternion orientation;
            uint64_t timestampUs = 0;
        };
    }
}

#endif // !SENSOR_DATA_H
