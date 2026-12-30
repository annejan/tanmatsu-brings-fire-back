// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// Pixel Heartbeat: Tanmatsu brings the fire back. A demo to a song, for the Tanmatsu badge: two cores, no
// GPU. It starts as the badge itself starts, with the launcher's own picture, and then flies into it.
// This file is what the parts share.
#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#define HOT IRAM_ATTR __attribute__((noinline))
#else
#define HOT __attribute__((noinline))
#endif
#define INLINE static inline __attribute__((always_inline))
#define W 400
#define H 240
#define PI 3.14159265f

// ---- the song's time: 96 beats a minute, the first beat at 0.18 s (tools/song.py says how that was found) ----
#define BEAT .625f
#define BAR 2.5f
#define T0 .18f
#define B(n) (T0 + BAR * (n))       // where bar n begins
#define T_END 209.0f

// ---- what the PC and the badge each bring along ----
void*   plat_big(size_t size);               // zeroed; PSRAM on the badge
void*   plat_fast(size_t size);              // zeroed; internal RAM on the badge (PSRAM when that is full)
void    plat_both(void (*work)(int core));   // on both cores, and waits
void    plat_free(void* p);
int64_t plat_us(void);

// ---- what goes with a picture ----
// Words are drawn over the picture on the panel's own 800x480 (main/ on the badge, desktop/ on a PC).
// x, y: the middle of the line's top edge, or its left or right end. size: the capitals' height in panel
// pixels. reveal: how much of the strokes is drawn, 0 to 255. spread: more room between letters, 0 to 255.
enum { ALIGN_MID, ALIGN_LEFT, ALIGN_RIGHT };
typedef struct { const char* s; int16_t x, y; uint8_t size, alpha, align, reveal, spread; uint32_t rgb; } word_t;
#define WORDS 12
typedef struct {
    int w, h, stride;               // the picture's size: 800x480 while it boots, then W x H
    int nwords; word_t words[WORDS];
    uint8_t led[6][3], keys;        // the six LEDs, and the light behind the keyboard (0 to 100)
} frame_t;
bool demo_init(void);
void demo_frame(uint16_t* out, float t, frame_t* f);        // out: room for 800x480
const char* demo_scene(float t);                            // its name, for the log

// What the music does at a time, for the pictures
typedef struct {
    float low, mid, high, level;    // measured in the song: 1 at a hit, then it falls; level: how loud
    float beat, half, bar;          // 1 on each beat (half beat, bar) and falling to 0
    float n;                        // bars since the start, 4.25: the second beat of bar 4
} song_t;
void song_at(float t, song_t* s);
extern song_t M;                    // the song now

// ---- sums ----
#ifdef __riscv                  // one instruction each; the compiler's own comparisons save and restore the FPU's flags
INLINE float maxf(float a, float b) { __asm__("fmax.s %0, %1, %2" : "=f"(a) : "f"(a), "f"(b)); return a; }
INLINE float minf(float a, float b) { __asm__("fmin.s %0, %1, %2" : "=f"(a) : "f"(a), "f"(b)); return a; }
#else
INLINE float maxf(float a, float b) { return a > b ? a : b; }
INLINE float minf(float a, float b) { return a < b ? a : b; }
#endif
INLINE float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
INLINE float smooth(float a, float b, float x) { x = clampf((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
INLINE float ramp(float a, float b, float x) { return clampf((x - a) / (b - a), 0, 1); }
INLINE float mixf(float a, float b, float t) { return a + (b - a) * t; }
INLINE float fractf(float x) { x -= (float)(int)x; return x < 0 ? x + 1 : x; }
INLINE int floori(float x) { const int i = (int)x; return i - (x < (float)i); }
INLINE int ceili(float x) { const int i = (int)x; return i + (x > (float)i); }
INLINE uint32_t hash(uint32_t a) { a ^= a >> 16; a *= 0x7feb352d; a ^= a >> 15; a *= 0x846ca68b; a ^= a >> 16; return a; }
INLINE uint32_t hash2(int a, int b) { return hash((uint32_t)a * 73856093u ^ hash((uint32_t)b * 19349663u + 7)); }
INLINE float unit(uint32_t h) { return (float)(int)(h & 0xffffff) * (1 / 16777216.0f); }
INLINE float rnd(int a, int b) { return unit(hash2(a, b)); }
INLINE void sincos_fast(float a, float* s, float* c) {  // any angle; within 0.0002. newlib's own take long for large angles
    float n = a * 0.15915494f; n -= (float)(int)(n + (n < 0 ? -.5f : .5f)); a = n * 6.2831853f;
    float x = a > 1.5707963f ? 3.1415927f - a : a < -1.5707963f ? -3.1415927f - a : a, x2 = x * x;
    *s = x * (1 + x2 * (-.16666667f + x2 * (.0083333f - x2 * .000195f)));
    float k = 1 + x2 * (-.5f + x2 * (.04166667f + x2 * (-.00138889f + x2 * .0000245f))); *c = x == a ? k : -k;
}
INLINE float sinx(float a) { float s, c; sincos_fast(a, &s, &c); return s; }
INLINE float cosx(float a) { float s, c; sincos_fast(a, &s, &c); return c; }
// ---- colours: RGB565 in a picture, 0xRRGGBB in the code ----
#define C565(rgb) ((uint16_t)(((rgb) >> 8 & 0xf800) | ((rgb) >> 5 & 0x07e0) | ((rgb) >> 3 & 0x1f)))
INLINE uint16_t add565(uint16_t a, uint16_t b) {  // stops at white
    uint32_t s = (uint32_t)a + b, x = (a ^ b ^ s) & 0x10820; s -= x; x -= x >> 5;
    return (uint16_t)(s | x);
}
INLINE uint16_t mix565(uint32_t a, uint32_t b, uint32_t k) {   // k: 0 (all a) to 32 (all b)
    return (uint16_t)((((a & 0xf81f) * (32 - k) + (b & 0xf81f) * k) >> 5 & 0xf81f) | (((a & 0x07e0) * (32 - k) + (b & 0x07e0) * k) >> 5 & 0x07e0));
}
INLINE uint16_t dim565(uint32_t a, uint32_t k) { return (uint16_t)(((a & 0xf81f) * k >> 5 & 0xf81f) | ((a & 0x07e0) * k >> 5 & 0x07e0)); }    // k: 0 to 32
INLINE uint32_t mixrgb(uint32_t a, uint32_t b, float t) {
    const uint32_t k = (uint32_t)(clampf(t, 0, 1) * 256);
    return ((((a & 0xff00ff) * (256 - k) + (b & 0xff00ff) * k) >> 8) & 0xff00ff) | ((((a & 0xff00) * (256 - k) + (b & 0xff00) * k) >> 8) & 0xff00);
}
INLINE uint32_t mulrgb(uint32_t a, float t) {      // t over 1: brighter, each stops at 255
    int r = (int)((float)(a >> 16 & 255) * t), g = (int)((float)(a >> 8 & 255) * t), b = (int)((float)(a & 255) * t);
    r = r > 255 ? 255 : r; g = g > 255 ? 255 : g; b = b > 255 ? 255 : b; return (uint32_t)r << 16 | (uint32_t)g << 8 | (uint32_t)b;
}
uint32_t hue(float h);          // a neon colour, h in turns
// the boot picture's colours
#define C_SKY 0x552075
#define C_ROCK 0x340575
#define C_FLOOR 0x5d0b8b
#define C_CYAN 0x31fbfb
#define C_PINK 0xf71ff1
#define C_SUN 0xffff6b
#define C_FIRE 0xff7a18
