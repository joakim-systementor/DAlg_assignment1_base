#ifndef EVENT_SIMULATOR_H
#define EVENT_SIMULATOR_H

#include "sensor_event.h"

#include <cstddef>
#include <vector>

class EventSimulator {
public:
    EventSimulator();

    bool has_next() const;
    SensorEvent next();

private:
    std::vector<SensorEvent> events_;
    std::size_t next_index_ = 0;
};

#endif
