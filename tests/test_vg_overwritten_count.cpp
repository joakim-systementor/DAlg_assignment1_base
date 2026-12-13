#include "ring_buffer.h"

#include <cstdint>
#include <iostream>

int main() {
    RingBuffer buffer;

    if (buffer.overwritten_count() != 0) {
        std::cout << "FEL: Räknaren ska börja på 0\n";
        return 1;
    }

    for (std::uint64_t sequence = 1; sequence <= RingBuffer::capacity; ++sequence) {
        buffer.push({1, 20.0, sequence});
    }

    if (buffer.overwritten_count() != 0) {
        std::cout << "FEL: Räknaren ökade innan bufferten var full\n";
        return 1;
    }

    buffer.push({1, 20.0, 21});
    buffer.push({1, 20.0, 22});

    if (buffer.overwritten_count() != 2) {
        std::cout << "FEL: Räknaren ska vara 2 efter två överskrivningar\n";
        return 1;
    }

    std::cout << "Alla tester för överskrivningsräknaren är godkända\n";
    return 0;
}
