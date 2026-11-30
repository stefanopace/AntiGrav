#pragma once

#include <pebble.h>

#include "../../settings.h"
#include "../colors.h"

typedef struct SolidBar SolidBar;

SolidBar *solid_bar_create(Layer *parent, GRect frame, BarSource source, ColorId color);
void solid_bar_destroy(SolidBar *bar);
void solid_bar_set_frame(SolidBar *bar, GRect frame);
