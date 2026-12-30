// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#pragma once
#include "world.h"
#include "glow.h"
typedef void (*scene_fn)(uint16_t* out, float t, float u, float n);
void white(uint16_t* out, float k, uint32_t rgb);       // the whole picture towards a colour, k: 0 to 1
void shock(uint16_t* out, float x, float y, float age, float power);
sky_t sky_mix(const sky_t* a, const sky_t* b, float k);
bool calm_init(void);
extern const sky_t dusk, night, hell;
void console(const m34* m, float led);
void ghost(v3 p, float yaw, float size, float t, uint32_t tint);
void burning(v3 c, float w, float h, float t, int light);
void runner(float z, float side, int kind, float t, int who, float size);
void rider(float z, float side, int kind, float t, int fx_on);
#define SCENE(x) void x(uint16_t* out, float t, float u, float n)
SCENE(s_rise); SCENE(s_bin); SCENE(s_8bit); SCENE(s_crt); SCENE(s_ghost); SCENE(s_fire); SCENE(s_track); SCENE(s_hand); SCENE(s_waste);
SCENE(s_side); SCENE(s_key); SCENE(s_save); SCENE(s_chase); SCENE(s_ring); SCENE(s_loop); SCENE(s_wall); SCENE(s_storm);
SCENE(s_cable); SCENE(s_doors); SCENE(s_arcade); SCENE(s_was); SCENE(s_name); SCENE(s_parade); SCENE(s_hold); SCENE(s_bloom);
SCENE(s_grip); SCENE(s_trip); SCENE(s_palm); SCENE(s_calm);
