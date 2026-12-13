#include "display.h"
#include "event_simulator.h"
#include "ring_buffer.h"

#include <iostream>

int main() {
    EventSimulator simulator;
    RingBuffer buffer;

    std::cout << "Demonstration av IoT-gatewayens ringbuffert\n\n";

    while (simulator.has_next()) {
        const SensorEvent event = simulator.next();
        print_received_event(event);
        print_push_result(buffer.push(event));
        print_buffer(buffer);
    }

    std::cout << "Tre uttag ur bufferten\n";
    for (int count = 0; count < 3; ++count) {
        SensorEvent event{};
        print_pop_result(buffer.pop_oldest(event), event);
    }

    print_buffer(buffer);
    return 0;
}
