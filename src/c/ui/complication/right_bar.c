#include <pebble.h>

#include "../../settings.h"
#include "../colors.h"
#include "../layout.h"
#include "right_bar.h"
#include "solid_bar.h"

static SolidBar *s_bar;
static bool s_compact;

static GRect right_bar_frame(void);

void right_bar_init(Layer *parent)
{
    s_compact = false;
    s_bar = solid_bar_create(parent, right_bar_frame(), settings_right_bar_source(), COLOR_RIGHT_BAR);
}

void right_bar_deinit(void)
{
    solid_bar_destroy(s_bar);
    s_bar = NULL;
}

void right_bar_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    solid_bar_set_frame(s_bar, right_bar_frame());
}

static GRect right_bar_frame(void)
{
    const bool right = settings_right_wrist_enabled();
    if (s_compact)
    {
        return GRect(right ? COMPACT_RIGHT_BAR_RIGHT_X : COMPACT_RIGHT_BAR_X,
                     settings_pin_popup_large() == PIN_POPUP_LARGE_HOURS ? COMPACT_BAR_LOW_Y : COMPACT_RIGHT_BAR_Y,
                     RIGHT_BAR_WIDTH,
                     RIGHT_BAR_HEIGHT);
    }
    return GRect(right ? RIGHT_BAR_RIGHT_X : RIGHT_BAR_X,
                 RIGHT_BAR_Y,
                 RIGHT_BAR_WIDTH,
                 RIGHT_BAR_HEIGHT);
}
