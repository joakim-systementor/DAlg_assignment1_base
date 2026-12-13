#include "ring_buffer.h"

#include <iostream>

int main() {
    RingBuffer buffer;
    SensorEvent result{99, 99.0, 99};

    if (buffer.peek_oldest(result)) {
        std::cout << "FEL: peek_oldest ska returnera false för tom buffert\n";
        return 1;
    }

    if (result.sequence_number != 99) {
        std::cout << "FEL: Resultatparametern ändrades för tom buffert\n";
        return 1;
    }

    buffer.push({1, 21.5, 1});
    buffer.push({2, 22.5, 2});

    if (!buffer.peek_oldest(result) || result.sequence_number != 1) {
        std::cout << "FEL: peek_oldest gav inte den äldsta händelsen\n";
        return 1;
    }

    if (buffer.size() != 2) {
        std::cout << "FEL: peek_oldest tog bort en händelse\n";
        return 1;
    }

    std::cout << "Alla tester för peek_oldest är godkända\n";
    return 0;
}
