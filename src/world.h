// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// The places: the boot picture (as the launcher draws it, and as a land in space), skies with a sun, the
// grid, the canyon, the neon track.
#pragma once
#include "art.h"
bool world_init(void);
void boot_big(uint16_t* out, float t);          // 800x480: the launcher's own picture, dot for dot, and what happens to it
void boot_idle(uint16_t* out, float t);         // it without a text, its floor moving
typedef struct {
    uint32_t top, mid, hor, gnd0, gnd1;         // the sky from high to the horizon, the ground from the horizon to near
    float sun_yaw, sun_y, sun_r;                // where the sun is: its angle, pixels over the horizon, its radius in pixels (0: none)
    float sun_a, bands;                         // how bright; 0: the boot picture's bands, 1: bands that move down
    float fire;                                 // how high it burns along the horizon, pixels
} sky_t;
void sky_set(const sky_t* s);                   // after r3_begin()
void sky_back(uint16_t* px, int x0, int y0, int w, int h);
void stars(int n, float size, float twinkle);
void rocks(float light);                        // the boot picture's mountains; its eye is at 0, 2, 0 and cam.cy 114
#define ROCK_Z 7.62f
void grid(float step, float y, float far, uint32_t rgb, float width);        // lines on the ground under the eye
void canyon(float from, float to, float wide_, float high, uint32_t rock, uint32_t line, float move);      // walls of hills on both sides, along z
v3   track_at(float z, float side, float up, int kind);      // the neon track: kind 0 curves, 1 rolls round
void track(float z, int n, int kind, uint32_t a, uint32_t b);
void letters(const char* s, const m34* m, uint32_t rgb, float glow, float fall);      // blocks of 1, 6 for each letter (A E H I K M N R S T U), 5 high; the middle at the origin
void embers(v3 at_, float wide_, float high, int n, float t, uint32_t rgb);
void palm(v3 foot, float h, float sway);
void beams(v3 from, int n, float len, float wide_, float t, uint32_t rgb);   // light that turns, from a point
void burst(v3 at_, float age, float size, uint32_t rgb, int seed);           // a firework
