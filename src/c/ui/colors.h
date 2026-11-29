#pragma once

#include <pebble.h>

/* Each surface has its own slot so a later override can retarget one of them. */
typedef enum
{
    COLOR_BACKGROUND = 0,
    COLOR_CLOCK,
    COLOR_AUX,
    COLOR_DAY_DIGITS,
    COLOR_DAY_NAME,
    COLOR_MONTH,
    COLOR_LEFT_BAR,
    COLOR_RIGHT_BAR,
    COLOR_STATUS_BOX,
    COLOR_STATUS_MARK,
    COLOR_COUNT
} ColorId;

void colors_init(Window *window);
GColor colors_get(ColorId id);
