#pragma once

#include <pebble.h>

void aux_clock_init(Layer *parent);
void aux_clock_deinit(void);
void aux_clock_set_compact(bool compact);
