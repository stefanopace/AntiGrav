#include <pebble.h>

#include "../../settings.h"
#include "../colors.h"
#include "../layout.h"
#include "right_bar.h"
#include "solid_bar.h"

static SolidBar *s_bar;

static GRect right_bar_frame(void);

void right_bar_init(Layer *parent)
{
    s_bar = solid_bar_create(parent, right_bar_frame(), settings_right_bar_source(), COLOR_RIGHT_BAR);
}

void right_bar_deinit(void)
{
    solid_bar_destroy(s_bar);
    s_bar = NULL;
}

static GRect right_bar_frame(void)
{
    const bool right = settings_right_wrist_enabled();
    return GRect(right ? RIGHT_BAR_RIGHT_X : RIGHT_BAR_X,
                 RIGHT_BAR_Y,
                 RIGHT_BAR_WIDTH,
                 RIGHT_BAR_HEIGHT);
}
