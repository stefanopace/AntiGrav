#pragma once

#include <pebble.h>

void date_digits_init(Layer *parent);
void date_digits_deinit(void);
void date_digits_set_compact(bool compact);
