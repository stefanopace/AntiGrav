#pragma once

#include <pebble.h>

/* 0 is Digital (square) and 4 is Organic (circle). */
uint32_t font_style_aux(void);
uint32_t font_style_aux_tilt(void);
uint32_t font_style_month(void);
uint32_t font_style_day(void);
uint32_t font_style_clock_digit(int digit);
