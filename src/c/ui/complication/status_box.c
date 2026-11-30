#include <pebble.h>

#include "../../models/battery.h"
#include "../../models/bluetooth.h"
#include "../../models/phone_battery.h"
#include "../../models/quiet_time.h"
#include "../../models/seconds.h"
#include "../../models/steps.h"
#include "../../settings.h"
#include "../colors.h"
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
static GBitmap *s_bt_icon;
static GBitmap *s_quiet_icon;
static BarSource s_source;
static int s_value;
static int s_scale;
static bool s_available;
static bool s_bluetooth_icon_enabled;
static bool s_quiet_icon_enabled;
static bool s_bluetooth_connected;
static bool s_quiet_time_active;
static int s_subscription = -1;
static int s_bluetooth_subscription = -1;
static int s_quiet_subscription = -1;
static bool s_compact;

static GRect status_box_frame(void);
static void status_box_update(Layer *layer, GContext *ctx);
static int segments_lit(void);
static void set_level(int value, int scale, bool available);
static GBitmap *overlay_icon(void);
static bool segments_visible(void);
static void sync_source_subscription(void);
static void subscribe_source(void);
static void unsubscribe_source(void);
static void on_watch_battery(const BatteryState *state);
static void on_phone_battery(const PhoneBatteryState *state);
static void on_steps(const StepsState *state);
static void on_seconds(const SecondsState *state);
static void on_bluetooth(const BluetoothState *state);
static void on_quiet_time(const QuietTimeState *state);
static GBitmap *load_icon(uint32_t resource_id);
static void icon_set_ink(GBitmap *bitmap, GColor ink);
static void mark_dirty(void);

void status_box_init(Layer *parent)
{
    s_compact = false;
    s_source = settings_status_box_source();
    s_value = 0;
    s_scale = 1;
    s_available = true;
    s_bluetooth_icon_enabled = settings_status_box_bluetooth_icon_enabled();
    s_quiet_icon_enabled = settings_status_box_quiet_time_icon_enabled();
    s_bluetooth_connected = true;
    s_quiet_time_active = false;
    s_subscription = -1;
    s_bluetooth_subscription = -1;
    s_quiet_subscription = -1;
    s_bt_icon = s_bluetooth_icon_enabled ? load_icon(RESOURCE_ID_ICON_BT_DISCONNECTED) : NULL;
    s_quiet_icon = s_quiet_icon_enabled ? load_icon(RESOURCE_ID_ICON_QUIET_TIME_ACTIVE) : NULL;

    s_layer = layer_create(status_box_frame());
    layer_set_update_proc(s_layer, status_box_update);
    layer_add_child(parent, s_layer);
    if (s_bluetooth_icon_enabled)
    {
        s_bluetooth_subscription = ag_bluetooth_subscribe(on_bluetooth);
    }
    if (s_quiet_icon_enabled)
    {
        s_quiet_subscription = ag_quiet_time_subscribe(on_quiet_time);
    }
    sync_source_subscription();
}

void status_box_deinit(void)
{
    s_quiet_subscription = ag_quiet_time_unsubscribe(s_quiet_subscription);
    s_bluetooth_subscription = ag_bluetooth_unsubscribe(s_bluetooth_subscription);
    unsubscribe_source();
    layer_destroy(s_layer);
    s_layer = NULL;
    if (s_bt_icon)
    {
        gbitmap_destroy(s_bt_icon);
    }
    if (s_quiet_icon)
    {
        gbitmap_destroy(s_quiet_icon);
    }
    s_bt_icon = NULL;
    s_quiet_icon = NULL;
}

void status_box_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    if (s_layer)
    {
        layer_set_frame(s_layer, status_box_frame());
    }
}

static GRect status_box_frame(void)
{
    const bool right = settings_right_wrist_enabled();
    if (s_compact)
    {
        return GRect(right ? COMPACT_STATUS_RIGHT_X : COMPACT_STATUS_X,
                     settings_pin_popup_large() == PIN_POPUP_LARGE_HOURS ? COMPACT_STATUS_LOW_Y : COMPACT_STATUS_Y,
                     STATUS_BOX_WIDTH,
                     STATUS_BOX_HEIGHT);
    }
    return GRect(right ? STATUS_BOX_RIGHT_X : STATUS_BOX_X,
                 STATUS_BOX_Y,
                 STATUS_BOX_WIDTH,
                 STATUS_BOX_HEIGHT);
}

static void status_box_update(Layer *layer, GContext *ctx)
{
    const GRect bounds = layer_get_bounds(layer);
    GBitmap *icon = overlay_icon();
    if (icon)
    {
        graphics_context_set_compositing_mode(ctx, GCompOpSet);
        graphics_draw_bitmap_in_rect(ctx, icon, bounds);
        return;
    }

    graphics_context_set_fill_color(ctx, colors_get(COLOR_STATUS_BOX));
    graphics_fill_rect(ctx, bounds, 0, GCornerNone);

    const int lit = segments_lit();
    graphics_context_set_fill_color(ctx, colors_get(COLOR_BACKGROUND));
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
    mark_dirty();
}

static void on_bluetooth(const BluetoothState *state)
{
    if (s_bluetooth_connected == state->connected)
    {
        return;
    }

    s_bluetooth_connected = state->connected;
    sync_source_subscription();
    mark_dirty();
}

static void on_quiet_time(const QuietTimeState *state)
{
    if (s_quiet_time_active == state->active)
    {
        return;
    }

    s_quiet_time_active = state->active;
    sync_source_subscription();
    mark_dirty();
}

static GBitmap *load_icon(uint32_t resource_id)
{
    GBitmap *bitmap = gbitmap_create_with_resource(resource_id);
    icon_set_ink(bitmap, colors_get(COLOR_STATUS_BOX));
    return bitmap;
}

static void icon_set_ink(GBitmap *bitmap, GColor ink)
{
    if (!bitmap)
    {
        return;
    }

    GColor *palette = gbitmap_get_palette(bitmap);
    if (!palette || gbitmap_get_format(bitmap) != GBitmapFormat1BitPalette)
    {
        return;
    }

    for (size_t i = 0; i < 2; i++)
    {
        if (palette[i].a != 0)
        {
            palette[i] = ink;
        }
    }
}

static void mark_dirty(void)
{
    if (s_layer)
    {
        layer_mark_dirty(s_layer);
    }
}

static GBitmap *overlay_icon(void)
{
    if (s_bluetooth_icon_enabled && !s_bluetooth_connected)
    {
        return s_bt_icon;
    }
    if (s_quiet_icon_enabled && s_quiet_time_active)
    {
        return s_quiet_icon;
    }
    return NULL;
}

static bool segments_visible(void)
{
    return overlay_icon() == NULL;
}

static void sync_source_subscription(void)
{
    if (segments_visible())
    {
        if (s_subscription < 0)
        {
            subscribe_source();
        }
        return;
    }

    if (s_subscription >= 0)
    {
        unsubscribe_source();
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
