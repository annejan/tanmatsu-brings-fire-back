// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// Things in space: flat, textured and see-through faces with a depth for each pixel, and lines and dots of
// light. World: x to the right, y up, z ahead. Both cores draw tiles of 80x48 in their own RAM (the way of
// Fold and Shatter's city.c). Then the finished picture can be bent (warp).
#pragma once
#include "demo.h"
typedef struct { float x, y, z; } v3;
typedef struct { v3 x, y, z, t; } m34;      // where the axes go, and the origin
INLINE v3 V(float x, float y, float z) { return (v3){x, y, z}; }
INLINE v3 add(v3 a, v3 b) { return V(a.x + b.x, a.y + b.y, a.z + b.z); }
INLINE v3 sub(v3 a, v3 b) { return V(a.x - b.x, a.y - b.y, a.z - b.z); }
INLINE v3 mul(v3 a, float k) { return V(a.x * k, a.y * k, a.z * k); }
INLINE v3 mad(v3 a, v3 b, float k) { return V(a.x + b.x * k, a.y + b.y * k, a.z + b.z * k); }
INLINE float dot(v3 a, v3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
INLINE v3 cross(v3 a, v3 b) { return V(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
INLINE v3 norm(v3 a) { return mul(a, 1 / sqrtf(dot(a, a) + 1e-12f)); }
INLINE v3 mix3(v3 a, v3 b, float t) { return mad(a, sub(b, a), t); }
INLINE v3 at(const m34* m, float x, float y, float z) { return add(m->t, mad(mad(mul(m->x, x), m->y, y), m->z, z)); }
m34 turn(v3 t, float yaw, float pitch, float roll, float scale);

#define TW 80
#define TH 48
typedef void (*tile_fn)(uint16_t* px, int x0, int y0, int w, int h);     // pixel x, y of the picture is px[(y - y0) * TW + x - x0]

typedef struct { v3 eye, ax, ay, az; float fl, cx, cy; } cam_t;
extern cam_t cam;
void r3_begin(v3 eye, v3 look, float roll, float fl);    // fl: the focal length in pixels. cam.cx, cam.cy may be moved after it
void r3_fog(uint32_t rgb, float near, float far);        // faces go to this colour, lines and dots go out
void r3_light(v3 to, float amb, float dif);              // for r3_lit
extern uint32_t r3_tint; extern float r3_tintk;          // all lit faces go this much to a colour: a flash in the room
typedef struct { const uint16_t* px; uint8_t lu, lv; } tex_t;            // 1 << lu wide, 1 << lv high
void r3_face(const v3* p, int n, uint32_t rgb);          // a flat piece with n corners in order, seen from both sides
void r3_lit(const v3* p, int n, uint32_t rgb);           // the same, with the light
void r3_glass(const v3* p, int n, uint32_t rgb, int k);  // see-through; k: 1 to 32: so much of the colour; 0: added as light
enum { TEX_SOLID, TEX_ADD, TEX_KEY };                    // KEY: black is a hole
void r3_tex(const v3* p, const float* uv, const tex_t* t, int light, int mode);     // four corners; uv: 0 to 1 is the texture once; light: 0 to 32
void r3_line(v3 a, v3 b, uint32_t rgb, float width);     // light, width in the world
void r3_wire(v3 a, v3 b, uint32_t rgb, float px);        // light, width in pixels
void r3_dot(v3 p, uint32_t rgb, float size);
bool r3_at(v3 p, float* x, float* y, float* z);          // its place in the picture
void r3_box(const m34* m, float x, float y, float z, uint32_t rgb);      // half sizes
void r3_frame(const m34* m, float x, float y, float z, uint32_t rgb, float width);  // its edges as light
void r3_draw(uint16_t* out, tile_fn back, tile_fn over);
extern int r3_faces, r3_lost, r3_lines;

// ---- the whole picture, bent ----
// fn gives for a place in the picture the place that is shown there. Asked every 8 pixels only.
typedef void (*warp_fn)(float x, float y, float* u, float* v, void* arg);
void warp(uint16_t* out, warp_fn fn, void* arg);
void mosaic(uint16_t* out, int size, bool few);          // blocks of size x size; few: as few colours as an old machine
void split(uint16_t* out, int d);                        // red to the left, blue to the right
void tear(uint16_t* out, float k, int seed);             // strips that jump sideways
void scan(uint16_t* out, float k);                       // a tube's lines
