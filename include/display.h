#ifndef DISPLAY_H
#define DISPLAY_H

#include "ring_buffer.h"
#include "sensor_event.h"

void print_received_event(const SensorEvent& event);
void print_push_result(PushResult result);
void print_buffer(const RingBuffer& buffer);
void print_pop_result(bool succeeded, const SensorEvent& event);

#endif
