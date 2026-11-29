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

Layer *layout_parent_layer(void);
