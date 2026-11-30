#include <pebble.h>

#include "../../models/clock.h"
#include "../../settings.h"
#include "../colors.h"
#include "../font_style.h"
#include "../layout.h"
#include "big_clock.h"

typedef struct
{
    GBitmap *bitmap;
    int digit;
    bool loaded;
} DigitBitmapSlot;

static DigitBitmapSlot s_slots[CLOCK_DIGIT_COUNT];
static BitmapLayer *s_digit_layers[CLOCK_DIGIT_COUNT];
static TextLayer *s_text_layers[CLOCK_DIGIT_COUNT];
static char s_text[CLOCK_DIGIT_COUNT][2];
static bool s_visible[CLOCK_DIGIT_COUNT];
static bool s_compact;
static GFont s_small_font;
static Layer *s_shifting_parent;
static Layer *s_fixed_parent;
static int s_clock_subscription = -1;

static BitmapLayer *create_digit_layer(Layer *parent, GRect frame);
static TextLayer *create_text_layer(Layer *parent, GRect frame, GColor color);
static bool hour_slot(int slot);
static bool small_slot(int slot);
static GRect digit_frame(int slot);
static void apply_visibility(int slot);
static void attach_hours(void);
static void apply_digits(const ClockState *state);
static void apply_digit(int slot, const ClockDigit *digit);
static bool digit_bitmap_matches(int slot, int digit);
static GBitmap *digit_bitmap_load(int slot, int digit);
static bool slot_in_range(int slot);
static uint32_t digit_resource(int digit);
static void gbitmap_set_ink_color(GBitmap *bitmap, GColor ink);

void big_clock_init(Layer *shifting, Layer *fixed)
{
    s_compact = false;
    s_shifting_parent = shifting;
    s_fixed_parent = fixed;
    s_small_font = fonts_load_custom_font(resource_get_handle(font_style_aux()));
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        s_visible[slot] = false;
        s_text[slot][0] = '\0';
        s_digit_layers[slot] = create_digit_layer(shifting, digit_frame(slot));
        s_text_layers[slot] = create_text_layer(shifting, digit_frame(slot), colors_clock_digit(slot));
    }

    s_clock_subscription = ag_clock_subscribe(apply_digits);
}

void big_clock_deinit(void)
{
    s_clock_subscription = ag_clock_unsubscribe(s_clock_subscription);

    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        bitmap_layer_destroy(s_digit_layers[slot]);
        s_digit_layers[slot] = NULL;
        if (s_slots[slot].bitmap)
        {
            gbitmap_destroy(s_slots[slot].bitmap);
        }
        s_slots[slot] = (DigitBitmapSlot){0};
    }
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        text_layer_destroy(s_text_layers[slot]);
        s_text_layers[slot] = NULL;
    }
    fonts_unload_custom_font(s_small_font);
    s_small_font = NULL;
}

void big_clock_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    attach_hours();
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        layer_set_frame(bitmap_layer_get_layer(s_digit_layers[slot]), digit_frame(slot));
        layer_set_frame(text_layer_get_layer(s_text_layers[slot]), digit_frame(slot));
        apply_visibility(slot);
    }
}

static BitmapLayer *create_digit_layer(Layer *parent, GRect frame)
{
    BitmapLayer *layer = bitmap_layer_create(frame);
    bitmap_layer_set_compositing_mode(layer, GCompOpSet);
    bitmap_layer_set_background_color(layer, GColorClear);
    bitmap_layer_set_alignment(layer, GAlignTopLeft);
    layer_add_child(parent, bitmap_layer_get_layer(layer));
    return layer;
}

static TextLayer *create_text_layer(Layer *parent, GRect frame, GColor color)
{
    TextLayer *layer = text_layer_create(frame);
    text_layer_set_background_color(layer, GColorClear);
    text_layer_set_text_color(layer, color);
    text_layer_set_text_alignment(layer, GTextAlignmentLeft);
    text_layer_set_overflow_mode(layer, GTextOverflowModeFill);
    text_layer_set_font(layer, s_small_font);
    layer_set_hidden(text_layer_get_layer(layer), true);
    layer_add_child(parent, text_layer_get_layer(layer));
    return layer;
}

static bool hour_slot(int slot)
{
    return slot == CLOCK_HOUR_DEC || slot == CLOCK_HOUR_UNI;
}

static bool hours_kept_large(void)
{
    return settings_pin_popup_large() == PIN_POPUP_LARGE_HOURS;
}

static void attach_hours(void)
{
    Layer *parent = (s_compact && hours_kept_large()) ? s_fixed_parent : s_shifting_parent;
    for (int slot = CLOCK_HOUR_DEC; slot <= CLOCK_HOUR_UNI; slot++)
    {
        Layer *layer = bitmap_layer_get_layer(s_digit_layers[slot]);
        layer_remove_from_parent(layer);
        layer_add_child(parent, layer);
    }
}

static bool small_slot(int slot)
{
    if (!s_compact)
    {
        return false;
    }
    return hours_kept_large() ? !hour_slot(slot) : hour_slot(slot);
}

static GRect digit_frame(int slot)
{
    const bool right = settings_right_wrist_enabled();
    switch (slot)
    {
    case CLOCK_HOUR_DEC:
        if (small_slot(CLOCK_HOUR_DEC))
        {
            return GRect(right ? COMPACT_HOUR_DEC_RIGHT_X : COMPACT_HOUR_DEC_X,
                         COMPACT_HOUR_Y, AUX_DIGIT_WIDTH, AUX_DIGIT_HEIGHT);
        }
        return GRect(right ? CLOCK_HOUR_DEC_RIGHT_X : CLOCK_HOUR_DEC_X, CLOCK_HOUR_DEC_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    case CLOCK_HOUR_UNI:
        if (small_slot(CLOCK_HOUR_UNI))
        {
            return GRect(right ? COMPACT_HOUR_UNI_RIGHT_X : COMPACT_HOUR_UNI_X,
                         COMPACT_HOUR_Y, AUX_DIGIT_WIDTH, AUX_DIGIT_HEIGHT);
        }
        return GRect(right ? CLOCK_HOUR_UNI_RIGHT_X : CLOCK_HOUR_UNI_X, CLOCK_HOUR_UNI_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    case CLOCK_MINUTE_DEC:
        if (small_slot(CLOCK_MINUTE_DEC))
        {
            return GRect(right ? COMPACT_HOUR_DEC_RIGHT_X : COMPACT_HOUR_DEC_X,
                         COMPACT_MINUTE_Y, AUX_DIGIT_WIDTH, AUX_DIGIT_HEIGHT);
        }
        return GRect(right ? CLOCK_MIN_DEC_RIGHT_X : CLOCK_MIN_DEC_X, CLOCK_MIN_DEC_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    case CLOCK_MINUTE_UNI:
        if (small_slot(CLOCK_MINUTE_UNI))
        {
            return GRect(right ? COMPACT_HOUR_UNI_RIGHT_X : COMPACT_HOUR_UNI_X,
                         COMPACT_MINUTE_Y, AUX_DIGIT_WIDTH, AUX_DIGIT_HEIGHT);
        }
        return GRect(right ? CLOCK_MIN_UNI_RIGHT_X : CLOCK_MIN_UNI_X, CLOCK_MIN_UNI_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    default:
        return GRectZero;
    }
}

static void apply_digits(const ClockState *state)
{
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        apply_digit(slot, &state->digits[slot]);
    }
}

static void apply_visibility(int slot)
{
    const bool small = small_slot(slot);
    layer_set_hidden(bitmap_layer_get_layer(s_digit_layers[slot]), small || !s_visible[slot]);
    layer_set_hidden(text_layer_get_layer(s_text_layers[slot]), !small || !s_visible[slot]);
}

static void apply_digit(int slot, const ClockDigit *digit)
{
    s_visible[slot] = digit->visible;
    s_text[slot][0] = (char)('0' + digit->value);
    s_text[slot][1] = '\0';
    text_layer_set_text(s_text_layers[slot], s_text[slot]);
    apply_visibility(slot);
    if (!digit_bitmap_matches(slot, digit->value) && digit->visible)
    {
        bitmap_layer_set_bitmap(s_digit_layers[slot], digit_bitmap_load(slot, digit->value));
    }
}

static bool digit_bitmap_matches(int slot, int digit)
{
    if (!slot_in_range(slot))
    {
        return false;
    }

    const DigitBitmapSlot *state = &s_slots[slot];
    return state->loaded && state->bitmap && state->digit == digit;
}

static GBitmap *digit_bitmap_load(int slot, int digit)
{
    if (!slot_in_range(slot))
    {
        return NULL;
    }

    DigitBitmapSlot *state = &s_slots[slot];
    if (state->loaded && state->bitmap && state->digit == digit)
    {
        return state->bitmap;
    }

    if (state->bitmap)
    {
        gbitmap_destroy(state->bitmap);
        state->bitmap = NULL;
    }

    uint32_t resource = digit_resource(digit);
    if (resource == 0)
    {
        state->loaded = false;
        return NULL;
    }

    state->bitmap = gbitmap_create_with_resource(resource);
    gbitmap_set_ink_color(state->bitmap, colors_clock_digit(slot));
    state->digit = digit;
    state->loaded = state->bitmap != NULL;
    return state->bitmap;
}

static bool slot_in_range(int slot)
{
    return slot >= 0 && slot < CLOCK_DIGIT_COUNT;
}

static uint32_t digit_resource(int digit)
{
    if (digit < 0 || digit > 9)
    {
        return 0;
    }
    return font_style_clock_digit(digit);
}

static void gbitmap_set_ink_color(GBitmap *bitmap, GColor ink)
{
    if (!bitmap)
    {
        return;
    }

    GColor *palette = gbitmap_get_palette(bitmap);
    if (!palette)
    {
        return;
    }

    size_t palette_size = 0;
    switch (gbitmap_get_format(bitmap))
    {
    case GBitmapFormat1BitPalette:
        palette_size = 2;
        break;
    case GBitmapFormat2BitPalette:
        palette_size = 4;
        break;
    case GBitmapFormat4BitPalette:
        palette_size = 16;
        break;
    default:
        return;
    }

    for (size_t i = 0; i < palette_size; i++)
    {
        if (palette[i].a != 0)
        {
            palette[i] = ink;
        }
    }
}
