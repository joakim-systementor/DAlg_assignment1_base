#include "display.h"

#include <iomanip>
#include <iostream>

namespace {

void print_event(const SensorEvent& event) {
    std::cout << "sensor=" << event.sensor_id
              << ", värde=" << std::fixed << std::setprecision(2) << event.value
              << ", sekvens=" << event.sequence_number;
}

}

void print_received_event(const SensorEvent& event) {
    std::cout << "Mottagen: ";
    print_event(event);
    std::cout << '\n';
}

void print_push_result(PushResult result) {
    if (result == PushResult::Added) {
        std::cout << "Resultat: Händelsen lades till\n";
    } else {
        std::cout << "Resultat: Den äldsta händelsen skrevs över\n";
    }
}

void print_buffer(const RingBuffer& buffer) {
    std::cout << "Buffert: " << buffer.size() << "/" << RingBuffer::capacity;

    if (buffer.is_empty()) {
        std::cout << ", tom\n\n";
        return;
    }

    std::cout << ", äldst sekvens=" << buffer.at(0).sequence_number << '\n';
    std::cout << "Ordning äldst till nyast: ";

    for (std::size_t index = 0; index < buffer.size(); ++index) {
        if (index > 0) {
            std::cout << " -> ";
        }
        std::cout << buffer.at(index).sequence_number;
    }

    std::cout << "\n\n";
}

void print_pop_result(bool succeeded, const SensorEvent& event) {
    if (!succeeded) {
        std::cout << "Uttag: Bufferten var tom\n";
        return;
    }

    std::cout << "Uttag: ";
    print_event(event);
    std::cout << '\n';
}
