// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// The scenes, first half: from the boot picture to the end of the first chorus.
// t: seconds of the song; u: seconds in the scene; n: bars in the scene.
#include "scenes.h"
static const sky_t boot_sky = {C_SKY, C_SKY, C_SKY, C_FLOOR, C_FLOOR, 0, 13.4f, 53.3f, 1, 0, 0};
sky_t sky_mix(const sky_t* a, const sky_t* b, float k) {
    sky_t o = *a; o.top = mixrgb(a->top, b->top, k); o.mid = mixrgb(a->mid, b->mid, k); o.hor = mixrgb(a->hor, b->hor, k); o.gnd0 = mixrgb(a->gnd0, b->gnd0, k); o.gnd1 = mixrgb(a->gnd1, b->gnd1, k);
    o.sun_yaw = mixf(a->sun_yaw, b->sun_yaw, k); o.sun_y = mixf(a->sun_y, b->sun_y, k); o.sun_r = mixf(a->sun_r, b->sun_r, k); o.sun_a = mixf(a->sun_a, b->sun_a, k); o.bands = mixf(a->bands, b->bands, k); o.fire = mixf(a->fire, b->fire, k); return o;
}
const sky_t dusk = {0x12043c, 0x4a1078, 0xff4a98, 0x3c0a68, 0x0c0224, 0, 34, 78, 1, 1, 0};
const sky_t night = {0x04020e, 0x0c0628, 0x2c1058, 0x12062c, 0x06020e, 0, 0, 0, 0, 0, 0};
const sky_t hell = {0x100208, 0x3c0618, 0xb03010, 0x380a10, 0x0c0206, 0, 20, 70, .9f, 1, 52};
static const tile_fn no_over = NULL;

// 10 to 30 s: the boot picture is a land. Over its mountains, down a canyon to a larger sun
void s_rise(uint16_t* out, float t, float u, float n) {
    const float go = maxf(0, u - .15f), z = go < 4 ? .75f * go * go + .4f * go : 13.6f + (go - 4) * 6.4f + minf((go - 4) * (go - 4) * .32f, 40 + (go - 4) * 2), over = smooth(2, 9, z) * (1 - smooth(20, 44, z)), y = 2 + 4.4f * over + .25f * sinx(u * .9f) * smooth(3, 6, u);
    const float sway = 2.2f * sinx(z * .031f) * smooth(40, 80, z), look = .055f * over * 6;
    r3_begin(V(sway, y, z), V(sway + 1.2f * sinx(z * .031f + .9f) * smooth(40, 80, z), y - look, z + 8), .1f * sinx(z * .031f + 1.6f) * smooth(40, 80, z), 240); cam.cy = mixf(114, 118, smooth(0, 4, u));
    const float k = smooth(1.2f, 6, u); sky_t s = sky_mix(&boot_sky, &dusk, k); s.sun_r += 10 * M.beat * k + 34 * smooth(12, 20, u); sky_set(&s); r3_fog(s.hor, 30, 105); r3_light(V(-.3f, .7f, -.5f), .75f, .7f);
    if (z < 22) rocks(1.0f + .5f * M.beat);
    r3_fog(s.hor, 26, 96); canyon(z < 24 ? 26 : z - 3, z + 74, 2.0f, 2.4f * smooth(1.6f, 4.2f, u), 0x3a0a78, mulrgb(C_CYAN, .55f + .5f * M.beat), .55f);
    r3_fog(s.hor, 4, 60); grid(mixf(.745f, 1.2f, z > 24), 0, z < 20 ? ROCK_Z * 2.2f - z + 40 * smooth(4, 12, z) : 60, mulrgb(C_PINK, .8f + .5f * M.beat), .03f);
    if (n > 3.4f && n < 7.6f) { const m34 m = turn(V(0, 4.6f, 96), 0, 0, .04f * sinx(u), .5f); r3_fog(s.hor, 60, 150); letters("TANMATSU", &m, 0x20d0ff, 1, 0); }
    if (n > 6.6f) { const float w = u - 6.6f * BAR; const m34 m = turn(V(cam.eye.x * .6f, y + .5f, z + 26 - 21 * smooth(0, 3.4f, w)), .4f * sinx(u * 1.4f), 0, 0, .3f + .07f * M.beat); r3_fog(0, 1e4f, 2e4f); vox(S_HEART, &m, 3, 1); }
    glow_set(15, 13); r3_draw(out, sky_back, no_over); if (u < .5f) white(out, 1 - u * 2.2f, 0xffffff); if (n > 7.6f) white(out, (n - 7.6f) * 2.4f, 0xff2a55);
    (void)t;
}

// ---- rooms ----
static void room(float w, float d, float h, uint32_t floor_, uint32_t wall) {   // boards on the floor, three walls
    for (int i = -8; i < 8; i++) for (int j = 0; j < 4; j++) { const float x = (float)i * w / 8, z = -d + (float)j * d / 2; const v3 p[4] = {V(x, 0, z), V(x + w / 8 - .02f, 0, z), V(x + w / 8 - .02f, 0, z + d / 2), V(x, 0, z + d / 2)}; r3_lit(p, 4, mulrgb(floor_, .8f + .35f * rnd(i, j))); }
    for (int i = -4; i < 4; i++) { const float x = (float)i * w / 4; const v3 p[4] = {V(x, 0, d), V(x + w / 4, 0, d), V(x + w / 4, h, d), V(x, h, d)}; r3_lit(p, 4, i & 1 ? wall : mulrgb(wall, .9f)); }
    for (int s = -1; s <= 1; s += 2) for (int j = 0; j < 4; j++) { const float z = -d + (float)j * d / 2; const v3 p[4] = {V(w * (float)s, 0, z), V(w * (float)s, 0, z + d / 2), V(w * (float)s, h, z + d / 2), V(w * (float)s, h, z)}; r3_lit(p, 4, j & 1 ? wall : mulrgb(wall, .9f)); }
}
static void dust(v3 c, float w, int n, float t, uint32_t rgb) { for (int i = 0; i < n; i++) r3_dot(V(c.x + (rnd(i, 1) - .5f) * w + .3f * sinx(t * .4f + (float)i), c.y + (fractf(rnd(i, 2) - t * .02f) - .5f) * w * .6f, c.z + (rnd(i, 3) - .5f) * w + .3f * cosx(t * .3f + (float)i)), mulrgb(rgb, .3f + .7f * rnd(i, 4)), .012f + .014f * rnd(i, 5)); }
static void plain(uint16_t* px, int x0, int y0, int w, int h) { (void)x0; (void)y0; (void)w; const uint32_t c = 0; memset(px, (int)c, TW * (size_t)h * 2); }

// 30 to 40 s: dusty cartridges in a plastic bin
void s_bin(uint16_t* out, float t, float u, float n) {
    const float a = -.75f + .11f * u, r = 6.4f - .22f * u; r3_begin(V(sinx(a) * r, 3.5f - .1f * u, -cosx(a) * r), V(0, 1.0f + .5f * smooth(1.6f, 2.6f, n), 0), .02f, 300);
    r3_light(V(-.6f, .9f, -.5f), .34f, .85f); r3_fog(0x07030c, 6, 14); room(6, 5, 6, 0x5c3a34, 0x382850);
    static const float at_[13][6] = {{-1.3f, .3f, -.3f, 0, 1.57f, .2f}, {.1f, .3f, -.5f, .4f, 1.57f, 0}, {1.3f, .32f, .1f, -.3f, 1.57f, 0}, {-.6f, .34f, .55f, .9f, 1.57f, 0}, {.8f, .35f, .6f, -.8f, 1.5f, 0}, {-1.0f, .72f, .1f, .6f, 1.3f, .2f}, {.35f, .74f, .1f, -.5f, 1.4f, .1f}, {1.25f, .8f, -.3f, .2f, 1.1f, .3f}, {-.2f, 1.1f, -.25f, .25f, .85f, -.2f}, {-1.35f, 1.15f, -.1f, .3f, .35f, .35f}, {1.4f, 1.3f, .35f, -.4f, .3f, -.3f}, {.5f, 1.35f, .5f, .1f, .25f, .15f}, {-.5f, 1.45f, .45f, -.2f, .2f, -.1f}};
    for (int i = 0; i < 13; i++) {
        float up = 0, yaw = at_[i][3], pit = at_[i][4], rol = at_[i][5], x = at_[i][0], z = at_[i][2], sc = .72f;
        if (i == 8) { const float k = smooth(.9f, 2.1f, n); up = k * (1.0f + .1f * sinx(u * 1.8f)); yaw = mixf(yaw, -a * .8f + .5f * sinx(u * .9f), k); pit = mixf(pit, .12f, k); rol = mixf(rol, .08f * sinx(u), k); x = mixf(x, 0, k); z = mixf(z, -.5f, k); sc += .22f * k; }
        const m34 m = turn(V(x, at_[i][1] + up, z), yaw, pit, rol, sc); cart(&m, i == 8 ? 0 : i, 0);
    }
    const m34 box = turn(V(0, .85f, 0), 0, 0, 0, 1); static const float sd[5][3] = {{0, 0, -1}, {-1, 0, 0}, {1, 0, 0}, {0, 0, 1}, {0, -1, 0}};
    for (int i = 0; i < 4; i++) { const float w = 2.15f, d = 1.1f, h = .82f; const v3 p[4] = {i == 1 ? V(-w, .85f - h, -d) : i == 2 ? V(w, .85f - h, -d) : V(-w, .85f - h, d * sd[i][2]), i == 1 ? V(-w, .85f - h, d) : i == 2 ? V(w, .85f - h, d) : V(w, .85f - h, d * sd[i][2]), i == 1 ? V(-w * 1.06f, .85f + h, d) : i == 2 ? V(w * 1.06f, .85f + h, d) : V(w, .85f + h, d * 1.06f * sd[i][2]), i == 1 ? V(-w * 1.06f, .85f + h, -d) : i == 2 ? V(w * 1.06f, .85f + h, -d) : V(-w, .85f + h, d * 1.06f * sd[i][2])}; r3_glass(p, 4, 0x80a0e8, 7); }
    r3_frame(&box, 2.16f, .83f, 1.12f, 0x6078c0, .035f);
    for (int i = 0; i < 4; i++) { const float x = -5 + .55f * (float)i; const v3 p[4] = {V(x, 6.5f, 2.2f), V(x + .32f, 6.5f, 2.2f), V(x + 5.4f, 0, -1.6f), V(x + 4.2f, 0, -1.6f)}; r3_glass(p, 4, mulrgb(0x382c18, .8f + .3f * M.beat), 0); }      // a blind's light
    dust(V(0, 2, -.5f), 7, 170, t, 0xffe0b0);
    if (n > 1) embers(V(0, 1.5f, -.5f), 1.4f, 2.2f, 26, t, 0xc060ff);
    glow_set(13, 11); r3_draw(out, plain, NULL); if (u < .4f) white(out, 1 - u * 2.5f, 0xff2a55);
}

// 40 to 50 s: the cartridge goes in at "begin" (42.7 s), and the eight bit world comes out
void console(const m34* m, float led) {
    m34 q = *m; r3_box(&q, 1.9f, .32f, 1.25f, 0xc8c4d0); q.t = at(m, 0, .36f, .25f); r3_box(&q, 1.15f, .1f, .62f, 0x4c4860); q.t = at(m, 0, .47f, .25f); r3_box(&q, .72f, .02f, .16f, 0x08060c); q.t = at(m, 0, -.1f, -1.27f); r3_box(&q, 1.9f, .13f, .03f, 0x38344c);
    for (int i = 0; i < 2; i++) { q.t = at(m, -1.35f + .36f * (float)i, -.08f, -1.31f); r3_box(&q, .13f, .06f, .03f, 0xd02848); q.t = at(m, .7f + .6f * (float)i, -.08f, -1.31f); r3_box(&q, .22f, .1f, .03f, 0x100c18); } r3_dot(at(m, -1.72f, -.08f, -1.34f), mulrgb(0xff3040, led), .09f);
}
void s_8bit(uint16_t* out, float t, float u, float n) {
    const float in = 2.5f, e = u - in; const bool on = e > 0;
    if (!on) {
        const float a = .5f - .16f * u; r3_begin(V(sinx(a) * 5.4f, 2.5f + .3f * u, -cosx(a) * 5.4f), V(0, 1.3f - .1f * u, 0), 0, 290); r3_light(V(-.5f, .9f, -.6f), .4f, .8f); r3_fog(0x07030c, 7, 15); room(6, 5, 6, 0x5c3a34, 0x382850);
        const m34 m = turn(V(0, .33f, 0), 0, 0, 0, 1); console(&m, .2f); const float d = clampf(e + .35f, -9, 0), y = 1.62f + d * d * 1.5f; const m34 c = turn(V(0, minf(y, 7), .25f), -d * 1.6f, 0, 0, .86f); cart(&c, 0, 0); dust(V(0, 2, -.5f), 7, 90, t, 0xffe0b0); glow_set(13, 11); r3_draw(out, plain, NULL); return;
    }
    const float f = maxf(0, e - 1.25f), z = -7 + f * 2.6f + e * .8f; r3_begin(V(1.8f * sinx(e * .8f), 2.6f + .6f * sinx(e * .6f), z), V(.8f * sinx(e * .8f + 1), 1.9f, z + 7), .06f * sinx(e * 1.1f), 250);
    const sky_t s = {0x1010a0, 0x3040e0, 0x80c0ff, 0x208040, 0x30c060, 0, 40, 26, 1, 0, 0}; sky_set(&s); r3_light(V(-.4f, .8f, -.6f), .7f, .5f); r3_fog(0x80c0ff, 26, 46);
    for (int i = -7; i < 8; i++) for (int k = floori(z / 2) - 1; k < floori(z / 2) + 20; k++) if ((i ^ k) & 1) { const v3 p[4] = {V((float)i * 2, 0, (float)k * 2), V((float)i * 2 + 2, 0, (float)k * 2), V((float)i * 2 + 2, 0, (float)k * 2 + 2), V((float)i * 2, 0, (float)k * 2 + 2)}; r3_face(p, 4, 0x58f088); }
    if (z < 3) { const m34 m = turn(V(0, .33f, 0), 0, 0, 0, 1); console(&m, 1); const m34 c = turn(V(0, 1.62f, .25f), 0, 0, 0, .86f); cart(&c, 0, 0); }
    static const uint8_t who[8] = {S_HERO, S_GHOST, S_STAR, S_BUG, S_KEY, S_HEART, S_CRYSTAL, S_CUP};
    for (int i = 0; i < 16; i++) {      // out of the console, then in two rows along the way
        const float b = clampf((e - .08f * (float)i) / 1.5f, 0, 1), side = i & 1 ? 1 : -1, tz = 6 + 2.2f * (float)(i / 2), hop = fabsf(sinx((M.n * 4 + (float)(i & 1) * .5f) * PI)) * .8f; if (b <= 0) continue;
        const v3 p = V(side * 2.7f * b, 1.2f * (1 - b) + b * (1.4f + hop) + 9 * b * (1 - b), mixf(.25f, tz, b)); const int w = who[i % 8] == S_HERO && ((int)(M.n * 8) & 1) ? S_HERO2 : who[i % 8]; const m34 m = turn(p, (1 - b) * 9 - side * .5f, 0, 0, .155f); vox(w, &m, 3, 0);
    }
    for (int i = 0; i < 7; i++) { const float x = -14 + 5 * (float)i, y = 6.5f + rnd(i, 3) * 2, zz = z + 26 + 3 * rnd(i, 4); const m34 m = turn(V(x + .4f * e, y, zz), 0, 0, 0, 1); r3_box(&m, 1.8f, .4f, .3f, 0xffffff); m34 q = m; q.t.y += .5f; r3_box(&q, 1.0f, .4f, .3f, 0xffffff); }
    if (e < 1.8f) { beams(V(0, 1.9f, .25f), 12, 9, .16f, e * 1.5f, mulrgb(0x807040, 1 - e / 1.8f)); burst(V(0, 2.4f, 0), e, 5, 0xffd838, 3); }
    glow_set(24, 8); r3_draw(out, sky_back, NULL);
    const float q = fractf(M.n * 2); mosaic(out, e < .3f ? 16 : e < .6f ? 8 : e < 5 ? (q < .12f ? 5 : 3) : 4 + (int)((e - 5) * 6), true); if (e < .25f) white(out, 1 - e * 4, 0xffffff); (void)n;
}

// 50 to 60 s: a tube in a dark room, waiting for the boom
typedef struct { float x, y, r, a; } ring_t;
static void ring_warp(float x, float y, float* u, float* v, void* arg) { const ring_t* q = arg; const float dx = x - q->x, dy = y - q->y, d = sqrtf(dx * dx + dy * dy) + .01f, k = (d - q->r) / 34, w = k > -1 && k < 1 ? (1 - k * k) * (1 - k * k) * q->a : 0; *u = x - dx / d * w; *v = y - dy / d * w; }
void shock(uint16_t* out, float x, float y, float age, float power) { if (age < 0 || age > .9f) return; ring_t r = {x, y, age * 420, power * (1 - age / .9f)}; warp(out, ring_warp, &r); }
#define BOOM 59.22f
void s_crt(uint16_t* out, float t, float u, float n) {
    const float b = t - BOOM, shake = b > 0 ? .16f * maxf(0, 1 - b * 1.1f) : 0, k = smooth(0, 9.5f, u); static const uint8_t prog[4] = {X_BRICK, X_BUGS, X_BALL, X_CUBE};
    const float q = fractf(n); const bool snow = q < .1f || (b > -.35f) || u < .5f; show(snow ? X_NOISE : prog[(int)n & 3], 0, t); const float fl = snow ? .75f + .25f * rnd((int)(t * 30), 1) : .5f + .2f * rnd((int)(t * 24), 2) + .35f * M.beat; static const uint32_t tint[4] = {0x8090ff, 0x50ff90, 0xff80c0, 0x70ff80};
    r3_begin(V(2.6f - 2.3f * k + shake * sinx(t * 71), 2.3f + shake * sinx(t * 93), -8.2f + 4.6f * k), V(-.1f * k, 1.7f, 0), .03f * (1 - k) + shake * .2f * sinx(t * 55), 300); r3_light(V(0, .35f, -1), .29f + .12f * fl, .38f * fl); r3_fog(0x030208, 5, 15); r3_tint = snow ? 0xb0c0ff : tint[(int)n & 3]; r3_tintk = .16f * fl;
    room(5, 4, 5, 0x60403c, 0x4a4070); const m34 sh = turn(V(0, .35f, 0), 0, 0, 0, 1); r3_box(&sh, 1.8f, .35f, .9f, 0x503428); const m34 m = turn(V(0, 1.88f + .06f * shake, 0), 0, 0, 0, 1); crt(&m, &live[0], 32);
    { const m34 c = turn(V(1.7f, .33f, -2.0f), -.5f, 0, 0, .6f); console(&c, 1); const m34 h = turn(V(-2.6f, .25f, -1.7f), .7f, 1.45f, 0, .5f); cart(&h, 1, 0); const m34 g = turn(V(-2.0f, .12f, -2.6f), -.4f, 1.57f, 0, .5f); cart(&g, 3, 0); v3 p = V(1.1f, .4f, -2.6f); for (int i = 1; i < 9; i++) { const v3 e = V(1.1f - .24f * (float)i, .06f, -2.6f - .3f * sinx((float)i * .9f)); limb(p, e, .03f, .03f, 0x18141c); p = e; } const m34 j = turn(V(-1.1f, .1f, -2.8f), .3f, 0, 0, 1); r3_box(&j, .36f, .07f, .16f, 0xb0a8b8); r3_dot(V(-.95f, .2f, -2.85f), 0xff3040, .05f); }
    for (int i = 0; i < 3; i++) { const m34 p = turn(V(-3.2f + 3.2f * (float)i, 3.5f, 3.96f), 0, 0, 0, 1); r3_box(&p, .8f, 1.0f, .02f, i == 0 ? 0xa03070 : i == 1 ? 0x3050a0 : 0x309070); const m34 g = turn(V(-3.2f + 3.2f * (float)i, 3.5f, 3.85f), 0, 0, 0, .085f); vox(i == 0 ? S_HEART : i == 1 ? S_GHOST : S_STAR, &g, .5f, 0); }
    { const v3 a = at(&m, -1.0f, .75f, -.62f), c = at(&m, .7f, .75f, -.62f), d = at(&m, .7f, -.75f, -.62f), e = at(&m, -1.0f, -.75f, -.62f), f = V(2.6f, 0, -4.6f), g = V(-2.8f, 0, -4.6f); const v3 p[4] = {e, d, f, g}; (void)a; (void)c; r3_glass(p, 4, mulrgb(r3_tint, .10f * fl), 0); }
    dust(V(0, 2, -2.5f), 6, 60, t, mulrgb(r3_tint, .6f * fl));
    glow_set(14, 14); r3_draw(out, plain, NULL); if (b < 0) scan(out, .25f + .3f * k); shock(out, 200, 118, b, 46); if (b > 0) split(out, (int)(9 * (1 - b))); if (b > 0 && b < .3f) white(out, .8f - b * 2.7f, 0xffffff);
}

// 60 to 70 s: press start to wake the ghost: into the maze
static void maze(float z0, float glow_, uint32_t c, int seed) {
    const float st = 3, h = 1.5f; const int k0 = floori(z0 / st);
    for (int k = k0 + 13; k >= k0 - 1; k--) for (int i = -4; i <= 4; i++) {
        const float x = (float)i * st, z = (float)k * st; const uint32_t q = hash2(i * 7 + seed, k);
        if (i != 0 && i != 1 ? (q & 3) != 0 : (q & 7) > 2) { const v3 p[4] = {V(x - st / 2, 0, z), V(x - st / 2, 0, z + st), V(x - st / 2, h, z + st), V(x - st / 2, h, z)}; r3_glass(p, 4, mulrgb(c, .28f), 20); r3_line(p[2], p[3], mulrgb(c, glow_), .07f); r3_line(p[0], p[1], mulrgb(c, glow_ * .5f), .05f); r3_line(p[1], p[2], mulrgb(c, glow_ * .7f), .05f); }
        if (i != 0 && (q >> 5 & 3)) { const v3 p[4] = {V(x - st / 2, 0, z), V(x + st / 2, 0, z), V(x + st / 2, h, z), V(x - st / 2, h, z)}; r3_glass(p, 4, mulrgb(c, .22f), 20); r3_line(p[2], p[3], mulrgb(c, glow_), .07f); r3_line(p[1], p[2], mulrgb(c, glow_ * .7f), .05f); }
        if (i == 0 || (q >> 8 & 1)) for (int j = 0; j < 2; j++) if (z + 1.5f * (float)j > z0 + 1) r3_dot(V(x, .5f, z + .75f + 1.5f * (float)j), 0xffe0a0, .1f);
    }
}
void ghost(v3 p, float yaw, float size, float t, uint32_t tint) { const m34 m = turn(V(p.x, p.y + .12f * sinx(t * 5 + p.x), p.z), yaw, 0, .08f * sinx(t * 3.1f), size); r3_tint = tint; r3_tintk = .45f; vox(S_GHOST, &m, 4, 0); r3_tintk = 0; }
void s_ghost(uint16_t* out, float t, float u, float n) {
    const bool brk = n >= 3; const float z = u * 4.6f + (brk ? 0 : 0), up = smooth(1.2f, 1.9f, n) * (1 - smooth(2.3f, 2.9f, n)); r3_begin(V(.35f * sinx(u * 1.2f) + 1.5f * up, .85f + 5.0f * up, z), V(.2f * sinx(u * 1.2f + .7f), .85f - 2.2f * up, z + 6), .1f * sinx(u * .8f) + .25f * up, 230);
    const sky_t s = {0x020110, 0x040220, 0x181060, 0x080420, 0x03010c, 0, 0, 0, 0, 0, 0}; sky_set(&s); r3_fog(0x0c0638, 12, 36); r3_light(V(0, .5f, -1), .65f, .5f); const uint32_t c = mixrgb(0x3050ff, 0xff30c0, smooth(1.5f, 3, n)); maze(z, .75f + .5f * M.beat, c, 3);
    if (!brk) for (int i = 0; i < 3; i++) ghost(V(i == 0 ? .1f : i == 1 ? -3 : 3, .85f, z + 8.5f + 3 * (float)i + 1.5f * sinx(u + (float)i * 2)), PI + .6f * sinx(u * 1.7f + (float)i), .085f, t + (float)i, hue(.5f + .18f * (float)i));
    else { const float w = (n - 3) * BAR, d = 7.5f - 6.6f * smooth(.4f, 2.4f, w); ghost(V(cam.eye.x + .1f, .95f, z + d), .12f * sinx(w * 3), .1f, t, mixrgb(0xffffff, 0xff7a18, smooth(1, 2.4f, w))); beams(V(cam.eye.x + .1f, .95f, z + d + 1), 14, 16, .13f, w * .8f, mulrgb(0x502050, .5f + M.mid)); }
    glow_set(12, 14); r3_draw(out, sky_back, NULL); scan(out, .3f * (1 - smooth(0, 1, n))); if (u < .35f) white(out, 1 - u * 3, 0x6080ff); if (brk) { const float w = (n - 3) * BAR; split(out, (int)(5 * M.mid)); if (w > 2.0f) white(out, (w - 2.0f) * 2, 0xffc060); }
}

// 70 to 75 s: the badge comes out of the fire
void burning(v3 c, float w, float h, float t, int light) { for (int i = 0; i < 6; i++) { const float a = (float)i * 2 * PI / 6; flame(V(c.x + w * cosx(a), c.y, c.z + w * .7f * sinx(a)), 1.3f * w, h * (.75f + .4f * rnd(i, 2)) * (1 + .3f * M.beat), light); } (void)t; }
void s_fire(uint16_t* out, float t, float u, float n) {
    const float a = .7f * (1 - smooth(0, 2, u)) + .14f * sinx(u * 1.1f), r = 4.6f - .5f * smooth(0, 5, u) - .35f * M.beat; r3_begin(V(sinx(a) * r, 1.5f + .2f * sinx(u), -cosx(a) * r), V(0, 1.75f, 0), .05f * sinx(u * .9f), 250); sky_t s = hell; s.fire = 60 + 34 * M.beat; s.sun_r = 0; sky_set(&s); r3_fog(0x701808, 8, 42); r3_light(V(.1f, -.2f, -1), .75f, .55f);
    r3_line(V(0, -50, 0), V(0, -49, 0), 0, .1f); grid(1.4f, 0, 40, mulrgb(0xff5010, .7f + .6f * M.beat), .035f); show(X_FIRE, 0, t); fire_step(.8f + .2f * M.low, .1f * sinx(t));
    const float up = smooth(0, .7f, u); const m34 m = turn(V(0, -1.4f + 3.25f * up + .07f * sinx(u * 2.2f), 0), (1 - smooth(0, 1.7f, u)) * 6.5f + .28f * sinx(u * 1.5f), -.08f, .05f * sinx(u * 1.9f), 1.08f + .05f * M.beat); badge(&m, &live[0], 32);
    burning(V(0, -.05f, .2f), 1.5f, 2.0f * smooth(-.3f, 1.0f, u), t, 26); for (int i = 0; i < 3; i++) flame(V(-.8f + .8f * (float)i, 2.75f, .25f), 1.2f, 1.25f + .5f * M.beat, 24); embers(V(0, 0, 0), 6, 5, 130, t, 0xff5010); beams(V(0, 1.9f, 1.2f), 9, 9, .13f, t * .35f, mulrgb(0x401408, .7f + M.beat));
    glow_set(16, 13); r3_draw(out, sky_back, NULL); if (u < .45f) white(out, 1 - u * 2.3f, 0xffd090); shock(out, 200, 110, u, 40); (void)n;
}

// 75 to 80 s: running on a neon track
void runner(float z, float side, int kind, float t, int who, float size) { const float hop = who == S_HERO ? fabsf(sinx(M.n * 8 * PI)) * .25f : .35f + .15f * sinx(t * 6 + side); const v3 p = track_at(z, side, size * 7 + hop, kind), q = track_at(z, side, size * 7 + hop + 1, kind), y = norm(sub(q, p)), f = norm(sub(track_at(z + .5f, side, 0, kind), track_at(z, side, 0, kind))), x = norm(cross(y, f)); const m34 m = {mul(x, size), mul(y, size), mul(cross(x, y), size), p}; const float s = .5f, c = .866f; const m34 k = {add(mul(m.x, c), mul(m.z, s)), m.y, add(mul(m.x, -s), mul(m.z, c)), m.t}; vox(who == S_HERO && ((int)(M.n * 16) & 1) ? S_HERO2 : who, &k, 4, 0); }
void rider(float z, float side, int kind, float t, int fx_on) {      // the badge as a board, the hero on it
    const v3 p = track_at(z, side, .55f + .08f * sinx(t * 7), kind), f = norm(sub(track_at(z + 1, side, 0, kind), track_at(z, side, 0, kind))), up = norm(sub(track_at(z, side, 1, kind), track_at(z, side, 0, kind))), x = norm(cross(up, f)); const m34 m = {mul(x, .8f), mul(f, .8f), mul(up, -.8f), p};
    badge(&m, &live[fx_on], 32); const m34 h = {mul(x, .085f), mul(up, .085f), mul(f, .085f), mad(mad(p, up, .68f), f, -.35f)}; vox((int)(M.n * 4) & 1 ? S_HERO2 : S_HERO, &h, 4, 0);
    for (int i = 0; i < 6; i++) flame(mad(mad(p, f, -1.0f - .5f * (float)i), up, -.25f), 1.0f + .22f * (float)i, 1.1f - .1f * (float)i, 30 - 4 * i);
}
void s_track(uint16_t* out, float t, float u, float n) {
    const float z = u * 22 + 3, l = 6.2f; const v3 e = track_at(z, .5f * sinx(u * 1.1f), 2.5f + .5f * sinx(u * .8f), 0), k = track_at(z + 9, 0, .9f, 0), rl = sub(track_at(z + 5, 1, 0, 0), track_at(z + 5, 0, 0, 0)); r3_begin(e, k, -rl.y * .8f, 215); sky_t s = dusk; s.sun_r = 80 + 8 * M.beat; s.sun_y = 26; s.fire = 14 + 14 * M.beat; sky_set(&s); r3_fog(0xe03c90, 26, 92); r3_light(V(-.3f, .8f, -.5f), .7f, .5f); show(X_FIRE, 0, t); fire_step(.92f, 0);
    grid(4, -1, 90, mulrgb(C_PINK, .55f + .4f * M.beat), .07f); track(z, 34, 0, 0xff30c0, 0x30e8ff); rider(z + l, .7f * sinx(u * 1.6f), 0, t, 0);
    for (int i = 0; i < 12; i++) { const float pz = (floorf(z / 11) + (float)(i / 2)) * 11 + 4; const v3 g = track_at(pz, 0, 0, 0); palm(V(g.x + (i & 1 ? 9.5f : -9.5f) + 3 * rnd(i, 3), -1, pz), 6.5f + 1.5f * rnd((int)(pz), 1), .6f * sinx(pz)); }
    for (int i = 0; i < 26; i++) { const float d = fractf(rnd(i, 1) - u * (1.2f + rnd(i, 2))) * 40; const v3 a = track_at(z + d, (rnd(i, 3) - .5f) * 14, 1 + 5 * rnd(i, 4), 0), b = track_at(z + d + 2.4f, (rnd(i, 3) - .5f) * 14, 1 + 5 * rnd(i, 4), 0); r3_line(a, b, 0x5038a0, .04f); }
    glow_set(15, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .8f - u * 4, 0xff30c0); (void)n;
}

// 80 to 85 s: every memory in my hand. The screen has another game on each beat
static const uint8_t memory[16] = {X_BRICK, X_PLAT, X_PLASMA, X_BUGS, X_BALL, X_MAZE, X_ROTO, X_CUBE, X_TUNNEL, X_COPPER, X_TWIST, X_PLAT, X_BRICK, X_BUGS, X_BALL, X_FIRE};
void s_hand(uint16_t* out, float t, float u, float n) {
    const int k = (int)(n * 4) & 15; show(memory[k], 0, t); const uint32_t tint = hue((float)k * .13f); r3_begin(V(.9f * sinx(u * .5f - .7f), .3f + .15f * sinx(u), -4.3f + .3f * u), V(.15f, -.15f, 0), .04f * sinx(u * .7f), 270);
    const sky_t s = {0x08021c, 0x1c0644, 0x5c1470, 0x5c1470, 0x140428, 0, 0, 0, 0, 0, 0}; sky_set(&s); r3_light(V(-.5f, .7f, -.8f), .42f, .62f); r3_tint = mixrgb(tint, 0xffffff, .5f); r3_tintk = .08f + .16f * M.beat;
    const m34 m = turn(V(0, .1f + .05f * sinx(u * 1.7f), 0), .22f * sinx(u * .9f), .1f, .06f * sinx(u * 1.2f), 1); badge(&m, &live[0], 32); hand(&m, 1, M.beat, 0xd89878); hand(&m, -1, M.half, 0xd89878); r3_tintk = 0;
    static const uint8_t fly[8] = {S_HEART, S_GHOST, S_STAR, S_KEY, S_BUG, S_CRYSTAL, S_BOLT, S_CUP}; for (int i = 0; i < 8; i++) { const float a = (float)i * PI / 4 + u * .9f, r = 2.5f + .3f * sinx(u * 2 + (float)i); const m34 q = turn(V(r * cosx(a), .55f + .9f * r * .55f * sinx(a), 1.4f + .8f * sinx(a * 2)), u * 2 + (float)i, 0, 0, .05f * (1 + .3f * M.beat)); vox(fly[i], &q, 3, 0); }
    beams(V(0, .55f, 1.5f), 16, 9, .1f, -t * .4f, mulrgb(tint, .16f + .14f * M.beat)); embers(V(0, -2, 0), 6, 5, 60, t, tint); glow_set(16, 12); r3_draw(out, sky_back, NULL); if (fractf(n * 4) < .16f) split(out, 3); if (u < .2f) white(out, .8f - u * 4, 0x30e8ff);
}

// 85 to 90 s: across a digital wasteland
void s_waste(uint16_t* out, float t, float u, float n) {
    const float z = 300 + u * 11; r3_begin(V(3 * sinx(u * .5f), 5.2f - 1.8f * smooth(0, 4, u), z), V(1.5f * sinx(u * .5f + .8f), 2.6f, z + 12), .08f * sinx(u * .7f), 225); sky_t s = {0x02040e, 0x06182c, 0x1c7060, 0x0a2c30, 0x020a10, 0, 30, 46, .8f, 1, 0}; sky_set(&s); r3_fog(0x186058, 20, 66); r3_light(V(.5f, .6f, -.4f), .4f, .75f);
    canyon(z - 2, z + 60, 2, 1.9f, 0x0c3440, mulrgb(0x30ffb0, .35f + .6f * M.beat), .4f); grid(2.4f, 0, 60, mulrgb(0x20c090, .5f + .4f * M.beat), .04f);
    for (int i = 0; i < 7; i++) { const float gz = (floorf(z / 14) + (float)i) * 14 + 6; const int id = (int)(gz / 14); const float side = id & 1 ? 1 : -1; const m34 m = turn(V(side * (3.6f + 1.5f * rnd(id, 2)), -.5f, gz), side * -.5f + rnd(id, 3), .16f * (rnd(id, 4) - .5f), .5f * (rnd(id, 5) - .5f), 1.15f); if (id % 3 == 0) { const m34 b = turn(V(side * 5, 1.0f, gz), side * -.6f, -.25f, .3f * side, 1.9f); show(X_NOISE, 1, t); badge(&b, &live[1], 26); } else { show(X_NOISE, 1, t); cabinet(&m, &live[1], id % 3 == 1 ? 0x285868 : 0x4c3070); } }
    for (int i = 0; i < 110; i++) { const float x = (rnd(i, 1) - .5f) * 44, zz = z + 3 + fractf(rnd(i, 2) - z / 60) * 60, y = fractf(rnd(i, 3) - t * (.35f + .3f * rnd(i, 4))) * 13; r3_line(V(x, y, zz), V(x, y + .7f, zz), 0x30d090, .05f); }       // data rains
    glow_set(14, 13); r3_draw(out, sky_back, NULL); if (u < .2f) white(out, .7f - u * 4, 0x30ffb0); if (n > 1.6f) tear(out, (n - 1.6f) * 1.6f * M.mid, (int)(t * 20));
}
