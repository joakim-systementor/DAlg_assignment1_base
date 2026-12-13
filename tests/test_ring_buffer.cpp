#include "ring_buffer.h"

#include <cstdint>
#include <iostream>
#include <string>

namespace {

int failed_tests = 0;

SensorEvent make_event(std::uint64_t sequence_number) {
    return {
        static_cast<int>(sequence_number % 4) + 1,
        20.0 + static_cast<double>(sequence_number),
        sequence_number
    };
}

void expect(bool condition, const std::string& description) {
    if (condition) {
        std::cout << "GODKÄNT: " << description << '\n';
    } else {
        std::cout << "FEL: " << description << '\n';
        ++failed_tests;
    }
}

void test_new_buffer() {
    RingBuffer buffer;
    expect(buffer.is_empty(), "En ny buffert är tom");
    expect(!buffer.is_full(), "En ny buffert är inte full");
    expect(buffer.size() == 0, "En ny buffert har storleken 0");
}

void test_push_and_pop() {
    RingBuffer buffer;
    const SensorEvent input = make_event(1);

    expect(buffer.push(input) == PushResult::Added, "push returnerar Added");
    expect(!buffer.is_empty(), "Bufferten är inte tom efter push");
    expect(buffer.size() == 1, "Storleken är 1 efter push");

    SensorEvent output{};
    expect(buffer.pop_oldest(output), "pop_oldest lyckas när en händelse finns");
    expect(output.sequence_number == 1, "pop_oldest returnerar rätt händelse");
    expect(buffer.is_empty(), "Bufferten är tom efter sista uttaget");
}

void test_pop_from_empty_buffer() {
    RingBuffer buffer;
    SensorEvent output{99, 99.0, 99};

    expect(!buffer.pop_oldest(output), "pop_oldest returnerar false för tom buffert");
    expect(
        output.sensor_id == 99 && output.value == 99.0 && output.sequence_number == 99,
        "Resultatparametern lämnas oförändrad"
    );
}

void test_full_buffer_and_overwrite() {
    RingBuffer buffer;

    for (std::uint64_t sequence = 1; sequence <= RingBuffer::capacity; ++sequence) {
        expect(
            buffer.push(make_event(sequence)) == PushResult::Added,
            "Insättning före full buffert returnerar Added"
        );
    }

    expect(buffer.is_full(), "Bufferten är full efter 20 insättningar");
    expect(buffer.size() == RingBuffer::capacity, "Full buffert har storleken 20");
    expect(
        buffer.push(make_event(21)) == PushResult::OverwroteOldest,
        "Insättning i full buffert rapporterar överskrivning"
    );
    expect(buffer.size() == RingBuffer::capacity, "Storleken förblir 20 efter överskrivning");

    SensorEvent output{};
    expect(buffer.pop_oldest(output), "Uttag lyckas efter överskrivning");
    expect(output.sequence_number == 2, "Den äldsta händelsen skrevs över");
}

void test_multiple_wraps_and_order() {
    RingBuffer buffer;

    for (std::uint64_t sequence = 1; sequence <= 65; ++sequence) {
        buffer.push(make_event(sequence));
    }

    bool correct_order = true;
    for (std::uint64_t expected = 46; expected <= 65; ++expected) {
        SensorEvent output{};
        if (!buffer.pop_oldest(output) || output.sequence_number != expected) {
            correct_order = false;
            break;
        }
    }

    expect(correct_order, "Ordningen är korrekt efter flera omslag");
    expect(buffer.is_empty(), "Bufferten är tom efter alla uttag");
}

void test_reuse_after_pop() {
    RingBuffer buffer;

    for (std::uint64_t sequence = 1; sequence <= RingBuffer::capacity; ++sequence) {
        buffer.push(make_event(sequence));
    }

    bool first_values_correct = true;
    for (std::uint64_t expected = 1; expected <= 7; ++expected) {
        SensorEvent output{};
        if (!buffer.pop_oldest(output) || output.sequence_number != expected) {
            first_values_correct = false;
            break;
        }
    }

    expect(first_values_correct, "De första sju händelserna tas ut i rätt ordning");
    expect(buffer.size() == 13, "Storleken är 13 efter sju uttag");

    bool additions_reported_correctly = true;
    for (std::uint64_t sequence = 21; sequence <= 27; ++sequence) {
        if (buffer.push(make_event(sequence)) != PushResult::Added) {
            additions_reported_correctly = false;
        }
    }

    expect(additions_reported_correctly, "Återinsättning på lediga platser returnerar Added");
    expect(buffer.is_full(), "Bufferten är full efter återinsättning");

    bool remaining_order_correct = true;
    for (std::uint64_t expected = 8; expected <= 27; ++expected) {
        SensorEvent output{};
        if (!buffer.pop_oldest(output) || output.sequence_number != expected) {
            remaining_order_correct = false;
            break;
        }
    }

    expect(remaining_order_correct, "Ordningen är korrekt efter uttag och återinsättning");
    expect(buffer.is_empty(), "Bufferten är tom efter det blandade scenariot");
}

}

int main() {
    test_new_buffer();
    test_push_and_pop();
    test_pop_from_empty_buffer();
    test_full_buffer_and_overwrite();
    test_multiple_wraps_and_order();
    test_reuse_after_pop();

    if (failed_tests == 0) {
        std::cout << "\nAlla tester är godkända\n";
        return 0;
    }

    std::cout << "\nAntal underkända tester: " << failed_tests << '\n';
    return 1;
}
