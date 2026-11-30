#include <pebble.h>

#include "../../models/date.h"
#include "../../settings.h"
#include "../colors.h"
#include "../font_style.h"
#include "../layout.h"
#include "date_digits.h"

typedef enum
{
    DATE_MONTH_DEC = 0,
    DATE_MONTH_UNI,
    DATE_DAY_DEC,
    DATE_DAY_UNI,
    DATE_DIGIT_COUNT
} DateDigitId;

static TextLayer *s_digit_layers[DATE_DIGIT_COUNT];
static char s_digit_text[DATE_DIGIT_COUNT][2];
static GFont s_month_font;
static GFont s_tilt_font;
static GFont s_square_font;
static bool s_compact;
static int s_date_subscription = -1;

static TextLayer *create_digit_layer(Layer *parent, GRect frame, GFont font, GColor color);
static GColor digit_color(int slot);
static GRect digit_frame(int slot);
static GFont digit_font(int slot);
static void split_two(const char *text, int *dec, int *uni, bool *dec_visible);
static void apply_date(const DateState *state);
static void apply_pair(int dec_slot, int uni_slot, const char *text);
static void refresh_layout(void);

void date_digits_init(Layer *parent)
{
    s_compact = false;
    s_month_font = fonts_load_custom_font(resource_get_handle(font_style_month()));
    s_tilt_font = fonts_load_custom_font(resource_get_handle(font_style_aux_tilt()));
    s_square_font = fonts_load_custom_font(resource_get_handle(font_style_aux()));

    for (int slot = 0; slot < DATE_DIGIT_COUNT; slot++)
    {
        s_digit_text[slot][0] = '\0';
        s_digit_layers[slot] = create_digit_layer(parent, digit_frame(slot), digit_font(slot), digit_color(slot));
    }

    s_date_subscription = ag_date_subscribe(apply_date);
}

void date_digits_deinit(void)
{
    s_date_subscription = ag_date_unsubscribe(s_date_subscription);

    for (int slot = 0; slot < DATE_DIGIT_COUNT; slot++)
    {
        text_layer_destroy(s_digit_layers[slot]);
        s_digit_layers[slot] = NULL;
        s_digit_text[slot][0] = '\0';
    }

    fonts_unload_custom_font(s_month_font);
    s_month_font = NULL;
    fonts_unload_custom_font(s_tilt_font);
    s_tilt_font = NULL;
    fonts_unload_custom_font(s_square_font);
    s_square_font = NULL;
}

void date_digits_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    refresh_layout();
}

static GColor digit_color(int slot)
{
    switch (slot)
    {
    case DATE_MONTH_DEC:
        return colors_month_digit(0);
    case DATE_MONTH_UNI:
        return colors_month_digit(1);
    default:
        return colors_get(COLOR_DAY_DIGITS);
    }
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
    case DATE_MONTH_DEC:
        return GRect(right ? DATE_MONTH_RIGHT_X : DATE_MONTH_X, DATE_MONTH_DEC_Y, DATE_MONTH_WIDTH, DATE_MONTH_HEIGHT);
    case DATE_MONTH_UNI:
        return GRect(right ? DATE_MONTH_RIGHT_X : DATE_MONTH_X, DATE_MONTH_UNI_Y, DATE_MONTH_WIDTH, DATE_MONTH_HEIGHT);
    case DATE_DAY_DEC:
        return GRect(right ? DATE_DAY_RIGHT_X : DATE_DAY_X,
                     s_compact ? COMPACT_DAY_DEC_Y : DATE_DAY_DEC_Y,
                     AUX_TILT_WIDTH, AUX_TILT_HEIGHT);
    case DATE_DAY_UNI:
        return GRect(right ? DATE_DAY_RIGHT_X : DATE_DAY_X,
                     s_compact ? COMPACT_DAY_UNI_Y : DATE_DAY_UNI_Y,
                     AUX_DIGIT_WIDTH,
                     s_compact ? AUX_TILT_HEIGHT : AUX_DIGIT_HEIGHT);
    default:
        return GRectZero;
    }
}

static GFont digit_font(int slot)
{
    switch (slot)
    {
    case DATE_MONTH_DEC:
    case DATE_MONTH_UNI:
        return s_month_font;
    case DATE_DAY_DEC:
        return s_tilt_font;
    case DATE_DAY_UNI:
        return s_compact ? s_tilt_font : s_square_font;
    default:
        return s_month_font;
    }
}

static void refresh_layout(void)
{
    for (int slot = 0; slot < DATE_DIGIT_COUNT; slot++)
    {
        layer_set_frame(text_layer_get_layer(s_digit_layers[slot]), digit_frame(slot));
        text_layer_set_font(s_digit_layers[slot], digit_font(slot));
    }
}

static void split_two(const char *text, int *dec, int *uni, bool *dec_visible)
{
    if (text[0] == '\0')
    {
        *dec = 0;
        *uni = 0;
        *dec_visible = false;
        return;
    }
    if (text[1] == '\0')
    {
        *dec = 0;
        *uni = text[0] - '0';
        *dec_visible = false;
        return;
    }

    *dec = text[0] - '0';
    *uni = text[1] - '0';
    *dec_visible = true;
}

static void apply_pair(int dec_slot, int uni_slot, const char *text)
{
    int dec = 0;
    int uni = 0;
    bool dec_visible = false;
    split_two(text, &dec, &uni, &dec_visible);

    s_digit_text[dec_slot][0] = (char)('0' + dec);
    s_digit_text[dec_slot][1] = '\0';
    s_digit_text[uni_slot][0] = (char)('0' + uni);
    s_digit_text[uni_slot][1] = '\0';
    text_layer_set_text(s_digit_layers[dec_slot], s_digit_text[dec_slot]);
    text_layer_set_text(s_digit_layers[uni_slot], s_digit_text[uni_slot]);
    layer_set_hidden(text_layer_get_layer(s_digit_layers[dec_slot]), !dec_visible);
}

static void apply_date(const DateState *state)
{
    apply_pair(DATE_MONTH_DEC, DATE_MONTH_UNI, state->month);
    apply_pair(DATE_DAY_DEC, DATE_DAY_UNI, state->day);
}
