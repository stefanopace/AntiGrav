#pragma once

#include <pebble.h>

void big_clock_init(Layer *shifting, Layer *fixed);
void big_clock_deinit(void);
void big_clock_set_compact(bool compact);
