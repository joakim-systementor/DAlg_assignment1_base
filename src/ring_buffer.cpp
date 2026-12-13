#include "ring_buffer.h"

PushResult RingBuffer::push(const SensorEvent& event) {
    // TODO: Implementera insättning och överskrivning enligt uppgiftsbeskrivningen
    (void)event;
    return PushResult::Added;
}

bool RingBuffer::pop_oldest(SensorEvent& result) {
    // TODO: Hämta och ta bort den äldsta händelsen
    // Resultatparametern ska lämnas oförändrad om bufferten är tom
    (void)result;
    return false;
}

bool RingBuffer::is_empty() const {
    // TODO: Returnera true endast när bufferten är tom
    return true;
}

bool RingBuffer::is_full() const {
    // TODO: Returnera true endast när bufferten är full
    return false;
}

std::size_t RingBuffer::size() const {
    // TODO: Returnera antalet lagrade händelser
    return 0;
}

bool RingBuffer::peek_oldest(SensorEvent& result) const {
    // Frivillig VG-förbättring 1
    // TODO: Implementera endast om du väljer denna förbättring
    (void)result;
    return false;
}

std::size_t RingBuffer::overwritten_count() const {
    // Frivillig VG-förbättring 2
    // TODO: Ändra endast om du väljer denna förbättring
    return overwritten_count_;
}
