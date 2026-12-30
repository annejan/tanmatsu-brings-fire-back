// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include "demo.h"
#include "song_data.h"
song_t M;
static float row(float t, int k) {
    const float x = clampf(t * 50, 0, SONG_ROWS - 2); const int i = (int)x; const float f = x - (float)i;
    return ((float)song_rows[i][k] * (1 - f) + (float)song_rows[i + 1][k] * f) * (1 / 255.0f);
}
static float fall(float x) { const float y = 1 - x; return y * y * y; }
void song_at(float t, song_t* s) {
    s->low = row(t, 0); s->mid = row(t, 1); s->high = row(t, 2); s->level = row(t, 3);
    s->n = (t - T0) / BAR; const float n = maxf(s->n, 0);
    const bool quiet = t < B(4) || (n >= 27 && n < 28) || (n >= 51 && n < 52) || (n >= 60 && n < 68) || n >= 82; const float k = quiet ? .35f : 1;
    s->beat = fall(fractf(n * 4)) * k; s->half = fall(fractf(n * 8)) * k; s->bar = fall(fractf(n)) * k;
}
uint32_t hue(float h) {
    float c[3]; for (int i = 0; i < 3; i++) c[i] = clampf(fabsf(fractf(h + (float)(3 - i) / 3.0f) * 6 - 3) - 1, 0, 1);
    return (uint32_t)(40 + 215 * c[0]) << 16 | (uint32_t)(30 + 225 * c[1]) << 8 | (uint32_t)(50 + 205 * c[2]);
}
