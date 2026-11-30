#include <pebble.h>

#include "../../models/clock.h"
#include "../../settings.h"
#include "../colors.h"
#include "../font_style.h"
#include "../layout.h"
#include "aux_clock.h"

static TextLayer *s_digit_layers[CLOCK_DIGIT_COUNT];
static char s_digit_text[CLOCK_DIGIT_COUNT][2];
static GFont s_tilt_font;
static GFont s_square_font;
static bool s_compact;
static int s_clock_subscription = -1;

static TextLayer *create_digit_layer(Layer *parent, GRect frame, GFont font, GColor color);
static GRect digit_frame(int slot);
static GFont digit_font(int slot);
static void apply_digits(const ClockState *state);
static void apply_digit(int slot, const ClockDigit *digit);
static void refresh_layout(void);

void aux_clock_init(Layer *parent)
{
    s_compact = false;
    s_tilt_font = fonts_load_custom_font(resource_get_handle(font_style_aux_tilt()));
    s_square_font = fonts_load_custom_font(resource_get_handle(font_style_aux()));

    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        s_digit_text[slot][0] = '\0';
        s_digit_layers[slot] = create_digit_layer(parent, digit_frame(slot), digit_font(slot), colors_clock_digit(slot));
    }

    s_clock_subscription = ag_clock_subscribe(apply_digits);
}

void aux_clock_deinit(void)
{
    s_clock_subscription = ag_clock_unsubscribe(s_clock_subscription);

    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        text_layer_destroy(s_digit_layers[slot]);
        s_digit_layers[slot] = NULL;
        s_digit_text[slot][0] = '\0';
    }

    fonts_unload_custom_font(s_tilt_font);
    s_tilt_font = NULL;
    fonts_unload_custom_font(s_square_font);
    s_square_font = NULL;
}

void aux_clock_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    refresh_layout();
}

static TextLayer *create_digit_layer(Layer *parent, GRect frame, GFont font, GColor color)
{
    TextLayer *layer = text_layer_create(frame);
    text_layer_set_background_color(layer, GColorClear);
    text_layer_set_text_color(layer, color);
    text_layer_set_text_alignment(layer, GTextAlignmentLeft);
    text_layer_set_overflow_mode(layer, GTextOverflowModeFill);
    text_layer_set_font(layer, font);
    layer_add_child(parent, text_layer_get_layer(layer));
    return layer;
}

static GRect digit_frame(int slot)
{
    const bool right = settings_right_wrist_enabled();
    switch (slot)
    {
    case CLOCK_HOUR_DEC:
        return GRect(right ? AUX_HOUR_DEC_RIGHT_X : AUX_HOUR_DEC_X,
                     s_compact ? COMPACT_AUX_HOUR_DEC_Y : AUX_HOUR_DEC_Y,
                     AUX_TILT_WIDTH, AUX_TILT_HEIGHT);
    case CLOCK_HOUR_UNI:
        return GRect(right ? AUX_HOUR_UNI_RIGHT_X : AUX_HOUR_UNI_X,
                     s_compact ? COMPACT_AUX_HOUR_UNI_Y : AUX_HOUR_UNI_Y,
                     AUX_DIGIT_WIDTH,
                     s_compact ? AUX_TILT_HEIGHT : AUX_DIGIT_HEIGHT);
    case CLOCK_MINUTE_DEC:
        return GRect(right ? AUX_MIN_DEC_RIGHT_X : AUX_MIN_DEC_X,
                     s_compact ? COMPACT_AUX_MIN_DEC_Y : AUX_MIN_DEC_Y,
                     AUX_DIGIT_WIDTH, AUX_DIGIT_HEIGHT);
    case CLOCK_MINUTE_UNI:
        return GRect(right ? AUX_MIN_UNI_RIGHT_X : AUX_MIN_UNI_X,
                     s_compact ? COMPACT_AUX_MIN_UNI_Y : AUX_MIN_UNI_Y,
                     AUX_DIGIT_WIDTH, AUX_DIGIT_HEIGHT);
    default:
        return GRectZero;
    }
}

static GFont digit_font(int slot)
{
    if (slot == CLOCK_HOUR_DEC || (s_compact && slot == CLOCK_HOUR_UNI))
    {
        return s_tilt_font;
    }
    return s_square_font;
}

static void refresh_layout(void)
{
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        layer_set_frame(text_layer_get_layer(s_digit_layers[slot]), digit_frame(slot));
        text_layer_set_font(s_digit_layers[slot], digit_font(slot));
    }
}

static void apply_digits(const ClockState *state)
{
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        apply_digit(slot, &state->digits[slot]);
    }
}

static void apply_digit(int slot, const ClockDigit *digit)
{
    s_digit_text[slot][0] = (char)('0' + digit->value);
    s_digit_text[slot][1] = '\0';
    text_layer_set_text(s_digit_layers[slot], s_digit_text[slot]);
    layer_set_hidden(text_layer_get_layer(s_digit_layers[slot]), !digit->visible);
}
