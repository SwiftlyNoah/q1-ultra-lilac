/* Just enough of the firmware's RGB matrix for lilac_ripple.c, lilac_scenes.c and lilac_burst.c to run on the Mac. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#define ENABLE_RGB_EFFECT_LILAC_RIPPLE
#define RGB_MATRIX_LED_COUNT 82
#define LED_HITS_TO_REMEMBER 8
#define LILAC_RIPPLE_KNOB_LED 14
#define LILAC_RIPPLE_WORD_LEDS {65, 39, 46, 51}
enum {
    RGB_EFFECT_LILAC_RIPPLE = 25, RGB_EFFECT_LILAC_RINGS, RGB_EFFECT_LILAC_GLOW, RGB_EFFECT_LILAC_DRIFT,
    RGB_EFFECT_LILAC_CANDLE, RGB_EFFECT_LILAC_EMBER, RGB_EFFECT_LILAC_SUNRISE, RGB_EFFECT_LILAC_SUNSET,
    RGB_EFFECT_LILAC_RAIN, RGB_EFFECT_LILAC_AURORA, RGB_EFFECT_LILAC_BURST,
};
typedef struct { uint8_t h, s, v; } HSV;
typedef struct { uint8_t r, g, b; } RGB;
typedef struct { uint8_t x, y; } led_point_t;
typedef struct { uint8_t iter; bool init; uint8_t flags; uint8_t region; } effect_params_t;
typedef struct { uint8_t enable, mode; HSV hsv; uint8_t speed; } rgb_config_t;
typedef struct { uint8_t count; uint8_t x[8], y[8], index[8]; uint16_t tick[8]; } last_hit_t;
typedef struct { led_point_t point[82]; } led_config_t;
extern rgb_config_t rgb_matrix_config;
extern led_config_t g_led_config;
extern last_hit_t g_last_hit_tracker;
extern uint32_t g_rgb_timer;
#define RGB_MATRIX_USE_LIMITS(min, max) uint8_t min = 0, max = 82
#define RGB_MATRIX_TEST_LED_FLAGS()
void zmk_rgb_matrix_set_color(int index, uint8_t r, uint8_t g, uint8_t b);
uint8_t zmk_rgb_matrix_map_row_column_to_led(uint8_t row, uint8_t col, uint8_t *led);
RGB rgb_matrix_hsv_to_rgb(HSV hsv);
static inline uint8_t scale8(uint8_t i, uint8_t s) { return (uint16_t)i * s >> 8; }
static inline bool zmk_rgb_matrix_check_finished_leds(uint8_t i) { return i < 82; }
