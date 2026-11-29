#include <pebble.h>

#include "../models/clock.h"
#include "../settings.h"
#include "colors.h"

static GColor s_colors[COLOR_COUNT];

static bool uses_accent(ColorId id)
{
    switch (id)
    {
    case COLOR_DAY_NAME:
    case COLOR_MONTH:
    case COLOR_LEFT_BAR:
    case COLOR_RIGHT_BAR:
    case COLOR_STATUS_BOX:
        return true;
    default:
        return false;
    }
}

static GColor base_color(ColorId id)
{
    if (id == COLOR_BACKGROUND)
    {
        return GColorBlack;
    }
    if (uses_accent(id))
    {
        return GColorFromHEX(settings_accent_color());
    }
    return GColorWhite;
}

static GColor invert_mono(GColor color)
{
    if (!settings_invert_colors_enabled())
    {
        return color;
    }
    if (gcolor_equal(color, GColorWhite))
    {
        return GColorBlack;
    }
    if (gcolor_equal(color, GColorBlack))
    {
        return GColorWhite;
    }
    return color;
}

static GColor resolved_color(ColorId id)
{
    if (settings_advanced_colors_enabled())
    {
        return GColorFromHEX(settings_color_override(id));
    }
    return invert_mono(base_color(id));
}

void colors_init(Window *window)
{
    for (int id = 0; id < COLOR_COUNT; id++)
    {
        s_colors[id] = resolved_color((ColorId)id);
    }

    window_set_background_color(window, s_colors[COLOR_BACKGROUND]);
}

GColor colors_get(ColorId id)
{
    if (id >= COLOR_COUNT)
    {
        return s_colors[COLOR_HOURS];
    }
    return s_colors[id];
}

GColor colors_clock_digit(int slot)
{
    if (slot == CLOCK_HOUR_DEC || slot == CLOCK_HOUR_UNI)
    {
        return colors_get(COLOR_HOURS);
    }
    return colors_get(COLOR_MINUTES);
}
