#pragma once

#include <pebble.h>

/* Frames for the large clock. RIGHT_X is the right-wrist horizontal position.
   Y is shared by both wrists. */
#define DIGIT_WIDTH 57
#define DIGIT_HEIGHT 98
#define CLOCK_HOUR_DEC_X 11
#define CLOCK_HOUR_DEC_Y 11
#define CLOCK_HOUR_UNI_X 79
#define CLOCK_HOUR_UNI_Y 11
#define CLOCK_MIN_DEC_X 11
#define CLOCK_MIN_DEC_Y 120
#define CLOCK_MIN_UNI_X 79
#define CLOCK_MIN_UNI_Y 120
#define CLOCK_HOUR_DEC_RIGHT_X 64
#define CLOCK_HOUR_UNI_RIGHT_X 132
#define CLOCK_MIN_DEC_RIGHT_X 64
#define CLOCK_MIN_UNI_RIGHT_X 132

/* Auxiliary clock, stacked as hour tens, hour units, minute tens, minute units.
   Hour tens use the tilt font. RIGHT_X is the right-wrist horizontal position. */
#define AUX_TILT_WIDTH 22
#define AUX_TILT_HEIGHT 14
#define AUX_DIGIT_WIDTH 22
#define AUX_DIGIT_HEIGHT 36
#define AUX_HOUR_DEC_X 167
#define AUX_HOUR_DEC_Y 11
#define AUX_HOUR_UNI_X 167
#define AUX_HOUR_UNI_Y 29
#define AUX_MIN_DEC_X 167
#define AUX_MIN_DEC_Y 76
#define AUX_MIN_UNI_X 167
#define AUX_MIN_UNI_Y 116
#define AUX_HOUR_DEC_RIGHT_X 11
#define AUX_HOUR_UNI_RIGHT_X 11
#define AUX_MIN_DEC_RIGHT_X 11
#define AUX_MIN_UNI_RIGHT_X 11

/* Day name, one layer per letter. The first letter shares the auxiliary
   minute-tens Y. The next letters leave DAY_LETTER_GAP pixels of space.
   RIGHT_X is the right-wrist horizontal position. */
#define DAY_LETTER_WIDTH 16
#define DAY_LETTER_HEIGHT 22
#define DAY_LETTER_GAP 5
#define DAY_X 147
#define DAY_RIGHT_X 37
#define DAY_LETTER_0_Y AUX_MIN_DEC_Y
#define DAY_LETTER_1_Y (DAY_LETTER_0_Y + DAY_LETTER_HEIGHT + DAY_LETTER_GAP)
#define DAY_LETTER_2_Y (DAY_LETTER_1_Y + DAY_LETTER_HEIGHT + DAY_LETTER_GAP)

/* Numeric date under the day name and the auxiliary clock.
   Month digits share the day-name X. Day digits share the auxiliary X.
   RIGHT_X follows those columns. Y is shared by both wrists. */
#define DATE_MONTH_WIDTH 16
#define DATE_MONTH_HEIGHT 25
#define DATE_DIGIT_GAP 4
#define DATE_ROW_Y 163
#define DATE_MONTH_X DAY_X
#define DATE_MONTH_RIGHT_X DAY_RIGHT_X
#define DATE_MONTH_DEC_Y DATE_ROW_Y
#define DATE_MONTH_UNI_Y (DATE_MONTH_DEC_Y + DATE_MONTH_HEIGHT + DATE_DIGIT_GAP)
#define DATE_DAY_X AUX_HOUR_DEC_X
#define DATE_DAY_RIGHT_X AUX_HOUR_DEC_RIGHT_X
#define DATE_DAY_DEC_Y DATE_ROW_Y
#define DATE_DAY_UNI_Y (DATE_DAY_DEC_Y + AUX_TILT_HEIGHT + DATE_DIGIT_GAP)

/* Left bar. The box runs from (X, Y) to (X + WIDTH, Y + HEIGHT).
   RIGHT_X is the right-wrist horizontal position. Y is shared. */
#define LEFT_BAR_X 147
#define LEFT_BAR_Y 31
#define LEFT_BAR_WIDTH 6
#define LEFT_BAR_HEIGHT 34
#define LEFT_BAR_RIGHT_X 37

/* Right bar. Same box as the left bar, one gap further right. */
#define BAR_GAP 4
#define RIGHT_BAR_X (LEFT_BAR_X + LEFT_BAR_WIDTH + BAR_GAP)
#define RIGHT_BAR_Y LEFT_BAR_Y
#define RIGHT_BAR_WIDTH LEFT_BAR_WIDTH
#define RIGHT_BAR_HEIGHT LEFT_BAR_HEIGHT
#define RIGHT_BAR_RIGHT_X (LEFT_BAR_RIGHT_X + LEFT_BAR_WIDTH + BAR_GAP)

/* Status box. A square with four segment squares, clockwise from the top right.
   Segment positions are offsets inside the box. RIGHT_X is the right-wrist position. */
#define STATUS_BOX_X 147
#define STATUS_BOX_Y 11
#define STATUS_BOX_WIDTH 16
#define STATUS_BOX_HEIGHT 16
#define STATUS_BOX_RIGHT_X 37
#define STATUS_BOX_SEG_SIZE 5
#define STATUS_BOX_SEG_TR_X 9
#define STATUS_BOX_SEG_TR_Y 2
#define STATUS_BOX_SEG_BR_X 9
#define STATUS_BOX_SEG_BR_Y 9
#define STATUS_BOX_SEG_BL_X 2
#define STATUS_BOX_SEG_BL_Y 9
#define STATUS_BOX_SEG_TL_X 2
#define STATUS_BOX_SEG_TL_Y 2

/* Compact layout while a timeline pin covers the bottom.
   These are positions in the shifting layer. With the 53px banner drawn in
   the mockup, the scroll places them on that drawing. */
#define COMPACT_HOUR_Y 68
#define COMPACT_HOUR_DEC_X 87
#define COMPACT_HOUR_UNI_X 114
#define COMPACT_HOUR_DEC_RIGHT_X 64
#define COMPACT_HOUR_UNI_RIGHT_X 91

#define COMPACT_AUX_HOUR_DEC_Y 68
#define COMPACT_AUX_HOUR_UNI_Y 85
#define COMPACT_AUX_MIN_DEC_Y 105
#define COMPACT_AUX_MIN_UNI_Y 144
#define COMPACT_DAY_DEC_Y 186
#define COMPACT_DAY_UNI_Y 203

#define COMPACT_DAY_LETTER_0_Y 68
#define COMPACT_DAY_LETTER_1_Y 95
#define COMPACT_DAY_LETTER_2_Y 122

#define COMPACT_STATUS_X 11
#define COMPACT_STATUS_Y 87
#define COMPACT_STATUS_RIGHT_X 152
#define COMPACT_LEFT_BAR_X 32
#define COMPACT_LEFT_BAR_Y 69
#define COMPACT_LEFT_BAR_RIGHT_X 173
#define COMPACT_RIGHT_BAR_X 42
#define COMPACT_RIGHT_BAR_Y 69
#define COMPACT_RIGHT_BAR_RIGHT_X 183

/* Minutes kept small sit in the minutes row with the same inset the small
   hours have in the hours row, plus COMPACT_LOW_DROP. Complications follow. */
#define COMPACT_ROW_DELTA (CLOCK_MIN_DEC_Y - CLOCK_HOUR_DEC_Y)
#define COMPACT_LOW_DROP 4
#define COMPACT_MINUTE_Y (COMPACT_HOUR_Y + COMPACT_ROW_DELTA + COMPACT_LOW_DROP)
#define COMPACT_STATUS_LOW_Y (COMPACT_STATUS_Y + COMPACT_ROW_DELTA + COMPACT_LOW_DROP)
#define COMPACT_BAR_LOW_Y (COMPACT_LEFT_BAR_Y + COMPACT_ROW_DELTA + COMPACT_LOW_DROP)

Layer *layout_parent_layer(void);
