#include <pebble.h>

#include "../settings.h"
#include "colors.h"

static GColor s_colors[COLOR_COUNT];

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

void colors_init(Window *window)
{
    const GColor accent = invert_mono(GColorFromHEX(settings_accent_color()));
    const GColor foreground = invert_mono(GColorWhite);
    const GColor background = invert_mono(GColorBlack);

    s_colors[COLOR_BACKGROUND] = background;
    s_colors[COLOR_CLOCK] = foreground;
    s_colors[COLOR_AUX] = foreground;
    s_colors[COLOR_DAY_DIGITS] = foreground;
    s_colors[COLOR_DAY_NAME] = accent;
    s_colors[COLOR_MONTH] = accent;
    s_colors[COLOR_LEFT_BAR] = accent;
    s_colors[COLOR_RIGHT_BAR] = accent;
    s_colors[COLOR_STATUS_BOX] = accent;
    s_colors[COLOR_STATUS_MARK] = background;

    window_set_background_color(window, s_colors[COLOR_BACKGROUND]);
}

GColor colors_get(ColorId id)
{
    if (id >= COLOR_COUNT)
    {
        return s_colors[COLOR_CLOCK];
    }
    return s_colors[id];
}
