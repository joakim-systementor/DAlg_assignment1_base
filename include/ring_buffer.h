#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include "sensor_event.h"

#include <array>
#include <cstddef>

enum class PushResult {
    Added,
    OverwroteOldest
};

class RingBuffer {
public:
    static constexpr std::size_t capacity = 20;

    PushResult push(const SensorEvent& event);
    bool pop_oldest(SensorEvent& result);

    bool is_empty() const;
    bool is_full() const;
    std::size_t size() const;

    // Används av den givna utskriftskoden och ska inte ändras
    const SensorEvent& at(std::size_t offset) const {
        return events_[(read_index_ + offset) % capacity];
    }

    // Frivillig VG-förbättring 1
    // TODO: Implementera peek_oldest här och i ring_buffer.cpp om du väljer denna förbättring
    bool peek_oldest(SensorEvent& result) const;

    // Frivillig VG-förbättring 2
    // TODO: Använd och uppdatera räknaren om du väljer denna förbättring
    std::size_t overwritten_count() const;

private:
    std::array<SensorEvent, capacity> events_{};
    std::size_t read_index_ = 0;
    std::size_t event_count_ = 0;
    std::size_t overwritten_count_ = 0;
};

#endif
