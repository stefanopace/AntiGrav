#include <pebble.h>

#include <math.h>

#include "../models/clock.h"
#include "../settings.h"
#include "colors.h"

#define ACCENT_STEPS 7

static GColor s_colors[COLOR_COUNT];
static GColor s_accent[ACCENT_STEPS];

typedef struct
{
    float h;
    float s;
    float v;
} Hsv;

static float wrap_positive(float value, float period)
{
    float wrapped = fmodf(value, period);
    if (wrapped < 0)
    {
        wrapped += period;
    }
    return wrapped;
}

static void rgb_to_hsv(int red, int green, int blue, Hsv *hsv)
{
    float r = red / 255.0f;
    float g = green / 255.0f;
    float b = blue / 255.0f;
    float max = r;
    float min = r;
    if (g > max)
    {
        max = g;
    }
    if (b > max)
    {
        max = b;
    }
    if (g < min)
    {
        min = g;
    }
    if (b < min)
    {
        min = b;
    }

    float delta = max - min;
    hsv->v = max;
    hsv->s = max == 0 ? 0 : delta / max;
    if (delta == 0)
    {
        hsv->h = 0;
        return;
    }
    if (max == r)
    {
        hsv->h = 60.0f * wrap_positive((g - b) / delta, 6.0f);
    }
    else if (max == g)
    {
        hsv->h = 60.0f * ((b - r) / delta + 2.0f);
    }
    else
    {
        hsv->h = 60.0f * ((r - g) / delta + 4.0f);
    }
    hsv->h = wrap_positive(hsv->h, 360.0f);
}

static int channel_byte(float unit)
{
    if (unit < 0)
    {
        unit = 0;
    }
    else if (unit > 1)
    {
        unit = 1;
    }
    return (int)(unit * 255.0f + 0.5f);
}

static GColor hsv_to_color(float h, float s, float v)
{
    float hue = wrap_positive(h, 360.0f);
    float c = v * s;
    float hp = hue / 60.0f;
    float x = c * (1.0f - fabsf(wrap_positive(hp, 2.0f) - 1.0f));
    float m = v - c;
    float red = 0;
    float green = 0;
    float blue = 0;
    int sector = (int)hp;
    if (sector >= 6)
    {
        sector = 0;
    }
    switch (sector)
    {
    case 0:
        red = c;
        green = x;
        break;
    case 1:
        red = x;
        green = c;
        break;
    case 2:
        green = c;
        blue = x;
        break;
    case 3:
        green = x;
        blue = c;
        break;
    case 4:
        red = x;
        blue = c;
        break;
    default:
        red = c;
        blue = x;
        break;
    }
    return GColorFromRGB(channel_byte(red + m), channel_byte(green + m), channel_byte(blue + m));
}

static void hsv_from_hex(int hex, Hsv *hsv)
{
    rgb_to_hsv((hex >> 16) & 0xff, (hex >> 8) & 0xff, hex & 0xff, hsv);
}

static GColor invert_mono(GColor color);

static void build_accent(void)
{
    Hsv start;
    Hsv end;
    hsv_from_hex(settings_accent_color(), &start);
    hsv_from_hex(settings_accent_end_color(), &end);
    if (start.s == 0)
    {
        start.h = end.h;
    }
    if (end.s == 0)
    {
        end.h = start.h;
    }
    float hue_delta = wrap_positive(end.h - start.h + 540.0f, 360.0f) - 180.0f;
    for (int step = 0; step < ACCENT_STEPS; step++)
    {
        float t = step / (float)(ACCENT_STEPS - 1);
        GColor color = hsv_to_color(start.h + hue_delta * t,
                                    start.s + (end.s - start.s) * t,
                                    start.v + (end.v - start.v) * t);
        s_accent[step] = invert_mono(color);
    }
}

static int accent_step(ColorId id)
{
    switch (id)
    {
    case COLOR_STATUS_BOX:
        return 0;
    case COLOR_LEFT_BAR:
    case COLOR_RIGHT_BAR:
        return 1;
    default:
        return -1;
    }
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
    int step = accent_step(id);
    if (step >= 0)
    {
        return s_accent[step];
    }
    return invert_mono(id == COLOR_BACKGROUND ? GColorBlack : GColorWhite);
}

void colors_init(Window *window)
{
    build_accent();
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

GColor colors_day_letter(int index)
{
    if (index < 0)
    {
        index = 0;
    }
    else if (index > 2)
    {
        index = 2;
    }
    if (settings_advanced_colors_enabled())
    {
        return s_colors[COLOR_DAY_NAME];
    }
    return s_accent[2 + index];
}

GColor colors_month_digit(int index)
{
    if (index < 0)
    {
        index = 0;
    }
    else if (index > 1)
    {
        index = 1;
    }
    if (settings_advanced_colors_enabled())
    {
        return s_colors[COLOR_MONTH];
    }
    return s_accent[5 + index];
}
