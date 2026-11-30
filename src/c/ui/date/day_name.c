#include <pebble.h>

#include "../../models/date.h"
#include "../../settings.h"
#include "../colors.h"
#include "../font_style.h"
#include "../layout.h"
#include "day_name.h"

#define DAY_LETTER_COUNT 3

static TextLayer *s_letter_layers[DAY_LETTER_COUNT];
static char s_letter_text[DAY_LETTER_COUNT][3];
static GFont s_font;
static bool s_compact;
static int s_date_subscription = -1;

static TextLayer *create_letter_layer(Layer *parent, GRect frame, int index);
static GRect letter_frame(int index);
static const char *day_abbr(SettingsLanguage language, int wday);
static void apply_day(const DateState *state);

void day_name_init(Layer *parent)
{
    s_compact = false;
    s_font = fonts_load_custom_font(resource_get_handle(font_style_day()));

    for (int index = 0; index < DAY_LETTER_COUNT; index++)
    {
        s_letter_text[index][0] = '\0';
        s_letter_layers[index] = create_letter_layer(parent, letter_frame(index), index);
    }

    s_date_subscription = ag_date_subscribe(apply_day);
}

void day_name_deinit(void)
{
    s_date_subscription = ag_date_unsubscribe(s_date_subscription);

    for (int index = 0; index < DAY_LETTER_COUNT; index++)
    {
        text_layer_destroy(s_letter_layers[index]);
        s_letter_layers[index] = NULL;
        s_letter_text[index][0] = '\0';
    }

    fonts_unload_custom_font(s_font);
    s_font = NULL;
}

void day_name_set_compact(bool compact)
{
    if (s_compact == compact)
    {
        return;
    }
    s_compact = compact;
    for (int index = 0; index < DAY_LETTER_COUNT; index++)
    {
        layer_set_frame(text_layer_get_layer(s_letter_layers[index]), letter_frame(index));
    }
}

static TextLayer *create_letter_layer(Layer *parent, GRect frame, int index)
{
    TextLayer *layer = text_layer_create(frame);
    text_layer_set_background_color(layer, GColorClear);
    text_layer_set_text_color(layer, colors_day_letter(index));
    text_layer_set_text_alignment(layer, GTextAlignmentLeft);
    text_layer_set_overflow_mode(layer, GTextOverflowModeFill);
    text_layer_set_font(layer, s_font);
    layer_add_child(parent, text_layer_get_layer(layer));
    return layer;
}

static int letter_y(int index)
{
    if (s_compact)
    {
        switch (index)
        {
        case 0:
            return COMPACT_DAY_LETTER_0_Y;
        case 1:
            return COMPACT_DAY_LETTER_1_Y;
        case 2:
            return COMPACT_DAY_LETTER_2_Y;
        default:
            return COMPACT_DAY_LETTER_0_Y;
        }
    }
    switch (index)
    {
    case 0:
        return DAY_LETTER_0_Y;
    case 1:
        return DAY_LETTER_1_Y;
    case 2:
        return DAY_LETTER_2_Y;
    default:
        return DAY_LETTER_0_Y;
    }
}

static GRect letter_frame(int index)
{
    const bool right = settings_right_wrist_enabled();
    return GRect(right ? DAY_RIGHT_X : DAY_X,
                 letter_y(index),
                 DAY_LETTER_WIDTH,
                 DAY_LETTER_HEIGHT);
}

static const char *day_abbr(SettingsLanguage language, int wday)
{
    static const char *const names[][7] = {
        [IT] = {"DOM", "LUN", "MAR", "MER", "GIO", "VEN", "SAB"},
        [EN] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"},
        [ES] = {"DOM", "LUN", "MAR", "MIE", "JUE", "VIE", "SAB"},
        [FR] = {"DIM", "LUN", "MAR", "MER", "JEU", "VEN", "SAM"},
        [PT] = {"DOM", "SEG", "TER", "QUA", "QUI", "SEX", "SAB"},
        [ID] = {"MIN", "SEN", "SEL", "RAB", "KAM", "JUM", "SAB"},
        [DE] = {"SON", "MON", "DIE", "MIT", "DON", "FRE", "SAM"},
        [NL] = {"ZON", "MAA", "DIN", "WOE", "DON", "VRI", "ZAT"},
        [SV] = {"SÖN", "MÅN", "TIS", "ONS", "TOR", "FRE", "LÖR"},
        [NB] = {"SØN", "MAN", "TIR", "ONS", "TOR", "FRE", "LØR"},
        [TL] = {"LIN", "LUN", "MAR", "MIY", "HUW", "BIY", "SAB"},
        [DA] = {"SØN", "MAN", "TIR", "ONS", "TOR", "FRE", "LØR"},
    };

    if (wday < 0 || wday > 6)
    {
        return "???";
    }
    if ((unsigned)language >= (sizeof(names) / sizeof(names[0])) || names[language][0] == NULL)
    {
        language = EN;
    }
    return names[language][wday];
}

static const char *letter_at(const char *text, int index)
{
    const char *cursor = text;
    for (int i = 0; i < index && *cursor != '\0'; i++)
    {
        cursor += ((*(const unsigned char *)cursor) & 0xE0) == 0xC0 ? 2 : 1;
    }
    return cursor;
}

static void copy_letter(char *dest, const char *text, int index)
{
    const char *letter = letter_at(text, index);
    if (((*(const unsigned char *)letter) & 0xE0) == 0xC0)
    {
        dest[0] = letter[0];
        dest[1] = letter[1];
        dest[2] = '\0';
        return;
    }
    dest[0] = *letter;
    dest[1] = '\0';
}

static void apply_day(const DateState *state)
{
    const char *abbr = day_abbr(settings_language(), state->weekday);
    for (int index = 0; index < DAY_LETTER_COUNT; index++)
    {
        copy_letter(s_letter_text[index], abbr, index);
        text_layer_set_text(s_letter_layers[index], s_letter_text[index]);
    }
}
