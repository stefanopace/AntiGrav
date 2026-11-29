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

Layer *layout_parent_layer(void);
