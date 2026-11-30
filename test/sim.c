/* Runs Lilac Ripple (25) and Lilac Rings (26) on the Mac: the rest color, a press,
 * the fade back, and the "noah" spectrum wave. `make -C test` or see run.sh. */
#include <stdio.h>
#include <stdlib.h>
#include "rgb_matrix.h"
#include "points.h"

rgb_config_t rgb_matrix_config;
led_config_t g_led_config;
last_hit_t g_last_hit_tracker;
uint32_t g_rgb_timer;
static RGB frame[82];
static uint32_t now_ms;
uint32_t k_uptime_get_32(void) { return now_ms; }
void zmk_rgb_matrix_set_color(int i, uint8_t r, uint8_t g, uint8_t b) { frame[i] = (RGB){r, g, b}; }
/* The test presses LEDs directly: "row" is the LED index. */
uint8_t zmk_rgb_matrix_map_row_column_to_led(uint8_t row, uint8_t col, uint8_t *led) { led[0] = row; return 1; }
RGB rgb_matrix_hsv_to_rgb(HSV hsv) { /* QMK's hsv_to_rgb */
    RGB rgb; uint8_t region, rem, p, q, t; uint16_t h = hsv.h, s = hsv.s, v = hsv.v;
    if (s == 0) return (RGB){v, v, v};
    region = h * 6 / 255; rem = (h * 2 - region * 85) * 3;
    p = (v * (255 - s)) >> 8; q = (v * (255 - ((s * rem) >> 8))) >> 8; t = (v * (255 - ((s * (255 - rem)) >> 8))) >> 8;
    switch (region) { case 6: case 0: rgb = (RGB){v, t, p}; break; case 1: rgb = (RGB){q, v, p}; break;
    case 2: rgb = (RGB){p, v, t}; break; case 3: rgb = (RGB){p, q, v}; break; case 4: rgb = (RGB){t, p, v}; break;
    default: rgb = (RGB){v, p, q}; }
    return rgb;
}
bool lilac_ripple(effect_params_t *); bool lilac_rings(effect_params_t *);
void lilac_ripple_process(uint8_t row, uint8_t col, bool pressed);

static void press(uint8_t led) {
    lilac_ripple_process(led, 0, true);
    uint8_t n = g_last_hit_tracker.count < 8 ? g_last_hit_tracker.count++ : 7;
    g_last_hit_tracker.x[n] = test_points[led].x; g_last_hit_tracker.y[n] = test_points[led].y;
    g_last_hit_tracker.index[n] = led; g_last_hit_tracker.tick[n] = 0;
}
static void advance(uint32_t ms) {
    for (uint8_t j = 0; j < g_last_hit_tracker.count; j++) g_last_hit_tracker.tick[j] += ms;
    now_ms += ms; g_rgb_timer = now_ms;
}
static void render(bool rings) { effect_params_t p = {0}; if (rings) lilac_rings(&p); else lilac_ripple(&p); }
static int failures;
static void expect(int ok, const char *what) { printf("%s %s\n", ok ? "ok  " : "FAIL", what); failures += !ok; }
static int same(RGB a, RGB b) { return a.r == b.r && a.g == b.g && a.b == b.b; }

int main(void) {
    for (int i = 0; i < 82; i++) g_led_config.point[i] = test_points[i];
    rgb_matrix_config.hsv = (HSV){183, 255, 132};
    rgb_matrix_config.speed = 127;
    const uint8_t F = 49; /* F on the home row */
    for (int rings = 0; rings < 2; rings++) {
        rgb_matrix_config.mode = rings ? 26 : 25;
        g_last_hit_tracker.count = 0; now_ms = 1000; g_rgb_timer = now_ms;
        printf("%s, hue 183 sat 255 brightness 132\n", rings ? "Lilac Rings (26)" : "Lilac Ripple (25)");
        render(rings); RGB rest = frame[30];
        printf("     rest (%d, %d, %d)\n", rest.r, rest.g, rest.b);
        expect(rings ? (rest.r == 0 && rest.g == 0 && rest.b == 0) : (rest.b > 90 && rest.g < 10 && rest.r < rest.b / 2),
               rings ? "dark at rest" : "deep purple at rest, no green");
        press(F); advance(20); render(rings);
        printf("     F at 20 ms (%d, %d, %d)\n", frame[F].r, frame[F].g, frame[F].b);
        expect(frame[F].g > 60 && frame[F].r + frame[F].g + frame[F].b > rest.r + rest.g + rest.b,
               "pressed key flashes bright (near white at the spike's peak, as on the site)");
        advance(180); render(rings);
        printf("     F held, at 200 ms (%d, %d, %d)\n", frame[F].r, frame[F].g, frame[F].b);
        expect(frame[F].b >= frame[F].r && frame[F].b > frame[F].g, "held key settles to lavender");
        lilac_ripple_process(F, 0, false);
        advance(0); render(rings);
        int lit = 0; for (int i = 0; i < 82; i++) if (i != F && !same(frame[i], rest)) lit++;
        printf("     200 ms: %d other keys lit by the ring\n", lit);
        expect(lit > 3, "ring travels out");
        int white = 0; for (int i = 0; i < 82; i++) { RGB c = frame[i]; uint8_t m = c.r < c.g ? (c.r < c.b ? c.r : c.b) : (c.g < c.b ? c.g : c.b); if (m > 110) white++; }
        expect(white == 0, "no key washes out to white");
        advance(2000); render(rings);
        int back = 1; for (int i = 0; i < 82; i++) if (i != 14 && !same(frame[i], rest)) back = 0;
        expect(back, "everything back to rest after 2 s");
        uint8_t word[] = {65, 39, 46, 51};
        for (int k = 0; k < 4; k++) { press(word[k]); advance(80); lilac_ripple_process(word[k], 0, false); advance(80); }
        advance(2500); render(rings);
        int colored = 0; for (int i = 0; i < 82; i++) if (frame[i].g > 40 || frame[i].r > 120) colored++;
        printf("     2.5 s after typing noah: %d keys in spectrum colors\n", colored);
        expect(colored > 30, "typing n, o, a, h plays the spectrum wave");
        advance(5000); render(rings);
        back = 1; for (int i = 0; i < 82; i++) if (i != 14 && !same(frame[i], rest)) back = 0;
        expect(back, "the wave ends and the board returns to rest");
    }
    return failures != 0;
}
