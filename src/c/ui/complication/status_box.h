#pragma once

#include <pebble.h>

void status_box_init(Layer *parent);
void status_box_deinit(void);
void status_box_set_compact(bool compact);
