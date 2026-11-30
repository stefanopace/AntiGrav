#pragma once

#include <pebble.h>

/* Each surface has its own slot. Advanced colors replace the base color of that slot. */
typedef enum
{
    COLOR_BACKGROUND = 0,
    COLOR_HOURS,
    COLOR_MINUTES,
    COLOR_DAY_DIGITS,
    COLOR_DAY_NAME,
    COLOR_MONTH,
    COLOR_LEFT_BAR,
    COLOR_RIGHT_BAR,
    COLOR_STATUS_BOX,
    COLOR_COUNT
} ColorId;

void colors_init(Window *window);
GColor colors_get(ColorId id);
GColor colors_clock_digit(int slot);
GColor colors_day_letter(int index);
GColor colors_month_digit(int index);
