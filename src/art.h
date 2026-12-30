// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// What the scenes are made of: pixel figures that are blocks in space, the badge itself, hands, fire, and
// the small screens with old effects and games on them.
#pragma once
#include "r3.h"
bool art_init(void);
// ---- pixel figures ----
typedef struct { const char* s; uint8_t w, h; } sprite_t;
enum { S_HEART, S_GHOST, S_HERO, S_HERO2, S_KEY, S_CART, S_BUG, S_CRYSTAL, S_STAR, S_BOLT, S_CUP, SPRITES };
extern const sprite_t sprite[SPRITES];
uint32_t ink(char c);                                           // a figure's letter as a colour
void vox(int s, const m34* m, float depth, float glow);         // its pixels as blocks of 1, the middle at the origin; glow: 0 lit, 1 its own light
void vox_burst(int s, const m34* m, float k, int seed);         // the blocks fly apart
void blit(uint16_t* px, int w, int h, int x, int y, int s, int size, bool flip);        // flat, into a small picture
void digits(uint16_t* px, int w, int h, int x, int y, const char* s, uint16_t c);       // a 3x5 font: capitals, numbers
// ---- the badge ----
void badge(const m34* m, const tex_t* screen, int light);       // 2 wide, 2.24 high, the front towards -z
v3   badge_screen(const m34* m, float u, float v);              // a place on its screen
void limb(v3 a, v3 b, float ra, float rb, uint32_t rgb);
void hand(const m34* m, float side, float squeeze, uint32_t rgb);      // holds the badge at one side; side: -1 left, 1 right
void cart(const m34* m, int label, float open);                 // a cartridge, 1.6 wide, 1.8 high
void crt(const m34* m, const tex_t* screen, int light);         // a television, 2.6 wide
void cabinet(const m34* m, const tex_t* screen, uint32_t rgb);  // an arcade machine, 1.3 wide, 3.2 high, its foot at the origin
// ---- fire ----
#define FW 128
#define FH 64
extern tex_t fire_tex, flame_tex;
void fire_step(float heat, float wind);                         // once a picture
uint16_t fire_col(int i);                                       // 0 to 63
extern uint8_t* fire_;                                          // FW x FH, row 0 is the top
void flame(v3 foot, float w, float h, int light);               // a flame that stands up and looks at the eye
// ---- small screens ----
enum { X_FIRE, X_PLASMA, X_ROTO, X_TUNNEL, X_COPPER, X_BALL, X_BUGS, X_PLAT, X_MAZE, X_TWIST, X_CUBE, X_BRICK, X_BOOT, X_HEART, X_NOISE, X_ALL };
void fx(int which, uint16_t* px, int stride, int w, int h, float t);
#define SW 128
#define SH 77                   // of 128: a screen's shape
#define SV ((float)SH / 128)
extern tex_t live[4];                                           // 128 x 128, the top 77 lines are the screen
void show(int which, int on, float t);                          // an effect on live[on]
extern uint16_t* wide;                                          // 200 x 120: a whole picture of large pixels
void wide_back(uint16_t* px, int x0, int y0, int w, int h);     // it as the background
