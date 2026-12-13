#include "event_simulator.h"

EventSimulator::EventSimulator() {
    events_.reserve(24);

    for (std::uint64_t sequence = 1; sequence <= 24; ++sequence) {
        const int sensor_id = static_cast<int>((sequence - 1) % 4) + 1;
        const double value = 18.0 + static_cast<double>(sequence) * 0.25;
        events_.push_back({sensor_id, value, sequence});
    }
}

bool EventSimulator::has_next() const {
    return next_index_ < events_.size();
}

SensorEvent EventSimulator::next() {
    return events_.at(next_index_++);
}
