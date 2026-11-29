#pragma once

#include <pebble.h>

/* Placeholder frames for the large clock. Replace from the design.
   The RIGHT set is used when right-wrist mode is on. */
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
#define CLOCK_HOUR_DEC_RIGHT_Y 11
#define CLOCK_HOUR_UNI_RIGHT_X 132
#define CLOCK_HOUR_UNI_RIGHT_Y 11
#define CLOCK_MIN_DEC_RIGHT_X 64
#define CLOCK_MIN_DEC_RIGHT_Y 120
#define CLOCK_MIN_UNI_RIGHT_X 132
#define CLOCK_MIN_UNI_RIGHT_Y 120

Layer *layout_parent_layer(void);
