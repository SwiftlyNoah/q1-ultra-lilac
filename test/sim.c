/* Runs the Lilac effects on the Mac: Lilac Ripple (25) and Lilac Rings (26) (the rest color, a
 * press, the fade back, and the "noah" spectrum wave), then the scene effects 27 to 34 and Lilac
 * Burst (35). Run it with test/run.sh; `test/run.sh --preview DIR` also writes a picture of each
 * scene effect over time to DIR (scenes.ppm, one row of boards per effect) and of Burst's first
 * five seconds (burst.ppm, a board every 330 ms, read left to right and down). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
bool lilac_glow(effect_params_t *); bool lilac_drift(effect_params_t *); bool lilac_candle(effect_params_t *);
bool lilac_ember(effect_params_t *); bool lilac_sunrise(effect_params_t *); bool lilac_sunset(effect_params_t *);
bool lilac_rain(effect_params_t *); bool lilac_aurora(effect_params_t *); bool lilac_burst(effect_params_t *);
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

static void scene_tests(const char *preview);
static void burst_tests(const char *preview);

int main(int argc, char **argv) {
    const char *preview = argc == 3 && strcmp(argv[1], "--preview") == 0 ? argv[2] : NULL;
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
    scene_tests(preview);
    burst_tests(preview);
    printf("%s\n", failures ? "FAILED" : "all passed");
    return failures != 0;
}

/* --- The scene effects --- */

typedef bool (*effect_f)(effect_params_t *);
static void frame_at(effect_f f, uint32_t ms, bool init) {
    now_ms = ms; g_rgb_timer = ms;
    effect_params_t p = {0}; p.init = init; f(&p);
}
static int lum(RGB c) { return c.r * 2 + c.g * 5 + c.b; }
static int avg_lum(void) { int t = 0; for (int i = 0; i < 82; i++) t += lum(frame[i]); return t / 82; }
static int row_lum(int y0, int y1) {
    int t = 0, n = 0;
    for (int i = 0; i < 82; i++) if (i != 14 && test_points[i].y >= y0 && test_points[i].y <= y1) { t += lum(frame[i]); n++; }
    return n ? t / n : 0;
}

/* The board at 4 px a LED unit, each key a 48 x 36 px square, with a margin. */
#define PW (240 * 4)
#define PH (76 * 4)
static void draw(uint8_t *img, int stride, int ox, int oy) {
    for (int i = 0; i < 82; i++) {
        int x0 = ox + test_points[i].x * 4, y0 = oy + test_points[i].y * 4;
        for (int y = y0; y < y0 + 36; y++) for (int x = x0; x < x0 + 48; x++) {
            uint8_t *px = img + (y * stride + x) * 3;
            px[0] = frame[i].r; px[1] = frame[i].g; px[2] = frame[i].b;
        }
    }
}

static void scene_tests(const char *preview) {
    static const struct { const char *name; effect_f f; uint8_t mode; } fx[] = {
        {"glow", lilac_glow, 27}, {"drift", lilac_drift, 28}, {"candle", lilac_candle, 29},
        {"ember", lilac_ember, 30}, {"sunrise", lilac_sunrise, 31}, {"sunset", lilac_sunset, 32},
        {"rain", lilac_rain, 33}, {"aurora", lilac_aurora, 34},
    };
    const int shots = 6;
    uint8_t *img = preview ? calloc((size_t)PW * shots * PH * 8 * 3, 1) : NULL;
    for (int e = 0; e < 8; e++) {
        rgb_matrix_config.mode = fx[e].mode;
        rgb_matrix_config.hsv = (HSV){183, 255, 255};
        rgb_matrix_config.speed = 127;
        g_last_hit_tracker.count = 0;
        printf("Lilac %s (%d)\n", fx[e].name, fx[e].mode);
        RGB first[82];
        uint32_t t0 = 50000;
        frame_at(fx[e].f, t0, true);
        memcpy(first, frame, sizeof first);
        int knob_dark = 1, moving = 0;
        bool moved[82] = {0};
        /* Ten seconds, a frame every 37 ms: the knob always dark; which keys ever change. */
        for (uint32_t t = t0; t < t0 + 10000; t += 37) {
            frame_at(fx[e].f, t, false);
            if (frame[14].r || frame[14].g || frame[14].b) knob_dark = 0;
            for (int i = 0; i < 82; i++) if (!same(first[i], frame[i])) moved[i] = true;
        }
        for (int i = 0; i < 82; i++) moving += moved[i];
        expect(knob_dark, "the knob's LED stays dark");
        if (fx[e].mode == 27) {
            expect(moving == 0, "steady without typing");
        } else {
            printf("     %d keys changed over 10 s\n", moving);
            expect(moving > 20, "moves on its own");
        }
        if (img) {
            for (int k = 0; k < shots; k++) {
                frame_at(fx[e].f, t0 + 10000 + k * 1500, false);
                draw(img, PW * shots, k * PW, e * PH);
            }
        }
    }

    /* Glow: a cool white rest, and a press that lifts the key and its neighbors. */
    rgb_matrix_config.mode = 27; rgb_matrix_config.hsv = (HSV){150, 40, 255}; g_last_hit_tracker.count = 0;
    frame_at(lilac_glow, 100000, true); RGB rest = frame[49], near = frame[48], far = frame[0];
    lilac_ripple_process(49, 0, true);
    g_last_hit_tracker.count = 1; g_last_hit_tracker.x[0] = test_points[49].x; g_last_hit_tracker.y[0] = test_points[49].y;
    g_last_hit_tracker.index[0] = 49; g_last_hit_tracker.tick[0] = 40;
    frame_at(lilac_glow, 100040, false);
    printf("Lilac glow press: rest (%d, %d, %d), pressed (%d, %d, %d), neighbor (%d, %d, %d)\n", rest.r, rest.g, rest.b,
           frame[49].r, frame[49].g, frame[49].b, frame[48].r, frame[48].g, frame[48].b);
    expect(lum(frame[49]) > lum(rest) + 60, "glow: the pressed key brightens");
    expect(lum(frame[48]) > lum(near), "glow: its neighbor glows");
    expect(same(frame[0], far), "glow: a far key stays");
    expect(rest.b >= rest.r && rest.r > 150, "glow: a cool white at rest");
    lilac_ripple_process(49, 0, false);
    g_last_hit_tracker.tick[0] = 3000;
    frame_at(lilac_glow, 103000, false);
    expect(same(frame[49], rest) && same(frame[48], near), "glow: back to rest");

    /* Sunrise: the bottom lights before the top, and once risen the top is the palest. */
    rgb_matrix_config.mode = 31;
    frame_at(lilac_sunrise, 200000, true);
    int bottom0 = row_lum(55, 64), top0 = row_lum(0, 0);
    frame_at(lilac_sunrise, 200000 + 60000, false);
    int bottom1 = row_lum(55, 64), top1 = row_lum(0, 0);
    printf("Lilac sunrise: start bottom %d top %d, risen bottom %d top %d\n", bottom0, top0, bottom1, top1);
    expect(bottom0 > top0 && top0 == 0, "sunrise: starts as a glow on the bottom row");
    expect(top1 > bottom1 && frame[2].g > frame[70].g, "sunrise: risen, the top is the brightest and most golden");

    /* Rain: drops fall down the board. */
    rgb_matrix_config.mode = 33;
    frame_at(lilac_rain, 300000, true);
    int bright_frames = 0, max_avg = 0;
    for (int k = 0; k < 40; k++) {
        frame_at(lilac_rain, 300000 + 3000 + k * 250, false);
        int best = 0;
        for (int i = 0; i < 82; i++) if (lum(frame[i]) > best) best = lum(frame[i]);
        bright_frames += best > 600;
        if (avg_lum() > max_avg) max_avg = avg_lum();
    }
    printf("Lilac rain: a bright drop in %d of 40 frames, the board's mean at most %d\n", bright_frames, max_avg);
    expect(bright_frames >= 30, "rain: bright drops over a dark board");
    expect(max_avg < 400, "rain: the board stays dark between drops");

    /* Ember: dim and red. */
    rgb_matrix_config.mode = 30;
    frame_at(lilac_ember, 400000, true);
    int green = 0; for (int i = 0; i < 82; i++) if (frame[i].g > frame[i].r) green++;
    expect(green == 0, "ember: red to orange only");

    /* Aurora: both green and purple on the board over time. */
    rgb_matrix_config.mode = 34;
    int greens = 0, purples = 0;
    for (uint32_t t = 500000; t < 530000; t += 1000) {
        frame_at(lilac_aurora, t, false);
        for (int i = 0; i < 82; i++) {
            if (frame[i].g > frame[i].r + 40 && frame[i].g > frame[i].b) greens++;
            if (frame[i].b > frame[i].g + 40 && frame[i].r > frame[i].g) purples++;
        }
    }
    expect(greens > 100 && purples > 100, "aurora: green and purple curtains");

    if (img) {
        char path[512];
        snprintf(path, sizeof path, "%s/scenes.ppm", preview);
        FILE *f = fopen(path, "wb");
        if (f) {
            fprintf(f, "P6 %d %d 255\n", PW * shots, PH * 8);
            fwrite(img, 3, (size_t)PW * shots * PH * 8, f);
            fclose(f);
            printf("wrote %s (rows: glow, drift, candle, ember, sunrise, sunset, rain, aurora)\n", path);
        }
        free(img);
    }
}

/* --- Lilac Burst --- */

static void burst_tests(const char *preview) {
    rgb_matrix_config.mode = 35;
    rgb_matrix_config.hsv = (HSV){183, 255, 255};
    rgb_matrix_config.speed = 127;
    g_last_hit_tracker.count = 0;
    printf("Lilac burst (35)\n");
    const uint32_t t0 = 700000;
    frame_at(lilac_burst, t0, true);
    int first = avg_lum();
    RGB start[82];
    memcpy(start, frame, sizeof start);
    /* Five seconds, a frame every 20 ms: the knob, what moves, which hues show, how much is white. */
    int knob_dark = 1, moving = 0, white = 0, lit = 0;
    bool moved[82] = {0};
    int hues[12] = {0};
    for (uint32_t t = t0; t < t0 + 5000; t += 20) {
        frame_at(lilac_burst, t, false);
        if (frame[14].r || frame[14].g || frame[14].b) knob_dark = 0;
        for (int i = 0; i < 82; i++) {
            if (i == 14) continue;
            RGB c = frame[i];
            if (!same(start[i], c)) moved[i] = true;
            int mx = c.r > c.g ? (c.r > c.b ? c.r : c.b) : (c.g > c.b ? c.g : c.b);
            int mn = c.r < c.g ? (c.r < c.b ? c.r : c.b) : (c.g < c.b ? c.g : c.b);
            lit++;
            if (mn > 200) white++;
            if (mx > 150 && mx - mn > 120) {
                /* The hue, in twelve 30 degree bins. */
                int d = mx - mn, h;
                if (mx == c.r) h = 60 * (c.g - c.b) / d;
                else if (mx == c.g) h = 120 + 60 * (c.b - c.r) / d;
                else h = 240 + 60 * (c.r - c.g) / d;
                hues[((h + 360) % 360) / 30]++;
            }
        }
    }
    for (int i = 0; i < 82; i++) moving += moved[i];
    int bins = 0;
    for (int k = 0; k < 12; k++) bins += hues[k] > 40;
    printf("     first frame's mean %d; %d keys changed; %d of 12 hue bins; white %d of %d key frames\n",
           first, moving, bins, white, lit);
    expect(knob_dark, "burst: the knob's LED stays dark");
    expect(first > 300, "burst: it opens on a flash");
    expect(moving > 70, "burst: the whole board moves");
    expect(bins >= 6, "burst: many saturated hues over 5 s");
    expect(white * 100 < lit * 4, "burst: white is only a moment here and there");
    /* Green and yellow (60 to 150 degrees) stay out of it. */
    expect(hues[2] + hues[3] + hues[4] < (hues[0] + hues[10] + hues[11] + hues[6] + hues[7] + hues[8]) / 10,
           "burst: party colors, no green or yellow");
    /* The beat: the board is brighter just after each beat than between beats. */
    int on_beat = 0;
    for (int b = 0; b < 10; b++) {
        frame_at(lilac_burst, t0 + b * 480 + 20, false);
        int hi = avg_lum();
        frame_at(lilac_burst, t0 + b * 480 + 330, false);
        on_beat += hi > avg_lum() + 80;
    }
    printf("     brighter on the beat in %d of 10 beats\n", on_beat);
    expect(on_beat >= 9, "burst: the board flashes on every beat");
    /* Sustained: still moving and colorful a minute in, and a later start is no different. */
    frame_at(lilac_burst, t0 + 60000, false);
    int later = 0;
    for (int i = 0; i < 82; i++) later += frame[i].r + frame[i].g + frame[i].b > 60;
    expect(later > 40, "burst: still going a minute in");
    rgb_matrix_config.hsv.v = 0;
    frame_at(lilac_burst, t0 + 1000, false);
    int dark = 1;
    for (int i = 0; i < 82; i++) if (frame[i].r || frame[i].g || frame[i].b) dark = 0;
    expect(dark, "burst: brightness 0 is dark");
    rgb_matrix_config.hsv.v = 255;

    if (preview) {
        const int cols = 4, rows = 4;
        uint8_t *img = calloc((size_t)PW * cols * PH * rows * 3, 1);
        frame_at(lilac_burst, t0, true);
        for (int k = 0; k < cols * rows; k++) {
            /* Every 330 ms, so the shots land on and between beats. */
            frame_at(lilac_burst, t0 + (uint32_t)k * 330, false);
            draw(img, PW * cols, (k % cols) * PW, (k / cols) * PH);
        }
        char path[512];
        snprintf(path, sizeof path, "%s/burst.ppm", preview);
        FILE *f = fopen(path, "wb");
        if (f) {
            fprintf(f, "P6 %d %d 255\n", PW * cols, PH * rows);
            fwrite(img, 3, (size_t)PW * cols * PH * rows, f);
            fclose(f);
            printf("wrote %s (a board every 330 ms from the start, left to right and down)\n", path);
        }
        free(img);
    }
}
