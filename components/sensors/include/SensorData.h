#ifndef SENSOR_DATA_H
#define SENSOR_DATA_H

#include <cstdint>

namespace SmartDig
{
    enum class SensorId : uint8_t
    {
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
        SensorId id = SensorId::Chassis;
        Quaternion orientation;
    };

}

#endif // !SENSOR_DATA_H
