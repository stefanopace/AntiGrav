#include <pebble.h>

#include "../../models/clock.h"
#include "../../settings.h"
#include "../layout.h"
#include "big_clock.h"

static const uint32_t s_digit_resources[10] = {
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_0,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_1,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_2,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_3,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_4,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_5,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_6,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_7,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_8,
    RESOURCE_ID_CLOCK_DIGIT_SQUARE_9,
};

typedef struct
{
    GBitmap *bitmap;
    int digit;
    bool loaded;
} DigitBitmapSlot;

static DigitBitmapSlot s_slots[CLOCK_DIGIT_COUNT];
static BitmapLayer *s_digit_layers[CLOCK_DIGIT_COUNT];
static int s_clock_subscription = -1;

static BitmapLayer *create_digit_layer(Layer *parent, GRect frame);
static GRect digit_frame(int slot);
static void apply_digits(const ClockState *state);
static void apply_digit(int slot, const ClockDigit *digit);
static bool digit_bitmap_matches(int slot, int digit);
static GBitmap *digit_bitmap_load(int slot, int digit);
static bool slot_in_range(int slot);
static uint32_t digit_resource(int digit);
static void gbitmap_set_ink_color(GBitmap *bitmap, GColor ink);

void big_clock_init(Layer *parent)
{
    for (int slot = 0; slot < CLOCK_DIGIT_COUNT; slot++)
    {
        s_digit_layers[slot] = create_digit_layer(parent, digit_frame(slot));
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

static GRect digit_frame(int slot)
{
    const bool right = settings_right_wrist_enabled();
    switch (slot)
    {
    case CLOCK_HOUR_DEC:
        return right ? GRect(CLOCK_HOUR_DEC_RIGHT_X, CLOCK_HOUR_DEC_RIGHT_Y, DIGIT_WIDTH, DIGIT_HEIGHT)
                     : GRect(CLOCK_HOUR_DEC_X, CLOCK_HOUR_DEC_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    case CLOCK_HOUR_UNI:
        return right ? GRect(CLOCK_HOUR_UNI_RIGHT_X, CLOCK_HOUR_UNI_RIGHT_Y, DIGIT_WIDTH, DIGIT_HEIGHT)
                     : GRect(CLOCK_HOUR_UNI_X, CLOCK_HOUR_UNI_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    case CLOCK_MINUTE_DEC:
        return right ? GRect(CLOCK_MIN_DEC_RIGHT_X, CLOCK_MIN_DEC_RIGHT_Y, DIGIT_WIDTH, DIGIT_HEIGHT)
                     : GRect(CLOCK_MIN_DEC_X, CLOCK_MIN_DEC_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
    case CLOCK_MINUTE_UNI:
        return right ? GRect(CLOCK_MIN_UNI_RIGHT_X, CLOCK_MIN_UNI_RIGHT_Y, DIGIT_WIDTH, DIGIT_HEIGHT)
                     : GRect(CLOCK_MIN_UNI_X, CLOCK_MIN_UNI_Y, DIGIT_WIDTH, DIGIT_HEIGHT);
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

static void apply_digit(int slot, const ClockDigit *digit)
{
    Layer *layer = bitmap_layer_get_layer(s_digit_layers[slot]);

    layer_set_hidden(layer, !digit->visible);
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
    gbitmap_set_ink_color(state->bitmap, GColorWhite);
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
    return s_digit_resources[digit];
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
