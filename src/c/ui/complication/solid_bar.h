#pragma once

#include <pebble.h>

#include "../../settings.h"

typedef struct SolidBar SolidBar;

SolidBar *solid_bar_create(Layer *parent, GRect frame, BarSource source);
void solid_bar_destroy(SolidBar *bar);
