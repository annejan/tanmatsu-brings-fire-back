// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// The scenes, second half: from the side-scrolling level to the electric calm.
#include "scenes.h"
static void plain(uint16_t* px, int x0, int y0, int w, int h) { (void)x0; (void)y0; (void)w; memset(px, 0, TW * (size_t)h * 2); }
static void block(float x, float y, float z, float sx, float sy, float sz, uint32_t rgb) { const m34 m = turn(V(x, y, z), 0, 0, 0, 1); r3_box(&m, sx, sy, sz, rgb); }

// 90 to 100 s: side-scrolling levels and a hidden key: a level as a thing on a table
static float ground_at(int c) { return c < 4 ? 0 : (float)((hash2(c / 3, 5) % 3)); }
static bool hole_at(int c) { return c > 6 && c % 9 == 5; }
void s_side(uint16_t* out, float t, float u, float n) {
    const float hx = u * 3.2f + 1, tilt = smooth(0, 3, u) * (1 - .55f * smooth(6.4f, 8, u)), keyx = 29.5f; const int c = floori(hx); float gy = ground_at(c); if (hole_at(c)) gy = ground_at(c - 1);
    const float f = hx - (float)c, nx = hole_at(c + 1) || hole_at(c) ? 1 : ground_at(c + 1) != gy ? .8f : .25f; const float hop = nx * 5.2f * f * (1 - f) + (gy) + mixf(0, (hole_at(c + 1) ? gy : ground_at(c + 1)) - gy, smooth(.35f, 1, f));
    r3_begin(V(hx + 1.5f - 4.2f * tilt, 3.2f + 2.6f * tilt, -8.5f + .6f * tilt), V(hx + 1.6f, 1.9f, 0), .05f * tilt, 262); const sky_t s = {0x281060, 0x8030a0, 0xff9070, 0xff9070, 0xc04890, .35f, 46, 34, 1, 1, 0}; sky_set(&s); r3_light(V(-.5f, .9f, -.7f), .5f, .7f); r3_fog(0xe07080, 18, 44);
    for (int i = c + 15; i >= c - 8; i--) {
        if (!hole_at(i)) { const float g = ground_at(i); block((float)i + .5f, g - 2.1f, 0, .5f, 1.9f, 1, i & 1 ? 0x8a4a3c : 0x7c4034); block((float)i + .5f, g - .12f, 0, .5f, .12f, 1.03f, i & 1 ? 0x58e070 : 0x48c860); }
        if (hash2(i, 9) % 5 == 0 && i > 5) { const float y = ground_at(i) + 3.2f, b = clampf((hx - (float)i) * 3, 0, 1); block((float)i + .5f, y + .4f * b * (1 - b) * 4, 0, .48f, .4f, .48f, 0xf0a030); if (b > 0) { const float a = b < 1 ? b : 1 + (hx - (float)i - .33f) * .8f; const m34 m = turn(V((float)i + .5f, y + 1 + a * 1.2f, 0), a * 8, 0, 0, .08f); if (a < 2.4f) vox(S_STAR, &m, 2, 0); } }
        if (hash2(i, 4) % 6 == 0 && i > 8 && !hole_at(i)) { const float gone = hx - (float)i; const m34 m = turn(V((float)i + .5f + .3f * sinx(t * 3), ground_at(i) + .45f, 0), PI, 0, 0, .075f); if (gone < 0) vox(S_BUG, &m, 4, 0); else if (gone < 2.5f) vox_burst(S_BUG, &m, gone * 2, i); }
    }
    for (int l = 0; l < 2; l++) for (int i = -7; i < 9; i++) { const float st = l ? 5.5f : 3.4f, x = (floorf(hx / st) + (float)i) * st; const int id = (int)(x / st) + l * 100; const float hh = (l ? 4.5f : 2.0f) * (.5f + rnd(id, 2)); block(x, hh - 3, l ? 15 : 8, st * .42f, hh, .8f, l ? 0xa04890 : 0x603088); }      // the far layers
    for (int i = -3; i < 5; i++) { const float x = (floorf(hx / 7) + (float)i) * 7; const float y = 5.6f + rnd((int)x, 3) * 1.6f; block(x, y, 5, 1.2f, .3f, .4f, 0xffffff); block(x + .2f, y + .4f, 5, .7f, .3f, .4f, 0xffffff); }
    const m34 m = turn(V(hx, hop + .6f, 0), .25f, 0, 0, .1f); vox(((int)(M.n * 16) & 1) && nx < .5f ? S_HERO : S_HERO2, &m, 4, 0);
    { const float d = hx - keyx; const v3 p = V(keyx, ground_at((int)keyx) + 1.6f + .2f * sinx(t * 3), 0); if (d > -14) { const m34 k = turn(d < 0 ? p : V(hx, hop + 2.0f + minf(d, 1), 0), t * 2, 0, 0, .13f); vox(S_KEY, &k, 3, 1); beams(k.t, 12, 3.2f, .16f, t, 0x605010); } }
    glow_set(21, 10); r3_draw(out, sky_back, NULL); if (u < .3f) white(out, 1 - u * 3.3f, 0xff9070); if (tilt < .15f) scan(out, .4f - tilt); if (n > 3.75f) white(out, (n - 3.75f) * 4, 0xffe060);
}

// 100 to 110 s: unlocking every secret mystery
void s_key(uint16_t* out, float t, float u, float n) {
    const float in = smooth(1.2f, 2.5f, u), rot = smooth(3.0f, 3.75f, u), open = smooth(4.4f, 8.2f, u); r3_begin(V(1.9f * (1 - in) - .4f * sinx(u * .5f), 2.6f + .3f * (1 - in), -8.6f + 1.2f * in + 3.6f * smooth(6, 10, u)), V(0, 2.5f, 0), .06f * (1 - in), 260); r3_light(V(-.5f, .7f, -.9f), .35f, .8f); r3_fog(0x080414, 10, 30);
    for (int i = -5; i <= 5; i++) for (int j = 0; j < 6; j++) { const v3 p[4] = {V((float)i * 2 - 1, 0, (float)j * 2 - 6), V((float)i * 2 + .96f, 0, (float)j * 2 - 6), V((float)i * 2 + .96f, 0, (float)j * 2 - 4.04f), V((float)i * 2 - 1, 0, (float)j * 2 - 4.04f)}; r3_lit(p, 4, (i ^ j) & 1 ? 0x3c2c60 : 0x2c2048); }
    const uint32_t gold = hue(t * .15f);
    if (open > 0) { const v3 b[4] = {V(-3, 0, 4), V(3, 0, 4), V(3, 6, 4), V(-3, 6, 4)}; show(X_TUNNEL, 1, t); static const float uv[8] = {0, SV, 1, SV, 1, 0, 0, 0}; r3_tex(b, uv, &live[1], 32, TEX_SOLID); static const uint8_t loot[7] = {S_HEART, S_STAR, S_CUP, S_CRYSTAL, S_BOLT, S_GHOST, S_BUG}; for (int i = 0; i < 14; i++) { const float a = clampf((u - 5.2f - .16f * (float)i) / 2.6f, 0, 1); if (a <= 0 || a >= 1) continue; const float s = (float)(i % 5 - 2); const m34 m = turn(V(s * (1 + a * 1.4f), 2.6f + 1.8f * sinx(a * PI) + rnd(i, 2) - .5f, 3.5f - 11 * a), t * 3 + (float)i, a * 3, 0, .085f); vox(loot[i % 7], &m, 3, 0); } }
    for (int s = -1; s <= 1; s += 2) for (int j = 0; j < 4; j++) { const float a = open * 1.75f * (float)s; float sn, cs; sincos_fast(a, &sn, &cs); const v3 hinge = V(3.0f * (float)s, 0, .3f), dx = V(-cs * (float)s, 0, sn * (float)s), k = V(sn, 0, cs); (void)k; const float y0 = (float)j * 1.5f, y1 = y0 + 1.46f; const v3 p[4] = {V(hinge.x, y0, hinge.z), mad(V(hinge.x, y0, hinge.z), dx, 2.98f), mad(V(hinge.x, y1, hinge.z), dx, 2.98f), V(hinge.x, y1, hinge.z)}; r3_lit(p, 4, j & 1 ? 0x7848c0 : 0x6840b0); r3_line(p[0], p[1], mulrgb(0xf71ff1, .4f + .5f * M.beat), .05f); }
    block(-4.0f, 3, .5f, 1, 3.4f, .7f, 0x403068); block(4.0f, 3, .5f, 1, 3.4f, .7f, 0x403068); block(0, 6.7f, .5f, 5, .6f, .8f, 0x503c80);
    if (open < .3f) { const m34 l = turn(V(0, 2.6f - open * 12, -.05f), 0, 0, 0, 1); r3_box(&l, .8f, .8f, .14f, 0xe0b040); const m34 h = turn(V(0, 2.6f - open * 12, -.2f), 0, 0, 0, 1); r3_box(&h, .1f, .3f, .03f, 0x201008); limb(V(-.5f, 3.3f - open * 12, -.05f), V(-.5f, 3.9f + .4f * rot - open * 12, -.05f), .11f, .11f, 0xb0b0c8); limb(V(-.5f, 3.9f + .4f * rot - open * 12, -.05f), V(.5f, 3.9f + .4f * rot - open * 12, -.05f), .11f, .11f, 0xb0b0c8); if (rot < .6f) limb(V(.5f, 3.9f - open * 12, -.05f), V(.5f, 3.3f - open * 12, -.05f), .11f, .11f, 0xb0b0c8); }
    if (u < 4.6f) { const float d = mixf(5, .75f, in * in); const m34 q = {V(0, 0, .16f), V(0, .16f, 0), V(-.16f, 0, 0), V(0, 2.6f, -d - .7f)}; float s, c; sincos_fast(rot * PI * .5f + (1 - in) * 9, &s, &c); const m34 k = {q.x, add(mul(q.y, c), mul(q.z, s)), add(mul(q.y, -s), mul(q.z, c)), q.t}; vox(S_KEY, &k, 2, .4f); }
    if (open > 0) { beams(V(0, 2.8f, 3.4f), 16, 13, .15f, t * .5f, mulrgb(gold, .30f * open + .15f * M.beat)); const v3 g[4] = {V(-3 * open, .02f, 0), V(3 * open, .02f, 0), V(5 * open, .02f, -6), V(-5 * open, .02f, -6)}; r3_glass(g, 4, mulrgb(gold, .3f), 0); }
    embers(V(0, 0, -2), 9, 6, 70, t * .5f, 0xffd838); glow_set(15, 13); r3_draw(out, plain, NULL); if (open > 0) shock(out, 200, 120, u - 4.4f, 26); if (u < .3f) white(out, 1 - u * 3.3f, 0xffe060); if (n > 3.6f) white(out, (n - 3.6f) * 2.5f, 0xffffff);
}

// 110 to 120 s: save points glowing like a distant star, and back to where we are
static void spin_warp(float x, float y, float* u, float* v, void* a) { const float k = *(float*)a, dx = x - 200, dy = y - 120, d2 = dx * dx + dy * dy, w = k * 9000 / (d2 + 3500); float s, c; sincos_fast(w, &s, &c); *u = 200 + dx * c - dy * s; *v = 120 + dx * s + dy * c; }
void s_save(uint16_t* out, float t, float u, float n) {
    const float back = smooth(1.4f, 6.4f, u), d = 3.6f + 90 * back * back, warp_ = smooth(6.2f, 8, u); r3_begin(V(sinx(u * .4f) * d, .8f + 6 * back, -cosx(u * .4f) * d), V(0, .4f, 0), .3f * sinx(u * .3f), 250); sky_t s = night; s.hor = 0x180c40; s.mid = 0x0a0624; s.gnd0 = 0x180c40; s.gnd1 = 0x04020c; sky_set(&s); r3_light(V(-.4f, .8f, -.6f), .5f, .7f); r3_fog(0, 200, 700);
    stars(230, 1.5f, .6f);
    if (warp_ < .9f) {
        const m34 m = turn(V(0, 1.0f + .12f * sinx(t * 2), 0), t * 1.3f, 0, 0, .15f * (1 + .1f * M.beat)); vox(S_CRYSTAL, &m, 3, .3f); for (int i = 0; i < 3; i++) { const float y = fractf(u * .4f + (float)i / 3), r = 1.1f - .25f * y; v3 a = V(r, y * 2.4f, 0); for (int j = 1; j <= 14; j++) { float sn, cs; sincos_fast((float)j * 2 * PI / 14, &sn, &cs); const v3 b = V(r * cs, y * 2.4f, r * sn); r3_line(a, b, mulrgb(0x38e8ff, 1 - y), .05f); a = b; } }
        for (int i = 0; i < 6; i++) for (int j = 0; j < 6; j++) { const float X = (float)(i - 3) * 1.1f, Z = (float)(j - 3) * 1.1f; if ((X + .5f) * (X + .5f) + (Z + .5f) * (Z + .5f) > 10) continue; block(X + .55f, -.2f, Z + .55f, .53f, .2f, .53f, (i ^ j) & 1 ? 0x584898 : 0x403478); } const m34 h = turn(V(-1.5f, .72f, -.9f), .6f, 0, 0, .1f); vox((int)(M.n * 4) & 1 ? S_HERO : S_HERO2, &h, 4, 0);
        beams(V(0, 1, 0), 8, 2.5f + 34 * back, .05f, t * .2f, mulrgb(0x2090c0, .3f + .3f * M.beat)); r3_dot(V(0, 1, 0), 0x80f0ff, .3f + 1.6f * back);
        for (int i = 0; i < 26; i++) { const float a = rnd(i, 21) * 2 * PI, r = 14 + 70 * rnd(i, 22); const v3 p = V(r * cosx(a), (rnd(i, 23) - .5f) * 40, r * sinx(a)); r3_dot(p, hue(rnd(i, 24)), 1.1f * back * (1 + .5f * M.beat)); if (back > .4f && i % 2 == 0) { const float a2 = rnd(i + 1, 21) * 2 * PI, r2 = 14 + 70 * rnd(i + 1, 22); r3_wire(p, V(r2 * cosx(a2), (rnd(i + 1, 23) - .5f) * 40, r2 * sinx(a2)), mulrgb(0x4060c0, .6f * (back - .4f)), 1); } }        // other save points: a map of stars
    }
    if (warp_ > 0) for (int i = 0; i < 260; i++) { const float a = rnd(i, 1) * 2 * PI, r = 1.5f + 16 * rnd(i, 2), z = 70 * fractf(rnd(i, 3) - u * (.7f + rnd(i, 4))) + 1; const v3 p = mad(mad(mad(cam.eye, cam.ax, r * cosx(a)), cam.ay, r * sinx(a)), cam.az, z); r3_line(p, mad(p, cam.az, 1 + 9 * warp_), mulrgb(i % 3 ? 0xa0c0ff : 0xff80e0, warp_), .05f); }
    glow_set(12, 14); r3_draw(out, sky_back, NULL); if (warp_ > 0) { float k = 1.6f * warp_ * warp_; warp(out, spin_warp, &k); } if (u < .4f) white(out, 1 - u * 2.5f, 0xffffff); if (n > 3.7f) white(out, (n - 3.7f) * 3.3f, 0xa0c0ff);
}

// 120 to 130 s: the ghost is awake: now it comes after us, down the tube
static void pipe_(float z, float r, int n, uint32_t a, uint32_t b, float tw) {
    const float st = 2.4f; const int k0 = floori(z / st); v3 last[13]; const int N = 10;
    for (int k = 0; k < n; k++) { const float zz = (float)(k0 + k) * st; v3 now[13]; const float cx = 3.4f * sinx(zz * .06f), cy = 2.2f * sinx(zz * .083f + 1), rr = r * (1 + .12f * sinx(zz * .4f + M.n * 6) * (.4f + M.beat)); for (int i = 0; i <= N; i++) { float s, c; sincos_fast((float)i * 2 * PI / (float)N + zz * tw, &s, &c); now[i] = V(cx + rr * c, cy + rr * s, zz); }
        if (k) for (int i = 0; i < N; i++) { const v3 p[4] = {last[i], last[i + 1], now[i + 1], now[i]}; const bool lit = hash2(i, k0 + k) % 7 == 0; r3_face(p, 4, lit ? mixrgb(0x100424, (i & 1) ? a : b, .25f + .5f * M.beat) : ((i + k0 + k) & 1) ? 0x14062c : 0x0c0320); r3_line(now[i], now[i + 1], mulrgb(a, .7f), .05f); r3_line(last[i], now[i], mulrgb(b, .55f), .04f); } memcpy(last, now, sizeof last); }
}
static v3 pipe_mid(float z) { return V(3.4f * sinx(z * .06f), 2.2f * sinx(z * .083f + 1), z); }
void s_chase(uint16_t* out, float t, float u, float n) {
    const bool brk = n >= 3; const float z = 200 + u * 10; const v3 e = pipe_mid(z), f = pipe_mid(z + 5); r3_begin(e, f, u * .35f, brk ? 170 : 215); sky_t s = night; sky_set(&s); r3_fog(0x180440, 10, 44); r3_light(V(0, .4f, -1), .6f, .6f); pipe_(z - 1, 3.0f, 21, brk ? 0xff7a18 : 0xff30c0, brk ? 0xff3010 : 0x3080ff, .05f);
    for (int i = 0; i < 9; i++) { const float dz = 5 + (float)i * 4 - fractf(z / 4) * 4; const v3 p = pipe_mid(z + dz); r3_dot(V(p.x, p.y - 1.4f, p.z), 0xffe0a0, .15f); }
    { const v3 p = pipe_mid(z + 5.6f + .8f * sinx(u)), hx = V(1.0f * sinx(u * 1.9f), -.9f, 0); const m34 h = turn(add(p, hx), PI + .5f, 0, .2f * sinx(u * 3), .1f); vox((int)(M.n * 16) & 1 ? S_HERO : S_HERO2, &h, 4, 0); }
    for (int i = 0; i < 4; i++) { const float d = 8.5f + 1.6f * (float)i - (brk ? 4.0f * smooth(3, 4, n) : 0) + 1.2f * sinx(u * 1.3f + (float)i); const v3 p = pipe_mid(z + d); float sn, cs; sincos_fast(u * 1.1f + (float)i * PI / 2, &sn, &cs); ghost(V(p.x + 1.7f * cs, p.y + 1.7f * sn, p.z), .3f * sinx(u * 2 + (float)i), .125f, t + (float)i, hue(.05f + .24f * (float)i)); }
    beams(pipe_mid(z + 40), 10, 16, .16f, u, mulrgb(brk ? 0x803010 : 0x301060, .7f + M.beat)); glow_set(12, 14); r3_draw(out, sky_back, NULL); if (u < .35f) white(out, 1 - u * 3, 0xa0c0ff); if (brk) { const float w = (n - 3) * BAR; tear(out, .5f * M.mid, (int)(t * 18)); split(out, (int)(4 * M.high)); if (w > 2) white(out, (w - 2) * 2, 0xffc060); }
}

// 130 to 135 s: a ring of fire and badges
void s_ring(uint16_t* out, float t, float u, float n) {
    r3_begin(V(.8f * sinx(u), 2.0f + .7f * sinx(u * .7f), -6.8f + .5f * M.beat), V(0, 1.75f, 0), .1f * sinx(u * .8f), 235); sky_t s = hell; s.fire = 70 + 40 * M.beat; s.sun_r = 0; sky_set(&s); r3_fog(0x701808, 11, 46); r3_light(V(.1f, .3f, -1), .65f, .6f); static const uint8_t what[3] = {X_FIRE, X_HEART, X_PLASMA}; const int up = (int)(t * 30) % 3; show(what[up], up, t); fire_step(.85f + .15f * M.low, .3f * sinx(u * 2)); grid(1.6f, -.6f, 44, mulrgb(0xff5010, .7f + .6f * M.beat), .04f);
    const float spin = u * .8f + .5f * smooth(0, 1, fractf(n * 2)); for (int i = 0; i < 6; i++) { const float a = (float)i * PI / 3 + spin; float sn, cs; sincos_fast(a, &sn, &cs); const v3 p = V(3.0f * sn, 1.75f + .5f * sinx(a * 2 + u * 2), -2.6f * cs + .8f); const m34 m = turn(p, -.6f * sn, -.05f, .08f * sinx(u * 2 + (float)i), .8f); badge(&m, &live[i % 3], 32); for (int k = 0; k < 2; k++) flame(V(p.x + .3f * (float)(k * 2 - 1), p.y + .75f, p.z + .12f), .9f, 1.2f + .5f * M.beat, 26); }
    const m34 h = turn(V(0, 1.9f, .8f), t * 1.6f, 0, 0, .125f * (1 + .35f * M.beat)); vox(S_HEART, &h, 4, 1); embers(V(0, -.5f, .5f), 9, 6, 150, t, 0xff5010); beams(V(0, 1.9f, 2.2f), 14, 13, .12f, -t * .4f, mulrgb(0x401408, .7f + M.beat)); glow_set(16, 13); r3_draw(out, sky_back, NULL); if (u < .45f) white(out, 1 - u * 2.3f, 0xffd090); shock(out, 200, 110, u, 40);
}

// 135 to 140 s: the track rolls round itself
void s_loop(uint16_t* out, float t, float u, float n) {
    const float z = 140 + u * 24; const v3 e = track_at(z, .8f * sinx(u), 2.7f, 1), k = track_at(z + 9, 0, .8f, 1); float roll = (z + 3) * .045f; r3_begin(e, k, roll, 200); sky_t s = {0x030218, 0x080640, 0x301080, 0x301080, 0x040214, 0, 0, 0, 0, 0, 0}; sky_set(&s); stars(160, 1.4f, .3f); r3_fog(0x2820a0, 30, 100); r3_light(V(-.3f, .8f, -.5f), .7f, .5f); show(X_PLASMA, 0, t); fire_step(.92f, 0); track(z, 34, 1, 0x30e8ff, 0xffd838); rider(z + 6.2f, .8f * sinx(u * 1.6f), 1, t, 0);
    static const uint8_t foe[4] = {S_GHOST, S_BUG, S_STAR, S_HEART}; for (int i = 0; i < 8; i++) { const float d = 60 * fractf((float)i / 8 - u * .16f) + 7; runner(z + d, (i & 1 ? 1.2f : -1.2f), 1, t, foe[i & 3], .09f); }
    for (int i = 0; i < 40; i++) { const float d = fractf(rnd(i, 1) - u * (1.2f + rnd(i, 2))) * 44; const v3 a = track_at(z + d, (rnd(i, 3) - .5f) * 18, (rnd(i, 4) - .5f) * 14, 1); r3_line(a, add(a, V(0, 0, 2.6f)), i & 1 ? 0x3050c0 : 0x8030a0, .05f); } glow_set(14, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .8f - u * 4, 0x30e8ff); (void)n;
}

// 140 to 145 s: a wall of memories
void s_wall(uint16_t* out, float t, float u, float n) {
    static const uint8_t what[12] = {X_BALL, X_COPPER, X_BUGS, X_PLAT, X_ROTO, X_CUBE, X_BRICK, X_TUNNEL, X_MAZE, X_TWIST, X_PLASMA, X_HEART}; const int k = (int)(n * 2), up = (int)(t * 30) & 3; show(what[(up + k * 4 + (k & 1)) % 12], up, t);
    const float pull = smooth(0, 4.5f, u); r3_begin(V(4.6f * sinx(u * .5f - .9f), .6f * sinx(u * .7f), -4.2f - 5.8f * pull), V(.6f * sinx(u * .4f), 0, 0), .12f * sinx(u * .5f), 250); r3_light(V(-.3f, .6f, -1), .6f, .6f); r3_fog(0x08021c, 12, 26); sky_t s = night; s.hor = 0x3c1070; sky_set(&s);
    for (int j = -2; j <= 2; j++) for (int i = -4; i <= 4; i++) { const float d = sqrtf((float)(i * i + j * j)), w = sinx(d * .9f - u * 5), f = smooth(0, 1, n * 4 - floorf(n * 4) + 0); (void)f; const int id = (i + 8 + (j + 2) * 3 + k) & 3; const float flip = ((i + j + 16 + k) % 4 == 0) ? smooth(0, .5f, fractf(n * 2)) * 2 * PI : 0; const m34 m = turn(V((float)i * 2.35f, (float)j * 2.6f, .6f * w + .02f * d * d), flip + .15f * w, .12f * w, 0, 1.04f); badge(&m, &live[id], 32); }
    embers(V(0, -5, -1.5f), 14, 10, 60, t, 0xf71ff1); glow_set(17, 12); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .8f - u * 4, 0xffffff); if (fractf(n * 2) < .1f) split(out, 4);
}

// 145 to 150 s: a storm over the wasteland
void s_storm(uint16_t* out, float t, float u, float n) {
    const float z = 500 + u * 8, li = M.mid > .72f ? M.mid : 0; r3_begin(V(2 * sinx(u * .6f), 2.6f + .5f * sinx(u), z), V(.5f * sinx(u * .5f), 5.0f, z + 14), .07f * sinx(u * .8f), 220); sky_t s = {0x080414, 0x1c0c30, 0x60204c, 0x280c28, 0x080210, 0, 0, 0, 0, 0, 30 + 20 * M.beat}; if (li > 0) { s.top = mixrgb(s.top, 0xa090ff, .5f * li); s.mid = mixrgb(s.mid, 0xa090ff, .4f * li); } sky_set(&s); fire_step(.75f, .6f); r3_fog(0x481838, 24, 76); r3_light(V(.3f, .8f, -.4f), .35f + .5f * li, .7f);
    canyon(z - 2, z + 58, 3, 2.3f, 0x2a1030, mulrgb(0xff5030, .3f + .5f * M.beat), .3f); grid(2.4f, 0, 60, mulrgb(0xff4060, .4f + .4f * M.beat), .04f); show(X_NOISE, 1, t); show(X_HEART, 0, t);
    const float mz = 556; const m34 m = turn(V(0, 7.0f + .3f * sinx(u), mz), .5f * sinx(u * .5f), -.12f, .06f * sinx(u * .8f), 6.2f); badge(&m, &live[n > 1 ? 0 : 1], 32); burning(V(0, 0, mz), 5.5f, 5, t, 24); beams(V(0, 7, mz + 3), 14, 40, .1f, t * .3f, mulrgb(0x401020, .6f + M.beat));
    if (li > 0) for (int b = 0; b < 2; b++) { const int sd = (int)(t * 7) * 3 + b; v3 p = V((rnd(sd, 1) - .5f) * 44, 26, z + 34 + 16 * rnd(sd, 2)); const float tx = p.x + (rnd(sd, 3) - .5f) * 16; for (int i = 1; i <= 9; i++) { const v3 q = V(mixf(p.x, tx, .25f) + (rnd(sd, i + 5) - .5f) * 5, 26 - 2.9f * (float)i, p.z); r3_line(p, q, 0xe0d0ff, .3f); if (i % 3 == 0) r3_line(q, V(q.x + (rnd(sd, i + 30) - .5f) * 9, q.y - 4, q.z), 0x9080ff, .15f); p = q; } }
    for (int i = 0; i < 150; i++) { const float x = (rnd(i, 1) - .5f) * 30, zz = z + 2 + 26 * rnd(i, 2), y = fractf(rnd(i, 3) - t * (1.6f + .6f * rnd(i, 4))) * 14; r3_line(V(x, y, zz), V(x - .16f, y + .8f, zz), 0x483878, .03f); }
    glow_set(14, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .7f - u * 4, 0xff5030); if (n > 1.75f) { mosaic(out, 1 + (int)((n - 1.75f) * 60), false); white(out, (n - 1.75f) * 3, 0); }
}

// 150 to 155 s: no more cables trailing on the floor
void s_cable(uint16_t* out, float t, float u, float n) {
    const float gone = smooth(1.2f, 4.6f, u); r3_begin(V(-1.6f + .5f * u, 3.6f - .35f * u, -5.6f + .15f * u), V(.1f, .5f + .1f * u, 0), .03f, 270); r3_light(V(-.5f, .9f, -.6f), .38f, .75f); r3_fog(0x07040e, 8, 18);
    for (int i = -8; i < 8; i++) for (int j = 0; j < 5; j++) { const v3 p[4] = {V((float)i * .8f, 0, (float)j * 2 - 6), V((float)i * .8f + .78f, 0, (float)j * 2 - 6), V((float)i * .8f + .78f, 0, (float)j * 2 - 4), V((float)i * .8f, 0, (float)j * 2 - 4)}; r3_lit(p, 4, mulrgb(0x6c4840, .8f + .35f * rnd(i, j))); }
    { const v3 p[4] = {V(-12, 0, 4), V(12, 0, 4), V(12, 6, 4), V(-12, 6, 4)}; r3_lit(p, 4, 0x443468); }
    static const uint32_t col[9] = {0x202028, 0x302830, 0xd03030, 0xe0d8d0, 0xe0c030, 0x202028, 0x3060c0, 0x383840, 0x202028};
    for (int k = 0; k < 9; k++) {       // each runs from the left wall over the floor, and is pulled back there
        const float a0 = rnd(k, 1) * 6, lim = 1 - clampf(gone * 1.5f - .06f * (float)k, 0, 1); if (lim <= 0) continue; v3 last = V(-6.5f, .06f, -2.4f + .62f * (float)k); const int N = 18;
        for (int i = 1; i <= N; i++) { const float q = (float)i / N; if (q > lim) { r3_dot(last, 0xffe080, .1f); m34 m = turn(last, 0, 0, 0, 1); r3_box(&m, .16f, .09f, .1f, 0x303038); break; } const float wig = .55f * sinx(q * (7 + 3 * rnd(k, 2)) + a0 + gone * 4 * q); const v3 p = V(-6.5f + 11 * q, .06f + .22f * maxf(0, sinx(q * 14 + a0)) * (rnd(k, 3) > .5f), -2.4f + .62f * (float)k * (1 - .5f * q) + wig * (.4f + q)); limb(last, p, .055f, .055f, col[k]); last = p; }
    }
    show(gone > .8f ? X_HEART : X_BOOT, 0, t); if (gone <= .8f) show(X_NOISE, 0, t * .1f); const float up = smooth(2.6f, 4.8f, u); const m34 m = turn(V(.9f, .12f + 1.45f * up + .05f * sinx(t * 2) * up, -.6f), .35f - .5f * up, 1.45f * (1 - up) - .05f, .1f, .95f); badge(&m, &live[0], 30); if (up > 0) beams(V(.9f, 1.6f, .2f), 12, 6, .12f, t * .3f, mulrgb(0x301850, up));
    for (int i = 0; i < 90; i++) r3_dot(V((rnd(i, 1) - .5f) * 9, 4 * fractf(rnd(i, 2) + t * .02f), (rnd(i, 3) - .6f) * 7), 0x504840, .016f); glow_set(14, 12); r3_draw(out, plain, NULL); white(out, 1 - u * 1.2f, 0); if (n > 1.85f) white(out, (n - 1.85f) * 6, 0xffffff);
}

// 155 to 162 s: a thousand different doors
void s_doors(uint16_t* out, float t, float u, float n) {
    static const uint8_t what[11] = {X_PLASMA, X_TUNNEL, X_PLAT, X_ROTO, X_FIRE, X_BUGS, X_COPPER, X_MAZE, X_BALL, X_TWIST, X_BRICK}; const float z = u * 5.2f + .1f * u * u; const int up = (int)(t * 30) & 3, k0 = floori(z / 3.2f);
    r3_begin(V(.35f * sinx(u * .9f), 1.55f + .1f * sinx(u * 2), z), V(.5f * sinx(u * .9f + .7f), 1.5f, z + 6), .09f * sinx(u * .6f), 190); r3_light(V(0, .8f, -.5f), .55f, .4f); r3_fog(0x0a0418, 9, 40); show(what[(k0 + up) % 11], up, t); if (what[(k0 + up) % 11] == X_FIRE) fire_step(.9f, 0);
    for (int k = k0 + 11; k >= k0 - 1; k--) {
        const float a = (float)k * 3.2f, b = a + 3.2f; const uint32_t w = k & 1 ? 0x402c70 : 0x382664; const v3 fl[4] = {V(-1.8f, 0, a), V(1.8f, 0, a), V(1.8f, 0, b), V(-1.8f, 0, b)}, ce[4] = {V(-1.8f, 3.2f, a), V(1.8f, 3.2f, a), V(1.8f, 3.2f, b), V(-1.8f, 3.2f, b)}; r3_face(fl, 4, k & 1 ? 0x24143c : 0x180c2c); r3_face(ce, 4, 0x140a24); r3_line(V(-.5f, 3.18f, a + .8f), V(-.5f, 3.18f, b - .8f), mulrgb(0xf0e0ff, .6f + .5f * M.beat), .1f); r3_line(V(.5f, 3.18f, a + .8f), V(.5f, 3.18f, b - .8f), mulrgb(0xf0e0ff, .6f + .5f * M.beat), .1f);
        for (int s = -1; s <= 1; s += 2) {
            const float x = 1.8f * (float)s, d0 = a + .85f, d1 = a + 2.35f; const v3 p1[4] = {V(x, 0, a), V(x, 0, d0), V(x, 3.2f, d0), V(x, 3.2f, a)}, p2[4] = {V(x, 0, d1), V(x, 0, b), V(x, 3.2f, b), V(x, 3.2f, d1)}, p3[4] = {V(x, 2.5f, d0), V(x, 2.5f, d1), V(x, 3.2f, d1), V(x, 3.2f, d0)}; r3_lit(p1, 4, w); r3_lit(p2, 4, w); r3_lit(p3, 4, w);
            const int id = (k * 2 + (s > 0)) & 3; const float op = smooth(11, 4.5f, a - z) * 2.75f; const uint32_t c = hue((float)((k * 2 + (s > 0)) % 9) / 9); const float far = x + .45f * (float)s; const v3 in[4] = {V(far, 2.6f, s > 0 ? d1 + .5f : d0 - .5f), V(far, 2.6f, s > 0 ? d0 - .5f : d1 + .5f), V(far, -.1f, s > 0 ? d0 - .5f : d1 + .5f), V(far, -.1f, s > 0 ? d1 + .5f : d0 - .5f)}; static const float uv[8] = {.1f, 0, .9f, 0, .9f, SV, .1f, SV}; if (op > .02f) r3_tex(in, uv, &live[id], 32, TEX_SOLID);
            float sn, cs; sincos_fast(op, &sn, &cs); const v3 e = V(x - 1.5f * sn * (float)s, 0, d1 - 1.5f * cs); const v3 d[4] = {V(x, 0, d1), e, V(e.x, 2.5f, e.z), V(x, 2.5f, d1)}; r3_lit(d, 4, c); r3_line(V(x, 0, d0), V(x, 2.5f, d0), c, .06f); r3_line(V(x, 2.5f, d0), V(x, 2.5f, d1), c, .06f); r3_line(V(x, 0, d1), V(x, 2.5f, d1), c, .06f); r3_dot(V(e.x, 1.2f, e.z), 0xffe080, .07f);
            if (op > .1f) { const v3 g[4] = {V(x, .02f, d0), V(x, .02f, d1), V(x - 1.5f * (float)s, .02f, d1 + .3f), V(x - 1.5f * (float)s, .02f, d0 - .3f)}; r3_glass(g, 4, mulrgb(c, .22f), 0); }
        }
    }
    beams(V(0, 1.6f, z + 36), 12, 9, .14f, u * .6f, mulrgb(0x6040a0, .5f + .5f * M.mid)); glow_set(17, 12); r3_draw(out, sky_back, NULL); if (u < .35f) white(out, 1 - u * 3, 0xffffff); (void)n;
}

// 162 to 167 s: the arcade buzz
void s_arcade(uint16_t* out, float t, float u, float n) {
    static const uint8_t what[4] = {X_BUGS, X_MAZE, X_BRICK, X_PLAT}; const int up = (int)(t * 30) & 3; show(what[up], up, t); const float z = u * 2.1f - 1; r3_begin(V(-.2f + .5f * sinx(u * .7f), 1.9f, z), V(1.5f * sinx(u * .55f), 1.75f, z + 5), .04f * sinx(u), 220); r3_light(V(0, .7f, -.7f), .35f, .5f); r3_fog(0x0c0420, 8, 26); sky_t s = night; sky_set(&s);
    static const uint32_t c[5] = {0xc02060, 0x2060c0, 0x20a070, 0xc07020, 0x8030c0};
    for (int k = floori(z / 1.6f) + 11; k >= floori(z / 1.6f) - 1; k--) for (int sd = -1; sd <= 1; sd += 2) { const float gz = (float)k * 1.6f; const int id = (k * 2 + (sd > 0) + 40); const m34 m = turn(V(2.2f * (float)sd, 0, gz), PI / 2 * (float)sd, 0, 0, 1); cabinet(&m, &live[id & 3], c[id % 5]); }
    for (int k = floori(z / 2) - 1; k < floori(z / 2) + 14; k++) for (int i = -3; i < 3; i++) { const v3 p[4] = {V((float)i, 0, (float)k * 2), V((float)i + 1, 0, (float)k * 2), V((float)i + 1, 0, (float)k * 2 + 2), V((float)i, 0, (float)k * 2 + 2)}; r3_face(p, 4, (i ^ k) & 1 ? 0x1c0c38 : 0x100620); }
    static const uint32_t ne[3] = {0xff30a0, 0x30e8ff, 0xffd838}; for (int i = 0; i < 3; i++) for (int sd = -1; sd <= 1; sd += 2) { const float b = i == 0 ? (rnd((int)(t * 20), 3) > .2f ? 1 : .3f) : 1; r3_line(V(2.95f * (float)sd, 3.5f + .3f * (float)i, z - 1), V(2.95f * (float)sd, 3.5f + .3f * (float)i, z + 26), mulrgb(ne[i], b * (.7f + .5f * M.mid)), .07f); }
    { const float gx = .3f * sinx(u * 1.4f); const m34 h = turn(V(gx, .72f, z + 5.5f), PI + .4f, 0, 0, .1f); vox((int)(M.n * 8) & 1 ? S_HERO : S_HERO2, &h, 4, 0); } glow_set(14, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .8f - u * 4, 0xffffff); if (t > 163 && t < 164.4f) split(out, 2 + ((int)(t * 30) & 1) * 2); (void)n;
}

// 167 to 170 s: to the way it was: old effects, dot by dot
static void zoom_warp(float x, float y, float* u, float* v, void* a) { const float k = *(float*)a; *u = 200 + (x - 200) * k; *v = 120 + (y - 120) * k; }
void s_was(uint16_t* out, float t, float u, float n) {
    static const uint8_t what[6] = {X_COPPER, X_BALL, X_TWIST, X_ROTO, X_TUNNEL, X_PLASMA}; const float q = u / (BEAT * .92f); const int k = (int)q > 5 ? 5 : (int)q; fx(what[k], wide, 200, 200, 120, t); r3_begin(V(0, 0, 0), V(0, 0, 1), 0, 240); glow_set(22, 9); r3_draw(out, wide_back, NULL); scan(out, .5f); float z = 1 - .35f * maxf(0, .3f - fractf(q)); warp(out, zoom_warp, &z); if (fractf(q) < .12f) white(out, .5f, 0xffffff); if (u > 2.4f) white(out, (u - 2.4f) * 1.6f, 0xffc060); (void)n;
}

// 170 to 175 s: the name, in burning blocks
void s_name(uint16_t* out, float t, float u, float n) {
    const float land = smooth(0, .8f, u), a = -.5f + .2f * u; r3_begin(V(sinx(a) * 8.6f, 1.2f + .35f * u, -cosx(a) * 8.6f + .4f * M.beat), V(0, 2.0f, 0), .06f * sinx(u * .9f), 235); sky_t s = hell; s.fire = 74 + 46 * M.beat; s.sun_r = 0; sky_set(&s); fire_step(.88f + .12f * M.low, .2f * sinx(t)); r3_fog(0x701808, 12, 50); r3_light(V(.1f, .1f, -1), .6f, .6f); grid(1.6f, 0, 44, mulrgb(0xff5010, .7f + .6f * M.beat), .04f);
    const m34 m = turn(V(0, 1.75f + .1f * M.beat, 0), .1f * sinx(u), 0, 0, .23f); letters("TANMATSU", &m, mixrgb(0x2060ff, 0x31d0ff, .3f + .7f * M.beat), 0, 1 - land); for (int i = 0; i < 9; i++) flame(V(-4.4f + 1.1f * (float)i, 2.2f, .35f), 1.7f, 1.5f + .9f * M.beat, 28); for (int i = 0; i < 8; i++) flame(V(-4.0f + 1.15f * (float)i, -.05f, .5f), 1.7f, 1.5f + .5f * M.beat, 24);
    static const uint8_t w[4] = {S_HEART, S_GHOST, S_STAR, S_CUP}; for (int i = 0; i < 4; i++) { const float b = maxf(0, u - .625f * (float)(i + 1)); if (b <= 0) continue; const m34 q = turn(V(-3.6f + 2.4f * (float)i, 4.6f + .5f * sinx(t * 2 + (float)i) + 3 * maxf(0, .4f - b), 0), t * 2, 0, 0, .1f); vox(w[i], &q, 3, 0); burst(q.t, b, 3, hue((float)i * .25f), i * 7); }
    embers(V(0, 0, 0), 13, 7, 190, t, 0xff5010); beams(V(0, 2, 2), 16, 15, .11f, t * .35f, mulrgb(0x481808, .7f + M.beat)); glow_set(16, 13); r3_draw(out, sky_back, NULL); if (u < .45f) white(out, 1 - u * 2.3f, 0xffd090); shock(out, 200, 120, u, 46); (void)n;
}

// 175 to 180 s: everybody runs
void s_parade(uint16_t* out, float t, float u, float n) {
    const float z = 420 + u * 13, bk = z + 16; const v3 e = track_at(bk, 1.6f * sinx(u * .9f), 4.4f + 1.2f * sinx(u * .7f), 0); r3_begin(e, track_at(z + 2, 0, .4f, 0), .06f * sinx(u), 235); sky_t s = dusk; s.sun_yaw = PI; s.sun_r = 84 + 10 * M.beat; s.sun_y = 30; s.fire = 20 + 22 * M.beat; sky_set(&s); fire_step(.92f, 0); r3_fog(0xe03c90, 26, 80); r3_light(V(-.3f, .8f, .5f), .75f, .5f); show(X_HEART, 0, t); track(z - 45, 28, 0, 0xff30c0, 0x30e8ff); 
    static const uint8_t who[9] = {S_GHOST, S_HERO, S_BUG, S_HEART, S_STAR, S_KEY, S_CRYSTAL, S_CUP, S_BOLT}; for (int i = 0; i < 9; i++) { const float zz = z + 6.5f - 2.0f * (float)i + .6f * sinx(u * 2 + (float)i), side = i == 0 ? .2f : (i & 1 ? 1.25f : -1.25f); const float hop = fabsf(sinx((M.n * 4 + .25f * (float)i) * PI)) * .55f; const v3 p = track_at(zz, side, .75f + hop, 0); const m34 m = turn(p, .15f * sinx(t * 4 + (float)i), 0, .12f * sinx(t * 8 + (float)i), i == 0 ? .1f : .088f); vox(who[i] == S_HERO && ((int)(M.n * 16) & 1) ? S_HERO2 : who[i], &m, 4, 0); }
    { const v3 p = track_at(z + 8.8f, -.6f, 1.6f + .15f * sinx(t * 5), 0); const m34 m = turn(p, PI + .3f * sinx(u * 2), 0, .15f * sinx(t * 3), .55f); badge(&m, &live[0], 32); } for (int i = 0; i < 6; i++) { const float at0 = (float)(i) * BEAT * 1.33f; burst(V(e.x + (rnd(i, 5) - .5f) * 32, 13 + 6 * rnd(i, 6), z - 24), u - at0, 8, hue(rnd(i, 7)), i * 5); }
    glow_set(15, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .8f - u * 4, 0xff30c0); (void)n;
}

// 180 to 185 s: held high
void s_hold(uint16_t* out, float t, float u, float n) {
    static const uint8_t what[8] = {X_HEART, X_FIRE, X_BUGS, X_PLASMA, X_PLAT, X_BALL, X_ROTO, X_HEART}; const int k = (int)(n * 4) & 7; show(what[k], 0, t); const float sp = smooth(.1f, 1.5f, u) * 2 * PI; r3_begin(V(sinx(sp * 1 + .5f) * 4.6f, -.7f + .3f * sinx(u), -cosx(sp + .5f) * 4.6f), V(0, .25f, 0), .06f * sinx(u), 235); sky_t s = {0x100430, 0x502090, 0xffa040, 0x601850, 0x100420, 0, 0, 0, 0, 0, 40 + 30 * M.beat}; sky_set(&s); fire_step(.9f, 0); r3_light(sub(cam.eye, V(0, -3, 0)), .5f, .55f); r3_tint = mixrgb(hue(t * .3f), 0xffffff, .5f); r3_tintk = .08f + .16f * M.beat;
    const m34 m = turn(V(0, .3f + .08f * M.beat, 0), .15f * sinx(u), -.1f, .07f * sinx(u * 1.4f), 1.05f); badge(&m, &live[0], 32); hand(&m, 1, M.beat, 0xd89878); hand(&m, -1, M.half, 0xd89878); r3_tintk = 0; beams(V(0, .5f, 0), 18, 14, .1f, t * .4f, mulrgb(hue(t * .2f), .18f + .2f * M.beat)); for (int i = 0; i < 9; i++) { const float at0 = (float)i * BEAT * .9f, a = rnd(i, 3) * 6.28f; burst(V(11 * cosx(a), 4 + 4 * rnd(i, 4), 11 * sinx(a)), u - at0, 6, hue(rnd(i, 7)), i * 5 + 100); }
    embers(V(0, -2.5f, 0), 8, 7, 110, t, 0xffb040); glow_set(16, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .8f - u * 4, 0xffffff); if (fractf(n * 4) < .16f) split(out, 3);
}

// 185 to 190 s: the wasteland blooms: the boot picture's land, with all its colours
void s_bloom(uint16_t* out, float t, float u, float n) {
    const float z = 700 + u * 15, g = smooth(0, 2.2f, u); r3_begin(V(2.4f * sinx(u * .8f), 3.6f + 2 * smooth(3, 5, u), z), V(1.5f * sinx(u * .8f + .8f), 3.4f, z + 10), .12f * sinx(u * .8f + 1), 215); const sky_t dead = {0x02040e, 0x06182c, 0x1c7060, 0x0a2c30, 0x020a10, 0, 30, 46, .8f, 1, 0}; sky_t s = sky_mix(&dead, &dusk, g); s.sun_r = 60 + 44 * g + 10 * M.beat; sky_set(&s); r3_fog(s.hor, 22, 66); r3_light(V(-.3f, .7f, -.5f), .7f, .7f);
    canyon(z - 2, z + 60, 2, 2.3f, mixrgb(0x0c3440, 0x4a1090, g), mulrgb(mixrgb(0x30ffb0, C_CYAN, g), .5f + .6f * M.beat), .7f); grid(1.2f, 0, 60, mulrgb(mixrgb(0x20c090, C_PINK, g), .8f + .5f * M.beat), .035f);
    for (int i = 0; i < 12; i++) { const float pz = (floorf(z / 9) + (float)(i / 2)) * 9 + 5; const float up = smooth(40, 14, pz - z) * g; if (up > .05f) palm(V(i & 1 ? 4.4f : -4.4f, 0, pz), 4.8f * up, .5f * sinx(pz + u)); } for (int i = 0; i < 8; i++) burst(V((rnd(i, 5) - .5f) * 38, 15 + 8 * rnd(i, 6), z + 40), u - 1.25f - (float)i * BEAT * .75f, 9, hue(rnd(i, 7)), i * 3 + 60);
    static const uint8_t who[6] = {S_HEART, S_STAR, S_GHOST, S_CRYSTAL, S_BUG, S_CUP}; for (int i = 0; i < 6; i++) { const m34 m = turn(V((float)(i - 2) * 1.5f - .7f + sinx(u + (float)i), 4.0f + .7f * sinx(u * 2 + (float)i * 1.3f), z + 11 + 1.5f * (float)(i & 1)), t * 1.5f + (float)i, 0, 0, .085f); vox(who[i], &m, 3, 0); } glow_set(15, 13); r3_draw(out, sky_back, NULL); if (u < .3f) white(out, .8f - u * 2.6f, 0x30ffb0); (void)n;
}

// 190 to 195 s: hold the magic in your grip
void s_grip(uint16_t* out, float t, float u, float n) {
    show(X_HEART, 0, t); r3_begin(V(.5f * sinx(u * .4f - .6f), .55f, -3.9f + .24f * u), V(0, .1f, 0), .03f * sinx(u * .6f), 265); const sky_t s = {0x0c0428, 0x241058, 0x782070, 0x782070, 0x1c0834, 0, 0, 0, 0, 0, 0}; sky_set(&s); stars(120, 1.3f, .7f); r3_light(V(-.5f, .6f, -.8f), .4f, .62f); r3_tint = 0xff3080; r3_tintk = .12f + .3f * M.beat; const m34 m = turn(V(0, .05f + .03f * sinx(u * 1.5f), 0), .12f * sinx(u * .7f), .12f, .03f * sinx(u), 1); badge(&m, &live[0], 32); hand(&m, 1, M.beat, 0xd89878); hand(&m, -1, M.beat, 0xd89878); r3_tintk = 0;
    for (int i = 0; i < 4; i++) { const float a = fractf(u * .4f + (float)i * .25f); const m34 q = turn(V(-.9f + .6f * (float)i + .2f * sinx(u * 2 + (float)i), .9f + 2.0f * a, -.3f), sinx(u + (float)i), 0, 0, .035f * (1 - a) + .002f); vox(S_HEART, &q, 2, 1); } beams(V(0, .5f, 1.2f), 14, 9, .1f, t * .25f, mulrgb(0x501040, .5f + .6f * M.beat)); embers(V(0, -2, 0), 6, 5, 50, t, 0xff50a0); glow_set(16, 12); r3_draw(out, sky_back, NULL); if (u < .3f) white(out, 1 - u * 3, 0xffffff); (void)n;
}

// 195 to 200 s: on a retro cosmic trip
void s_trip(uint16_t* out, float t, float u, float n) {
    const v3 c = V(0, 0, 0); r3_begin(V(3.4f * sinx(u * .5f - .5f), 1.1f, -4.6f), c, .35f * sinx(u * .4f), 230); sky_t s = {0x05021a, 0x180850, 0x401888, 0x401888, 0x080224, 0, 0, 0, 0, 0, 0}; sky_set(&s); stars(230, 1.5f, .4f); r3_light(V(-.7f, .5f, -.5f), .3f, .85f); show(X_TUNNEL, 0, t);
    { const v3 p = V(9, 1.5f, 19); const int A = 14, B_ = 8; for (int j = 0; j < B_; j++) for (int i = 0; i < A; i++) { v3 q[4]; for (int k = 0; k < 4; k++) { float sa, ca, sb, cb; sincos_fast((float)(i + (k == 1 || k == 2)) * 2 * PI / (float)A + u * .25f, &sa, &ca); sincos_fast(((float)(j + (k > 1)) / (float)B_ - .5f) * PI, &sb, &cb); q[k] = V(p.x + 6 * ca * cb, p.y + 6 * sb, p.z + 6 * sa * cb); } if (dot(sub(mul(add(q[0], q[2]), .5f), p), sub(cam.eye, q[0])) > 0) r3_lit(q, 4, j & 1 ? 0xff5090 : (i + j) & 1 ? 0xff9050 : 0xf07048); }
      for (int r = 0; r < 4; r++) { v3 a = V(p.x + (8 + .8f * (float)r), p.y + .0f, p.z); for (int i = 1; i <= 26; i++) { float sn, cs; sincos_fast((float)i * 2 * PI / 26, &sn, &cs); const v3 b = V(p.x + (8 + .8f * (float)r) * cs, p.y + (2.2f + .2f * (float)r) * sn * .8f, p.z + (8 + .8f * (float)r) * sn); r3_line(a, b, r & 1 ? 0x30e8ff : 0xff80e0, .22f); a = b; } } }
    const m34 m = turn(V(0, .1f * sinx(u * 2), 0), .5f * sinx(u * .9f) + .1f, .3f * sinx(u * .7f), .4f * sinx(u * .5f), .95f); badge(&m, &live[0], 32); { const m34 h = {mul(m.x, .07f), mul(m.y, .07f), mul(m.z, .07f), at(&m, .1f, 1.58f, 0)}; vox(S_HERO, &h, 4, 0); } for (int i = 0; i < 60; i++) { const float a = fractf(rnd(i, 1) - u * (.4f + .5f * rnd(i, 2))) * 60 - 6; const float an = rnd(i, 3) * 2 * PI, r = 3.5f + 9 * rnd(i, 4); const v3 p = V(r * cosx(an), r * sinx(an), a); r3_line(p, V(p.x, p.y, a + 2.5f), i & 1 ? 0x5060e0 : 0xb040c0, .04f); }
    for (int i = 0; i < 5; i++) { const float a = u * .8f + (float)i * 1.256f; const m34 q = turn(V(2.6f * cosx(a), .5f * sinx(a * 2), 2.6f * sinx(a)), a * 2, a, 0, .05f); cart(&(m34){mul(q.x, 6), mul(q.y, 6), mul(q.z, 6), q.t}, i, 0); } glow_set(15, 13); r3_draw(out, sky_back, NULL); float k = .25f * sinx(u * 1.2f); warp(out, spin_warp, &k); if (u < .2f) white(out, .8f - u * 4, 0xff80e0); (void)n;
}

// 200 to 205 s: a pixel heartbeat in my palm
void s_palm(uint16_t* out, float t, float u, float n) {
    r3_begin(V(1.6f * sinx(u * .3f - .4f), 1.7f, -5.4f + .2f * u), V(0, .55f, 0), 0, 260); const sky_t s = {0x06021a, 0x140638, 0x3c1060, 0x3c1060, 0x0c0420, 0, 0, 0, 0, 0, 0}; sky_set(&s); stars(140, 1.3f, .8f); r3_light(V(0, .9f, -.7f), .32f, .6f); r3_tint = 0xff2a55; r3_tintk = .15f + .45f * M.beat; const uint32_t c = 0xd89878;
    const v3 p = V(0, -.95f, 0); limb(V(.9f, -3.2f, -1.6f), V(.3f, -1.25f, -.4f), .55f, .62f, c); limb(V(.3f, -1.25f, -.5f), V(-.1f, -.95f, .75f), .72f, .66f, c); for (int i = 0; i < 4; i++) { const float x = -.75f + .42f * (float)i, l = i == 0 ? .85f : i == 2 ? 1.12f : 1; const v3 a = V(x, -.85f, .8f), b = V(x * 1.25f - .05f, -.42f, .8f + .75f * l), d = V(x * 1.3f - .05f, .12f, .8f + 1.05f * l); limb(a, b, .21f, .185f, c); limb(b, d, .185f, .13f, c); } limb(V(.55f, -1.1f, -.3f), V(1.15f, -.6f, .2f), .25f, .2f, c); limb(V(1.15f, -.6f, .2f), V(1.3f, -.05f, .35f), .2f, .14f, c); (void)p; r3_tintk = 0;
    const m34 h = turn(V(0, .75f + .08f * sinx(t * 1.5f), .3f), .5f * sinx(u * .9f), 0, 0, .105f * (1 + .3f * M.beat)); vox(S_HEART, &h, 4, 1); beams(V(0, .8f, .9f), 14, 6, .1f, t * .2f, mulrgb(0x601030, .4f + .8f * M.beat)); embers(V(0, -.4f, .4f), 2.6f, 3, 40, t * .7f, 0xff3060);
    for (int k = 0; k < 2; k++) { const float q = fractf(M.n * 4 * .5f + (float)k * .5f); v3 a = V(q * 4, .75f, .3f); for (int i = 1; i <= 24; i++) { float sn, cs; sincos_fast((float)i * PI / 12, &sn, &cs); const v3 b = V(q * 4 * cs, .75f, .3f + q * 4 * sn); r3_line(a, b, mulrgb(0xff3070, (1 - q) * (1 - q)), .04f); a = b; } }
    glow_set(12, 14); r3_draw(out, sky_back, NULL); if (u < .3f) white(out, .8f - u * 2.6f, 0xff80e0); (void)n;
}

// 205 s to the end: the electric calm: the badge stands there with its boot picture, as if it all begins again
static tex_t calm_tex;
bool calm_init(void) {
    uint16_t *big = plat_big(800 * 480 * 2), *o = plat_big(128 * 128 * 2); if (!big || !o) return false;
    calm_tex = (tex_t){o, 7, 7}; boot_big(big, 0);
    for (int y = 0; y < SH; y++) for (int x = 0; x < SW; x++) { int r = 0, g = 0, b = 0; for (int j = 0; j < 6; j++) for (int i = 0; i < 6; i++) { const uint16_t c = big[(y * 480 / SH + j) * 800 + x * 800 / SW + i]; r += c >> 11; g += c >> 5 & 63; b += c & 31; } o[y * SW + x] = (uint16_t)(r / 36 << 11 | g / 36 << 5 | b / 36); }
    plat_free(big); return true;
}
void s_calm(uint16_t* out, float t, float u, float n) {
    const float k = smooth(0, 3.8f, u); r3_begin(V(.25f * (1 - k), .55f + .1f * k, -.75f - 4.6f * k), V(0, mixf(.55f, 0, k), 0), 0, 270); sky_t s = {0x02010a, 0x080318, 0x180830, 0x180830, 0x04020c, 0, 0, 0, 0, 0, 0}; sky_set(&s); stars(120, 1.2f, .8f); r3_light(V(-.4f, .6f, -.8f), .35f, .5f); const m34 m = turn(V(0, 0, 0), .16f * sinx(u * .6f) * k, .05f, 0, 1); badge(&m, &calm_tex, 26); embers(V(0, -1.2f, .3f), 3, 3, 22, t * .5f, 0xff7a18); beams(V(0, .5f, .8f), 10, 5, .1f, t * .15f, mulrgb(0x281040, .6f)); glow_set(13, 12); r3_draw(out, sky_back, NULL); if (u < .3f) white(out, .7f - u * 2.4f, 0xff80e0); if (t > 207.6f) white(out, (t - 207.6f) * .85f, 0); (void)n;
}
