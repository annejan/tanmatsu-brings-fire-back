// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
// What was bright in the last picture is light around it in the next, a quarter of the size.
#pragma once
#include "demo.h"
bool glow_init(void);
void glow_clear(void);                                          // at a cut
void glow_fill(int v);                                          // at a cut out of white: the first picture gets this much light all over, 0 to 62
void glow_set(int threshold, int gain);                         // what counts as bright, 0 to 30 of 31; how much comes back, 0 to 16
void glow_tile(uint16_t* px, int sx, int sy, int x0, int y0, int w, int h);  // pixel x, y of the tile is px[y * sy + x * sx]; x0, y0, w, h: multiples of 4
void glow_add(int x, int y, int r, int g, int b);               // light of a thing, at a pixel of the picture; each 0 to 62
void glow_blur(void);                                           // when the picture is done
void glow_rays(float sx, float sy, float k);                    // after the blur: rays away from this point of the picture; k: 0 to 1
