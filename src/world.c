// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include "world.h"
#include "boot_data.h"
#define BW 800
#define BTOP 355
#define BFLO 125
static uint16_t *top_, *floor_; static uint16_t skyt[640][4]; static uint16_t sunt[128]; static uint8_t suna[128];

// ---- the boot picture ----
static void unpack(const uint8_t* p, size_t n, uint16_t* o) {
    for (const uint8_t* e = p + n; p < e;) { const uint16_t c = boot_pal[*p >> 4]; int k = (*p++ & 15) + 1; if (k == 16) { k = p[0] | p[1] << 8; p += 2; } while (k--) *o++ = c; }
}
bool world_init(void) {
    top_ = plat_big(BW * BTOP * 2); floor_ = plat_big(BW * BFLO * 2); if (!top_ || !floor_) return false;
    unpack(boot_top, sizeof boot_top, top_); unpack(boot_floor, sizeof boot_floor, floor_); return true;
}
// The launcher moves its floor one step for each line that it writes. Its lines, on the song's sixteenths.
static const struct { uint8_t at, text; } says[] = {{0, 0}, {2, 1}, {3, 2}, {6, 3}, {8, 4}, {10, 5}, {16, 6}, {18, 7}, {20, 8}, {22, 9}, {24, 10}, {26, 11}, {27, 12}, {29, 13}, {30, 14}, {32, 15}, {40, 16}, {48, 17}, {56, 18}};
#define SAYS ((int)(sizeof says / sizeof says[0]))
static uint16_t* big_; static int big_j, big_text, big_shine, big_seed; static float big_tear, big_chars; static volatile int row_;
static HOT void boot_core(int core) {
    (void)core; const uint16_t pink = C565(C_PINK), cyan = C565(C_CYAN);
    for (int b; (b = __atomic_fetch_add(&row_, 1, __ATOMIC_RELAXED)) < 60;) for (int y = b * 8; y < b * 8 + 8; y++) {
        uint16_t* o = big_ + y * BW; memcpy(o, y < BTOP ? top_ + y * BW : floor_ + (y - BTOP) * BW, BW * 2);
        if (y >= 354 && (y - 354 - big_j) % 20 == 0 && y - 354 - big_j >= 0 && y - 354 - big_j <= 160) for (int x = 0; x < BW; x++) o[x] = pink;
        if (big_shine > -200 && y > 180 && y < 354) { const int s = big_shine - (y - 180) / 2; for (int x = s < 0 ? 0 : s; x < s + 46 && x < BW; x++) if (o[x] == cyan) o[x] = 0xffff; }
        if (y >= 444 && y < 444 + BOOT_TH && big_text >= 0) { const uint8_t* q = boot_text[big_text] + (y - 444) * BOOT_TW / 2; const int n = (int)big_chars; for (int x = 0; x < BOOT_TW && x < n; x++) { const int a = q[x >> 1] >> (x & 1) * 4 & 15; if (a) o[30 + x] = a == 15 ? 0xffff : mix565(o[30 + x], 0xffff, (uint32_t)a * 32 / 15); } }
        if (big_tear > 0) {
            const float r = rnd(y / 6, big_seed), g = rnd(y / 40, big_seed + 5); int d = g > 1 - big_tear * .7f ? (int)((r - .5f) * 260 * big_tear) : 0; if (rnd(y / 3, big_seed + 2) > 1.02f - .1f * big_tear) d += 90;
            if (d) { static uint16_t line[2][BW]; uint16_t* l = line[core]; memcpy(l, o, BW * 2); for (int x = 0; x < BW; x++) { const int s = (x + d + BW) % BW, s2 = (x + d + 6 + BW) % BW; o[x] = (uint16_t)((l[s] & 0x07ff) | (l[s2] & 0xf800)); } }
        }
    }
}
void boot_big(uint16_t* out, float t) {
    const float q = maxf(t, 0) / (BEAT / 4); int i = 0, steps = 1; while (i + 1 < SAYS && (float)says[i + 1].at <= q) { i++; steps++; }
    big_ = out; big_text = says[i].text; big_j = (steps - 1) % 21; big_chars = 1e4f; big_shine = -999; big_tear = 0;
    if (q >= 32) {      // from here on it lives
        const float s = t - 32 * BEAT / 4; big_j = (int)(16 + s * 8 + s * s * 14) % 20; big_chars = (q - (float)says[i].at) * 46; const float n = fractf(s / (BEAT * 2)); big_shine = (int)(n * 1300) - 120;
        big_tear = ramp(6.8f, 10.1f, t); big_tear *= big_tear * (.35f + .65f * M.mid); if (t < 6.8f && M.mid > .8f && t > 5.6f) big_tear = .25f; big_seed = (int)(t * 24);
    }
    row_ = 0; plat_both(boot_core);
}
void boot_idle(uint16_t* out, float t) { big_ = out; big_text = -1; big_tear = 0; big_j = (int)(t * 16) % 20; big_shine = (int)(fractf(t * .3f) * 1500) - 120; row_ = 0; plat_both(boot_core); }
INLINE v3 rock_at(float x, float y) {   // a place of the 800x480 picture in the land behind it: the foot at ROCK_Z, the ridge further
    const float X = x * .5f - 200, yn = (114 - y * .5f) / 240; static float ridge[401]; static bool have;
    if (!have) { have = true; for (int i = 0; i <= 400; i++) { const float px = (float)i * 2; int k = 0; while (k < BOOT_RIDGE - 2 && boot_ridge[k + 1][0] < px) k++; const float f = clampf((px - boot_ridge[k][0]) / (boot_ridge[k + 1][0] - boot_ridge[k][0]), 0, 1); ridge[i] = mixf(boot_ridge[k][1], boot_ridge[k + 1][1], f); } }
    const float zf = ROCK_Z, zr = ROCK_Z * 2.2f, Yf = -2.0f, Yr = (114 - ridge[(int)clampf(x * .5f, 0, 400)] * .5f) / 240 * zr, s = clampf((yn * zf - Yf) / ((Yr - Yf) - yn * (zr - zf)), 0, 1.02f), z = zf + (zr - zf) * s;
    return V(X / 240 * z, 2 + yn * z, z);
}
void rocks(float light) {
    for (int i = 0; i + 1 < BOOT_RIDGE; i++) { const float x0 = boot_ridge[i][0], x1 = boot_ridge[i + 1][0]; const v3 p[4] = {rock_at(x0, boot_ridge[i][1]), rock_at(x1, boot_ridge[i + 1][1]), rock_at(x1, 354), rock_at(x0, 354)}; r3_face(p, 4, C_ROCK); }
    if (light > .02f) for (int i = 0; i < BOOT_LINES; i++) { const v3 o = V(0, 2, 0), a = add(o, mul(sub(rock_at(boot_line[i][0], boot_line[i][1]), o), .955f)), b = add(o, mul(sub(rock_at(boot_line[i][2], boot_line[i][3]), o), .955f)); r3_wire(a, b, mulrgb(C_CYAN, light), 1.1f); }
}

// ---- the sky ----
static int fire_h;
static sky_t K; static float hy0, hsl, gx, gy, g0, sun_x, sun_yy;      // g: how far a pixel is under the horizon, for any roll; hy0, hsl: the horizon as a line, for a small roll
void sky_set(const sky_t* s) {
    K = *s; const float ay = cam.ay.y < .3f ? .3f : cam.ay.y, gn = 1 / sqrtf(cam.ax.y * cam.ax.y + cam.ay.y * cam.ay.y + 1e-6f); hsl = cam.ax.y / ay; hy0 = cam.cy + cam.az.y * cam.fl / ay; gx = -cam.ax.y * gn; gy = cam.ay.y * gn; g0 = -cam.az.y * cam.fl * gn - gx * cam.cx - gy * cam.cy + 320; static const int bay[2][4] = {{0, 4, 1, 5}, {6, 2, 7, 3}};
    for (int i = 0; i < 640; i++) {
        const int e = i - 320; uint32_t c; if (e < 0) { const float f = (float)-e; c = f < 70 ? mixrgb(K.hor, K.mid, f / 70) : mixrgb(K.mid, K.top, (f - 70) / 130); } else c = mixrgb(K.gnd0, K.gnd1, minf(1, (float)e / 90));
        for (int d = 0; d < 4; d++) { const int a = bay[i & 1][d]; int r = (int)(c >> 16) + a, g = (int)(c >> 8 & 255) + a / 2, b = (int)(c & 255) + a; r = r > 255 ? 255 : r; g = g > 255 ? 255 : g; b = b > 255 ? 255 : b; skyt[i][d] = (uint16_t)(r >> 3 << 11 | g >> 2 << 5 | b >> 3); }
    }
    static const float bnd[5][2] = {{-1, -.30f}, {-.228f, -.153f}, {-.041f, .034f}, {.183f, .295f}, {.518f, .668f}}; static const uint32_t bc[5] = {0xffff6b, 0xfcebd2, 0xffdcd9, 0xfdafec, 0xfb8deb};
    for (int i = 0; i < 128; i++) {
        const float v = (float)i / 63.5f - 1; float a = 0; uint32_t c = bc[0]; for (int k = 0; k < 5; k++) if (v >= bnd[k][0] && v <= bnd[k][1]) { a = 1; c = bc[k]; }
        const float ph = fractf(v * 5.5f - M.n * .8f), gap = clampf(v * .55f + .25f, 0, .8f), a2 = v < -.35f || ph > gap ? 1 : 0; const uint32_t c2 = v < 0 ? mixrgb(0xffff6b, 0xff9a50, v + 1) : mixrgb(0xff9a50, 0xff2aa0, v);
        a = mixf(a, a2, K.bands); c = K.bands > 0 ? mixrgb(c, c2, K.bands) : c; sunt[i] = C565(c); suna[i] = (uint8_t)(32 * a * K.sun_a);
    }
    const v3 f = norm(V(cam.az.x, 0, cam.az.z)); float sn, cs; sincos_fast(K.sun_yaw, &sn, &cs); const v3 d = V(sn, 0, cs); float x = 0, y = 0, z; if (dot(f, d) < .1f || !r3_at(mad(cam.eye, d, 1000), &x, &y, &z)) K.sun_r = 0;
    sun_x = x; sun_yy = y - K.sun_y; fire_h = (int)K.fire;
}
HOT void sky_back(uint16_t* px, int x0, int y0, int w, int h) {
    const int sl = (int)(gx * 65536); const int r2 = (int)(K.sun_r * K.sun_r); const bool sun_ = K.sun_r > 1 && (float)(x0 + w) > sun_x - K.sun_r && (float)x0 < sun_x + K.sun_r && (float)(y0 + h) > sun_yy - K.sun_r && (float)y0 < sun_yy + K.sun_r;
    const float ir = K.sun_r > 1 ? 63.5f / K.sun_r : 0;
    for (int y = 0; y < h; y++) {
        uint16_t* o = px + y * TW; int g = (int)((g0 + gx * (float)x0 + gy * (float)(y0 + y)) * 65536);
        if (sl > -80 && sl < 80) { int i = g >> 16; i = i < 0 ? 0 : i > 639 ? 639 : i; const uint16_t* s = skyt[i]; const uint32_t a = s[0] | (uint32_t)s[1] << 16, b = s[2] | (uint32_t)s[3] << 16; uint32_t* q = (uint32_t*)(void*)o; for (int x = 0; x < w; x += 4) { *q++ = a; *q++ = b; } }
        else for (int x = 0; x < w; x++, g += sl) { int i = g >> 16; i = i < 0 ? 0 : i > 639 ? 639 : i; o[x] = skyt[i][x & 3]; }
        if (sun_) {
            const int dy = (int)((float)(y0 + y) - sun_yy), q = r2 - dy * dy; if (q <= 0) continue;
            const float hw = sqrtf((float)q); int a = (int)(sun_x - hw + .5f) - x0, b = (int)(sun_x + hw + .5f) - x0; if (a < 0) a = 0;
            if (b > w) b = w;
            const int i = (int)((float)dy * ir + 63.5f); if (i < 0 || i > 127 || !suna[i]) continue;
            const uint16_t c = sunt[i]; const uint32_t k = suna[i]; if ((float)(y0 + y) > hy0 + ((float)x0 - cam.cx) * hsl + 1) continue;
            if (k >= 32) for (int x = a; x < b; x++) o[x] = c; else for (int x = a; x < b; x++) o[x] = mix565(o[x], c, k);
        }
    }
    if (fire_h > 3) {
        const int col = (x0 >> 1) + (int)(cam.az.x * 180) + 256, fs = (int)(hsl * 65536), h0 = (int)((hy0 + ((float)x0 - cam.cx) * hsl) * 65536), h1 = h0 + fs * w, hi = (h0 < h1 ? h0 : h1) >> 16, lo = (h0 > h1 ? h0 : h1) >> 16, step = FH * 65536 / fire_h;
        int a = hi - fire_h - y0, b = lo + 1 - y0; if (a < 0) a = 0;
        if (b > h) b = h;
        for (int y = a; y < b; y++) {       // two pixels at a time: the fire's own are that large
            uint16_t* o = px + y * TW; int hz = h0;
            for (int x = 0; x < w; x += 2, hz += fs * 2) {
                const int d = (hz >> 16) - (y0 + y); if (d <= 0 || d > fire_h) continue;
                const int r = FH - 1 - ((d * step) >> 16); if (r < 0) continue;
                const int v = fire_[r * FW + ((col + (x >> 1)) & (FW - 1))]; if (v) { const uint16_t c = fire_col(v); o[x] = add565(o[x], c); o[x + 1] = add565(o[x + 1], c); }
            }
        }
    }
}
void stars(int n, float size, float tw) {
    for (int i = 0; i < n; i++) { const float a = rnd(i, 1) * 2 * PI, e = rnd(i, 2) * 1.9f - .55f; float s, c, se, ce; sincos_fast(a, &s, &c); sincos_fast(e, &se, &ce); const float k = .35f + .65f * rnd(i, 3) * (1 - tw * (.5f + .5f * sinx(M.n * 9 + (float)i))); r3_dot(mad(cam.eye, V(s * ce, se, c * ce), 500), mulrgb(i % 7 == 0 ? 0xffb0e0 : i % 5 == 0 ? 0xa0f0ff : 0xffffff, k), size * (1 + 1.5f * (rnd(i, 4) > .93f))); }
}

// ---- the ground ----
void grid(float st, float y, float far, uint32_t rgb, float w) {
    const float x0 = floorf(cam.eye.x / st) * st, z0 = ceilf((cam.eye.z + .1f) / st) * st, zn = cam.eye.z - far * .3f; const int nx = (int)(far * .9f / st); const int lim = nx > 34 ? 34 : nx;
    for (int i = -lim; i <= lim; i++) { const float x = x0 + (float)i * st; r3_line(V(x, y, zn), V(x, y, cam.eye.z + far), rgb, w); }
    for (float z = z0 - far * .3f; z < cam.eye.z + far; z += st) { const float d = z - cam.eye.z; if (d > far * .4f && ((int)(z / st + .5f) & 1)) continue; r3_line(V(x0 - (float)lim * st, y, z), V(x0 + (float)lim * st, y, z), rgb, w); }
}
static float hill(int i, int k, float wide_, float high, float move) {
    const float a = fabsf((float)i) - wide_; if (a <= 0) return 0;
    const float r = .35f + .9f * rnd(i, k) + .5f * rnd(i / 2 + 40, k / 3), b = 1 + move * M.low * rnd(k, i + 3); return high * r * minf(a * .42f, 1.6f) * b;
}
void canyon(float from, float to, float wide_, float high, uint32_t rock, uint32_t line, float move) {
    const float st = 2.4f; const int k0 = floori(from / st), k1 = floori(to / st), N = 9;
    for (int s = -1; s <= 1; s += 2) for (int k = k0; k <= k1; k++) for (int i = (int)wide_; i < (int)wide_ + N; i++) {      // near ones first: they hide the others
        const float X0 = (float)(s * i) * st, X1 = (float)(s * (i + 1)) * st, Z0 = (float)k * st, Z1 = Z0 + st;
        const v3 a = V(X0, hill(s * i, k, wide_, high, move), Z0), b = V(X1, hill(s * (i + 1), k, wide_, high, move), Z0), c = V(X1, hill(s * (i + 1), k + 1, wide_, high, move), Z1), d = V(X0, hill(s * i, k + 1, wide_, high, move), Z1);
        const v3 p[3] = {a, b, c}, q[3] = {a, c, d}; r3_lit(p, 3, rock); r3_lit(q, 3, rock); const v3 up = V(0, .03f, 0); const float dz = Z0 - cam.eye.z; if (line && (dz < 26 || (k & 1))) r3_line(add(a, up), add(b, up), line, .05f); if (line && (dz < 26 || (i & 1))) r3_line(add(a, up), add(d, up), line, .05f);
    }
}

// ---- the neon track ----
v3 track_at(float z, float side, float up, int kind) {
    float a, b, c; sincos_fast(z * .021f, &a, &c); sincos_fast(z * .047f + 1, &b, &c); float x = 9 * a + 4 * b, y = 4 + 2.6f * sinx(z * .033f) + 1.2f * sinx(z * .071f + 2), r = -.5f * cosx(z * .021f) - .35f * cosx(z * .047f + 1);
    if (kind) { r = z * .045f; x *= .5f; y += 3; } float s, co; sincos_fast(kind ? r : r * .7f, &s, &co); return V(x + side * co - up * s, y + side * s + up * co, z);
}
void track(float z, int n, int kind, uint32_t ca, uint32_t cb) {
    const float st = 2.5f; const int k0 = floori(z / st); const float w = 2.2f;
    for (int i = n; i >= -2; i--) {
        const int k = k0 + i; const float a = (float)k * st, b = a + st; const v3 p[4] = {track_at(a, -w, 0, kind), track_at(a, w, 0, kind), track_at(b, w, 0, kind), track_at(b, -w, 0, kind)}; const float lit = k % 4 == 0 ? .5f + M.beat : 0;
        r3_face(p, 4, lit > 0 ? mixrgb(0x1a0838, ca, lit * .5f) : k & 1 ? 0x160830 : 0x1e0c40);
        for (int s = -1; s <= 1; s += 2) { const float e = w * (float)s; const v3 r[4] = {track_at(a, e, -.35f, kind), track_at(a, e, 0, kind), track_at(b, e, 0, kind), track_at(b, e, -.35f, kind)}; r3_face(r, 4, 0x340870); r3_line(track_at(a, e, .06f, kind), track_at(b, e, .06f, kind), s < 0 ? ca : cb, .16f); }
        if (i < 20 && !(k & 1)) { r3_line(track_at(a + .4f, -.55f, .03f, kind), track_at(a + 1.4f, 0, .03f, kind), 0x9040ff, .09f); r3_line(track_at(a + .4f, .55f, .03f, kind), track_at(a + 1.4f, 0, .03f, kind), 0x9040ff, .09f); }
        if (k % 8 == 0) { v3 q[7]; for (int j = 0; j < 7; j++) { float s, c; sincos_fast((float)j * PI / 6, &s, &c); q[j] = track_at(a, c * 3.4f, s * 3.8f, kind); } const uint32_t g = mulrgb(k % 16 ? ca : cb, .55f + .8f * M.beat); for (int j = 0; j < 6; j++) r3_line(q[j], q[j + 1], g, .14f); }
    }
}
void letters(const char* s, const m34* m, uint32_t rgb, float glow, float fall) {
    static const char* const abc = "AEHIKMNRSTU"; static const uint8_t cut[][5] = {{14, 17, 31, 17, 17}, {31, 16, 30, 16, 31}, {17, 17, 31, 17, 17}, {31, 4, 4, 4, 31}, {17, 18, 28, 18, 17}, {17, 27, 21, 17, 17}, {17, 25, 21, 19, 17}, {30, 17, 30, 18, 17}, {15, 16, 14, 1, 30}, {31, 4, 4, 4, 4}, {17, 17, 17, 17, 14}};      // 5 x 5
    const int n = (int)strlen(s);
    const float ox = (float)(n * 6 - 1) * .5f, h = .5f * .94f, l = sqrtf(dot(m->x, m->x));
    for (int y = 0; y < 5; y++) for (int x = 0; x < n * 6; x++) {
        const char* g = strchr(abc, s[x / 6]); if (!g || x % 6 == 5 || !(cut[g - abc][y] >> (4 - x % 6) & 1)) continue;
        const float f = fall > 0 ? maxf(0, fall * 3 - (float)x / (float)(n * 6) - rnd(x, y) * .6f) : 0; m34 k = *m; k.t = at(m, (float)x + .5f - ox, 2.5f - (float)y - .5f + f * f * 6, 0); if (f > 0) k = turn(k.t, f * 2, f, 0, l);
        const uint32_t c = mixrgb(rgb, 0xffffff, .12f * (float)(4 - y)); if (glow > 0 && y == 4) r3_tint = C_FIRE; r3_box(&k, h, h, .8f, c);
    }
}
void embers(v3 a, float w, float high, int n, float t, uint32_t rgb) {
    for (int i = 0; i < n; i++) { const float sp = .25f + .5f * rnd(i, 1), u = fractf(t * sp + rnd(i, 2)), q = (rnd(i, 3) - .5f) * w, d = (rnd(i, 4) - .5f) * w; r3_dot(V(a.x + q + .5f * sinx(t * 2 + (float)i), a.y + u * high, a.z + d + .4f * cosx(t * 1.7f + (float)i)), mulrgb(mixrgb(0xffe080, rgb, u), (1 - u) * 1.1f), .045f * (1 + rnd(i, 5))); }
}
void palm(v3 f, float h, float sway) {
    v3 a = f; for (int i = 1; i <= 5; i++) { const float k = (float)i / 5; const v3 b = V(f.x + sway * k * k, f.y + h * k, f.z); r3_line(a, b, 0x8020c0, .2f - .08f * k); a = b; }
    for (int i = 0; i < 7; i++) { float s, c; sincos_fast((float)i * .897f + .3f, &s, &c); const v3 m = mad(a, V(c, .35f, s), h * .22f), e = mad(a, V(c, -.3f, s), h * .42f); r3_line(a, m, 0x20e0a0, .16f); r3_line(m, e, 0x20e0a0, .1f); }
}
void beams(v3 o, int n, float len, float w, float t, uint32_t rgb) {
    const v3 r = cam.ax, u = cam.ay; for (int i = 0; i < n; i++) { const float a = (float)i * 2 * PI / (float)n + t; float s, c, s1, c1; sincos_fast(a, &s, &c); sincos_fast(a + w * (.6f + .8f * rnd(i, 9)), &s1, &c1); const float l = len * (.6f + .6f * rnd(i, 4)); const v3 p[3] = {o, mad(mad(o, r, c * l), u, s * l), mad(mad(o, r, c1 * l), u, s1 * l)}; r3_glass(p, 3, rgb, 0); }
}
void burst(v3 o, float age, float size, uint32_t rgb, int seed) {
    if (age < 0 || age > 1.6f) return;
    const float r = size * (1 - (1 - age / 1.6f) * (1 - age / 1.6f)), k = 1 - age / 1.6f;
    for (int i = 0; i < 46; i++) { const float a = rnd(i, seed) * 2 * PI, z = rnd(i, seed + 1) * 2 - 1, q = sqrtf(1 - z * z); float s, c; sincos_fast(a, &s, &c); const v3 d = V(c * q, z, s * q), e = mad(o, d, r * (.8f + .2f * rnd(i, seed + 2))); const v3 g = V(0, -age * age * size * .22f, 0); r3_dot(add(e, g), mulrgb(i % 3 ? rgb : 0xffffff, k * 1.2f), size * .035f); if (i % 2 == 0) r3_line(add(mad(o, d, r * .72f), g), add(e, g), mulrgb(rgb, k * .7f), size * .012f); }
}
