#include <pebble.h>

#include "../../models/battery.h"
#include "../../models/phone_battery.h"
#include "../../models/seconds.h"
#include "../../models/steps.h"
#include "../../settings.h"
#include "../colors.h"
#include "solid_bar.h"

/* Solid bars draw a hairline on the short side when the source has no value. */
#define SOLID_BAR_UNAVAILABLE_WIDTH 2
#define SOLID_BAR_SLOTS 2

struct SolidBar
{
    bool used;
    Layer *layer;
    BarSource source;
    ColorId color;
    int value;
    int scale;
    bool available;
    int subscription;
};

static SolidBar s_bars[SOLID_BAR_SLOTS];

static void solid_bar_update(Layer *layer, GContext *ctx);
static void set_level(SolidBar *bar, int value, int scale, bool available);
static void subscribe_source(SolidBar *bar);
static void unsubscribe_source(SolidBar *bar);
static SolidBar *bar_from_layer(Layer *layer);
static void on_watch_battery(const BatteryState *state);
static void on_phone_battery(const PhoneBatteryState *state);
static void on_steps(const StepsState *state);
static void on_seconds(const SecondsState *state);

SolidBar *solid_bar_create(Layer *parent, GRect frame, BarSource source, ColorId color)
{
    SolidBar *bar = NULL;
    for (int i = 0; i < SOLID_BAR_SLOTS; i++)
    {
        if (!s_bars[i].used)
        {
            bar = &s_bars[i];
            break;
        }
    }
    if (bar == NULL)
    {
        return NULL;
    }

    *bar = (SolidBar){0};
    bar->used = true;
    bar->source = source;
    bar->color = color;
    bar->scale = 1;
    bar->available = true;
    bar->subscription = -1;
    bar->layer = layer_create(frame);
    layer_set_update_proc(bar->layer, solid_bar_update);
    layer_add_child(parent, bar->layer);
    subscribe_source(bar);
    return bar;
}

void solid_bar_set_frame(SolidBar *bar, GRect frame)
{
    if (bar == NULL || !bar->used || bar->layer == NULL)
    {
        return;
    }
    layer_set_frame(bar->layer, frame);
}

void solid_bar_destroy(SolidBar *bar)
{
    if (bar == NULL || !bar->used)
    {
        return;
    }

    unsubscribe_source(bar);
    layer_destroy(bar->layer);
    *bar = (SolidBar){0};
    bar->subscription = -1;
}

static void solid_bar_update(Layer *layer, GContext *ctx)
{
    const SolidBar *bar = bar_from_layer(layer);
    if (bar == NULL)
    {
        return;
    }

    const GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, colors_get(bar->color));

    if (!bar->available)
    {
        const int width = SOLID_BAR_UNAVAILABLE_WIDTH;
        const int x = (bounds.size.w - width) / 2;
        graphics_fill_rect(ctx, GRect(x, 0, width, bounds.size.h), 0, GCornerNone);
        return;
    }

    int filled = 0;
    if (bar->value > 0 && bar->scale > 0)
    {
        if (bar->value >= bar->scale)
        {
            filled = bounds.size.h;
        }
        else
        {
            filled = (int)(((long long)bounds.size.h * bar->value) / bar->scale);
        }
    }
    if (filled <= 0)
    {
        return;
    }

    graphics_fill_rect(ctx,
                       GRect(0, bounds.size.h - filled, bounds.size.w, filled),
                       0,
                       GCornerNone);
}

static void set_level(SolidBar *bar, int value, int scale, bool available)
{
    if (bar->value == value && bar->scale == scale && bar->available == available)
    {
        return;
    }

    bar->value = value;
    bar->scale = scale;
    bar->available = available;
    if (bar->layer)
    {
        layer_mark_dirty(bar->layer);
    }
}

static void subscribe_source(SolidBar *bar)
{
    switch (bar->source)
    {
    case BAR_SOURCE_PHONE_BATTERY:
        bar->subscription = ag_phone_battery_subscribe(on_phone_battery);
        break;
    case BAR_SOURCE_STEPS:
        bar->subscription = ag_steps_subscribe(on_steps);
        break;
    case BAR_SOURCE_SECONDS:
        bar->subscription = ag_seconds_subscribe(on_seconds);
        break;
    case BAR_SOURCE_WATCH_BATTERY:
    default:
        bar->subscription = ag_battery_subscribe(on_watch_battery);
        break;
    }
}

static void unsubscribe_source(SolidBar *bar)
{
    switch (bar->source)
    {
    case BAR_SOURCE_PHONE_BATTERY:
        bar->subscription = ag_phone_battery_unsubscribe(bar->subscription);
        break;
    case BAR_SOURCE_STEPS:
        bar->subscription = ag_steps_unsubscribe(bar->subscription);
        break;
    case BAR_SOURCE_SECONDS:
        bar->subscription = ag_seconds_unsubscribe(bar->subscription);
        break;
    case BAR_SOURCE_WATCH_BATTERY:
    default:
        bar->subscription = ag_battery_unsubscribe(bar->subscription);
        break;
    }
}

static SolidBar *bar_from_layer(Layer *layer)
{
    for (int i = 0; i < SOLID_BAR_SLOTS; i++)
    {
        if (s_bars[i].used && s_bars[i].layer == layer)
        {
            return &s_bars[i];
        }
    }
    return NULL;
}

static void on_watch_battery(const BatteryState *state)
{
    for (int i = 0; i < SOLID_BAR_SLOTS; i++)
    {
        if (s_bars[i].used && s_bars[i].source == BAR_SOURCE_WATCH_BATTERY)
        {
            set_level(&s_bars[i], state->percent, 100, true);
        }
    }
}

static void on_phone_battery(const PhoneBatteryState *state)
{
    for (int i = 0; i < SOLID_BAR_SLOTS; i++)
    {
        if (s_bars[i].used && s_bars[i].source == BAR_SOURCE_PHONE_BATTERY)
        {
            set_level(&s_bars[i], state->percent, 100, state->available);
        }
    }
}

static void on_steps(const StepsState *state)
{
    int percent = state->goal_percent;
    if (percent > 100)
    {
        percent = 100;
    }
    for (int i = 0; i < SOLID_BAR_SLOTS; i++)
    {
        if (s_bars[i].used && s_bars[i].source == BAR_SOURCE_STEPS)
        {
            set_level(&s_bars[i], percent, 100, true);
        }
    }
}

static void on_seconds(const SecondsState *state)
{
    bool available = state->active && state->amount >= 0;
    int amount = available ? state->amount : 0;
    if (amount > 59)
    {
        amount = 59;
    }
    for (int i = 0; i < SOLID_BAR_SLOTS; i++)
    {
        if (s_bars[i].used && s_bars[i].source == BAR_SOURCE_SECONDS)
        {
            set_level(&s_bars[i], amount, 60, available);
        }
    }
}
