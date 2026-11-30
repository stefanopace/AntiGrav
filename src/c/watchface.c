#include <pebble.h>
#include "models/message.h"
#include "models/unobstructed.h"
#include "settings.h"
#include "models/phone_battery.h"
#include "ui/clock/aux_clock.h"
#include "ui/clock/big_clock.h"
#include "ui/complication/left_bar.h"
#include "ui/complication/right_bar.h"
#include "ui/complication/status_box.h"
#include "ui/date/date_digits.h"
#include "ui/date/day_name.h"
#include "ui/colors.h"
#include "ui/layout.h"

static Window *s_main_window;
static int s_unobstructed_subscription = -1;

static void init();
static void deinit();
static void main_window_load(Window *window);
static void main_window_unload(Window *window);
static void reset();
static void on_unobstructed(const UnobstructedState *state);

int main(void)
{
  init();
  app_event_loop();
  deinit();
}

static void init()
{
  s_main_window = window_create();

  window_set_window_handlers(s_main_window, (WindowHandlers){
                                                .load = main_window_load,
                                                .unload = main_window_unload});

  window_stack_push(s_main_window, true);
}

static void deinit()
{
  window_destroy(s_main_window);
}

static void main_window_load(Window *window)
{
  ag_settings_init(reset);
  ag_phone_battery_init();
  ag_unobstructed_init(window);

  colors_init(window);
  big_clock_init(layout_parent_layer(), ag_unobstructed_fixed_layer());
  aux_clock_init(layout_parent_layer());
  day_name_init(layout_parent_layer());
  date_digits_init(layout_parent_layer());
  left_bar_init(layout_parent_layer());
  right_bar_init(layout_parent_layer());
  status_box_init(layout_parent_layer());
  s_unobstructed_subscription = ag_unobstructed_subscribe(on_unobstructed);

  ag_phone_battery_request();
}

static void main_window_unload(Window *window)
{
  (void)window;

  s_unobstructed_subscription = ag_unobstructed_unsubscribe(s_unobstructed_subscription);
  status_box_deinit();
  right_bar_deinit();
  left_bar_deinit();
  date_digits_deinit();
  day_name_deinit();
  aux_clock_deinit();
  big_clock_deinit();
  ag_unobstructed_deinit();
  ag_phone_battery_deinit();
  ag_settings_deinit();
}

static void on_unobstructed(const UnobstructedState *state)
{
  bool compact = state->shift_y != 0;
  big_clock_set_compact(compact);
  aux_clock_set_compact(compact);
  day_name_set_compact(compact);
  date_digits_set_compact(compact);
  left_bar_set_compact(compact);
  right_bar_set_compact(compact);
  status_box_set_compact(compact);
}

static void reset()
{
  // keeps app message open by keeping a fake subscriber
  int message_hold = ag_message_subscribe(NULL);
  window_stack_pop(false);
  deinit();
  init();
  ag_message_unsubscribe(message_hold);
}
