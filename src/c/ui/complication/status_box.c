#include <pebble.h>

#include "../../models/battery.h"
#include "../../models/phone_battery.h"
#include "../../models/seconds.h"
#include "../../models/steps.h"
#include "../../settings.h"
#include "../layout.h"
#include "status_box.h"

#define STATUS_BOX_SEGMENTS 4

typedef struct
{
    int x;
    int y;
} SegmentOffset;

/* Clockwise from the top right. */
static const SegmentOffset s_segments[STATUS_BOX_SEGMENTS] = {
    {STATUS_BOX_SEG_TR_X, STATUS_BOX_SEG_TR_Y},
    {STATUS_BOX_SEG_BR_X, STATUS_BOX_SEG_BR_Y},
    {STATUS_BOX_SEG_BL_X, STATUS_BOX_SEG_BL_Y},
    {STATUS_BOX_SEG_TL_X, STATUS_BOX_SEG_TL_Y},
};

static Layer *s_layer;
static BarSource s_source;
static int s_value;
static int s_scale;
static bool s_available;
static int s_subscription = -1;

static GRect status_box_frame(void);
static void status_box_update(Layer *layer, GContext *ctx);
static int segments_lit(void);
static void set_level(int value, int scale, bool available);
static void subscribe_source(void);
static void unsubscribe_source(void);
static void on_watch_battery(const BatteryState *state);
static void on_phone_battery(const PhoneBatteryState *state);
static void on_steps(const StepsState *state);
static void on_seconds(const SecondsState *state);

void status_box_init(Layer *parent)
{
    s_source = settings_status_box_source();
    s_value = 0;
    s_scale = 1;
    s_available = true;
    s_subscription = -1;

    s_layer = layer_create(status_box_frame());
    layer_set_update_proc(s_layer, status_box_update);
    layer_add_child(parent, s_layer);
    subscribe_source();
}

void status_box_deinit(void)
{
    unsubscribe_source();
    layer_destroy(s_layer);
    s_layer = NULL;
}

static GRect status_box_frame(void)
{
    const bool right = settings_right_wrist_enabled();
    return GRect(right ? STATUS_BOX_RIGHT_X : STATUS_BOX_X,
                 STATUS_BOX_Y,
                 STATUS_BOX_WIDTH,
                 STATUS_BOX_HEIGHT);
}

static void status_box_update(Layer *layer, GContext *ctx)
{
    const GRect bounds = layer_get_bounds(layer);
    graphics_context_set_fill_color(ctx, GColorWhite);
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);

    const int lit = segments_lit();
    graphics_context_set_fill_color(ctx, GColorBlack);
    for (int i = 0; i < lit; i++)
    {
        graphics_fill_rect(ctx,
                           GRect(s_segments[i].x, s_segments[i].y, STATUS_BOX_SEG_SIZE, STATUS_BOX_SEG_SIZE),
                           0,
                           GCornerNone);
    }
}

static int segments_lit(void)
{
    int value = s_value;
    int scale = s_scale;
    if (!s_available)
    {
        return 0;
    }
    if (s_source == BAR_SOURCE_SECONDS && value <= 0)
    {
        value = 1;
    }
    if (value <= 0 || scale <= 0)
    {
        return 0;
    }
    if (value >= scale)
    {
        return STATUS_BOX_SEGMENTS;
    }

    if (s_source == BAR_SOURCE_STEPS)
    {
        return value * STATUS_BOX_SEGMENTS / scale;
    }

    int product = value * STATUS_BOX_SEGMENTS;
    int segments = product / scale;
    if (product % scale != 0)
    {
        segments += 1;
    }
    return segments;
}

static void set_level(int value, int scale, bool available)
{
    if (s_value == value && s_scale == scale && s_available == available)
    {
        return;
    }

    s_value = value;
    s_scale = scale;
    s_available = available;
    if (s_layer)
    {
        layer_mark_dirty(s_layer);
    }
}

static void subscribe_source(void)
{
    switch (s_source)
    {
    case BAR_SOURCE_PHONE_BATTERY:
        s_subscription = ag_phone_battery_subscribe(on_phone_battery);
        break;
    case BAR_SOURCE_STEPS:
        s_subscription = ag_steps_subscribe(on_steps);
        break;
    case BAR_SOURCE_SECONDS:
        s_subscription = ag_seconds_subscribe(on_seconds);
        break;
    case BAR_SOURCE_WATCH_BATTERY:
    default:
        s_subscription = ag_battery_subscribe(on_watch_battery);
        break;
    }
}

static void unsubscribe_source(void)
{
    switch (s_source)
    {
    case BAR_SOURCE_PHONE_BATTERY:
        s_subscription = ag_phone_battery_unsubscribe(s_subscription);
        break;
    case BAR_SOURCE_STEPS:
        s_subscription = ag_steps_unsubscribe(s_subscription);
        break;
    case BAR_SOURCE_SECONDS:
        s_subscription = ag_seconds_unsubscribe(s_subscription);
        break;
    case BAR_SOURCE_WATCH_BATTERY:
    default:
        s_subscription = ag_battery_unsubscribe(s_subscription);
        break;
    }
}

static void on_watch_battery(const BatteryState *state)
{
    set_level(state->percent, 100, true);
}

static void on_phone_battery(const PhoneBatteryState *state)
{
    set_level(state->percent, 100, state->available);
}

static void on_steps(const StepsState *state)
{
    int percent = state->goal_percent;
    if (percent > 100)
    {
        percent = 100;
    }
    set_level(percent, 100, true);
}

static void on_seconds(const SecondsState *state)
{
    if (!state->active || state->amount < 0)
    {
        set_level(0, 60, false);
        return;
    }

    int amount = state->amount;
    if (amount > 59)
    {
        amount = 59;
    }
    set_level(amount, 60, true);
}
