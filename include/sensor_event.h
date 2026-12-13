#ifndef SENSOR_EVENT_H
#define SENSOR_EVENT_H

#include <cstdint>

struct SensorEvent {
    int sensor_id;
    double value;
    std::uint64_t sequence_number;
};

#endif
