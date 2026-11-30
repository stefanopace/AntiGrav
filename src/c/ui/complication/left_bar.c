#include <pebble.h>

#include "../../settings.h"
#include "../colors.h"
#include "../layout.h"
#include "left_bar.h"
#include "solid_bar.h"

static SolidBar *s_bar;
static bool s_compact;

static GRect left_bar_frame(void);

void left_bar_init(Layer *parent)
{
    s_compact = false;
    s_bar = solid_bar_create(parent, left_bar_frame(), settings_left_bar_source(), COLOR_LEFT_BAR);
}

void left_bar_deinit(void)
{
    solid_bar_destroy(s_bar);
    s_bar = NULL;
}

void left_bar_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    solid_bar_set_frame(s_bar, left_bar_frame());
}

static GRect left_bar_frame(void)
{
    const bool right = settings_right_wrist_enabled();
    if (s_compact)
    {
        return GRect(right ? COMPACT_LEFT_BAR_RIGHT_X : COMPACT_LEFT_BAR_X,
                     settings_pin_popup_large() == PIN_POPUP_LARGE_HOURS ? COMPACT_BAR_LOW_Y : COMPACT_LEFT_BAR_Y,
                     LEFT_BAR_WIDTH,
                     LEFT_BAR_HEIGHT);
    }
    return GRect(right ? LEFT_BAR_RIGHT_X : LEFT_BAR_X,
                 LEFT_BAR_Y,
                 LEFT_BAR_WIDTH,
                 LEFT_BAR_HEIGHT);
}
