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
#include "ui/layout.h"

static Window *s_main_window;

static void init();
static void deinit();
static void main_window_load(Window *window);
static void main_window_unload(Window *window);
static void reset();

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

  window_set_background_color(window, GColorBlack);
  big_clock_init(layout_parent_layer());
  aux_clock_init(layout_parent_layer());
  day_name_init(layout_parent_layer());
  date_digits_init(layout_parent_layer());
  left_bar_init(layout_parent_layer());
  right_bar_init(layout_parent_layer());
  status_box_init(layout_parent_layer());

  ag_phone_battery_request();
}

static void main_window_unload(Window *window)
{
  (void)window;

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

static void reset()
{
  // keeps app message open by keeping a fake subscriber
  int message_hold = ag_message_subscribe(NULL);
  window_stack_pop(false);
  deinit();
  init();
  ag_message_unsubscribe(message_hold);
}
