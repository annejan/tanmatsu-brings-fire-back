// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include "art.h"
#define FIG(w, h, s) {s, w, h}
const sprite_t sprite[SPRITES] = {
    [S_HEART] = FIG(13, 11, "..rrr...rrr.." ".rpprr.rrrrr." "rpwprrrrrrrrr" "rpprrrrrrrrrr" "rrrrrrrrrrrrm" ".rrrrrrrrrrm." "..rrrrrrrrm.." "...rrrrrrm..." "....rrrrm...." ".....rrm....." "......m......"),
    [S_GHOST] = FIG(14, 14, "....wwwwww...." "..wwwwwwwwww.." ".wwwwwwwwwwwl." ".wwwwwwwwwwwl." "wwkkwwwwkkwwwl" "wkkkkwwkkkkwwl" "wkckkwwkckkwwl" "wkkkkwwkkkkwwl" "wwkkwwwwkkwwwl" "wwwwwkkwwwwwwl" "wwwwwwwwwwwwwl" "wwwwwwwwwwwwwl" "wwl.wwwl.wwwl." ".w...wl...wl.."),
    [S_HERO] = FIG(12, 14, "...vvvvvv..." "..vvpvvvvv.." "..vvvvvvvv.." "..kkcckcck.." "..kkcckcck.." "...ssssss..." "..yyyyyyyy.." ".sybbyybbys." ".s.bbbbbb.s." "...bbbbbb..." "...bb..bb..." "..kkk..bb..." ".......kkk.." "............"),
    [S_HERO2] = FIG(12, 14, "...vvvvvv..." "..vvpvvvvv.." "..vvvvvvvv.." "..kkcckcck.." "..kkcckcck.." "...ssssss..." "..yyyyyyyy.." "..ybbyybbys." ".sbbbbbbb.s." "...bbbbbb..." "..bbb.bbb..." ".kkb...bbk.." ".k......kk.." "............"),
    [S_KEY] = FIG(15, 7, ".yyyy.........." "yyooyy........." "yo..oyyyyyyyyyy" "yo..oyoooooyoyo" "yyooyy.....y.y." ".yyyy......y.y." "..oo..........."),
    [S_CART] = FIG(12, 12, ".dddddddddd." "dddddddddddd" "ddwwwwwwwwdd" "ddwrrwrrwwdd" "ddwrrrrrwwdd" "ddwwrrrwwwdd" "ddwwwrwwwwdd" "ddwwwwwwwwdd" "dddddddddddd" "ddkdkdkdkddd" ".dydydydydd." "............"),
    [S_BUG] = FIG(13, 9, "..g.......g.." "...g.....g..." "..ggggggggg.." ".ggkkgggkkgg." "ggggggggggggg" "g.ggggggggg.g" "g.g.......g.g" "...gg...gg..." "..g.......g.."),
    [S_CRYSTAL] = FIG(9, 13, "....w...." "...wcc..." "..wcccb.." "..wcccb.." ".wcwcccb." ".wcwcccb." "wccwccccb" ".wccccbb." ".wccccbb." "..wcccb.." "..wccbb.." "...cbb..." "....b...."),
    [S_STAR] = FIG(11, 11, ".....y....." "....yyy...." "....yyy...." "yyyyywyyyyy" ".yyywwwyyy." "..yyywyyy.." "..yyyyyyy.." "..yyyyyyy.." ".yyyy.yyyy." ".yyo...oyy." ".o.......o."),
    [S_BOLT] = FIG(8, 12, "....yyyy" "...yyyy." "..yyyy.." ".yyyy..." "yyyyyyy." "yyywyyo." "...yyo.." "..yyo..." "..yo...." ".yo....." ".o......" "........"),
    [S_CUP] = FIG(11, 11, ".yyyyyyyyy." "yywyyyyyoyy" "y.wyyyyyo.y" "y.wyyyyyo.y" "yywyyyyyoyy" "..yyyyyoo.." "...yyyoo..." "....yyo...." "....yyo...." "..yyyyooo.." "..mmmmmmm.."),
};
uint32_t ink(char c) {
    switch (c) {
        case 'k': return 0x1a1030; case 'w': return 0xf4f6ff; case 'l': return 0xa8b4f0; case 'r': return 0xff2a55; case 'p': return 0xff9ac0; case 'm': return 0xa0104a; case 'c': return 0x38e8ff; case 'b': return 0x3060f0;
        case 'y': return 0xffd838; case 'o': return 0xf08a18; case 'g': return 0x50f070; case 'v': return 0x9038e8; case 's': return 0xf0b890; case 'd': return 0x68688c; default: return 0;
    }
}
INLINE char dot_at(const sprite_t* q, int x, int y) { return x < 0 || y < 0 || x >= q->w || y >= q->h ? '.' : q->s[y * q->w + x]; }
void vox(int s, const m34* m, float dep, float glow) {
    const sprite_t* q = &sprite[s]; const float ox = q->w * .5f, oy = q->h * .5f, d = dep * .5f;
    const v3 eye = sub(cam.eye, m->t); const float ex = dot(eye, m->x), ey = dot(eye, m->y), ez = dot(eye, m->z), l2 = dot(m->x, m->x); const float zf = ez < 0 ? -d : d;
#define COL(c) uint32_t rgb = ink(c)
#define FACE(q4) do { if (glow > .5f) r3_face(q4, 4, rgb); else r3_lit(q4, 4, rgb); } while (0)
    if (fabsf(ez) > d * l2) for (int y = 0; y < q->h; y++) for (int x = 0; x < q->w;) {     // the front, or the back: runs of one colour
        const char c = dot_at(q, x, y); int e = x + 1; while (e < q->w && dot_at(q, e, y) == c) e++;
        if (c != '.') { COL(c); const float X = (float)x - ox, E = (float)e - ox, Y = oy - (float)y; const v3 p[4] = {at(m, X, Y, zf), at(m, E, Y, zf), at(m, E, Y - 1, zf), at(m, X, Y - 1, zf)}; FACE(p); }
        x = e;
    }
    for (int y = 0; y < q->h; y++) for (int x = 0; x < q->w; x++) {
        const char c = dot_at(q, x, y); if (c == '.') continue;
        const float X = (float)x - ox, Y = oy - (float)y; COL(c); rgb = mulrgb(rgb, glow > .5f ? .6f : .85f);
        if (dot_at(q, x - 1, y) == '.' && ex < X * l2) { const v3 p[4] = {at(m, X, Y, -d), at(m, X, Y, d), at(m, X, Y - 1, d), at(m, X, Y - 1, -d)}; FACE(p); }
        if (dot_at(q, x + 1, y) == '.' && ex > (X + 1) * l2) { const v3 p[4] = {at(m, X + 1, Y, -d), at(m, X + 1, Y, d), at(m, X + 1, Y - 1, d), at(m, X + 1, Y - 1, -d)}; FACE(p); }
        if (dot_at(q, x, y - 1) == '.' && ey > Y * l2) { const v3 p[4] = {at(m, X, Y, -d), at(m, X + 1, Y, -d), at(m, X + 1, Y, d), at(m, X, Y, d)}; FACE(p); }
        if (dot_at(q, x, y + 1) == '.' && ey < (Y - 1) * l2) { const v3 p[4] = {at(m, X, Y - 1, -d), at(m, X + 1, Y - 1, -d), at(m, X + 1, Y - 1, d), at(m, X, Y - 1, d)}; FACE(p); }
    }
}
void vox_burst(int s, const m34* m, float k, int seed) {
    const sprite_t* q = &sprite[s];
    for (int y = 0; y < q->h; y++) for (int x = 0; x < q->w; x++) {
        const char c = dot_at(q, x, y); if (c == '.') continue;
        const float X = (float)x - q->w * .5f + .5f, Y = q->h * .5f - (float)y - .5f, a = rnd(x + 31 * y, seed) - .5f, b = rnd(x + 31 * y, seed + 1) - .5f, e = rnd(x + 31 * y, seed + 2);
        const float g = 1 + k * (1.2f + e), size = .5f * (1 - .5f * minf(k * .3f, 1));
        const v3 p = at(m, X * g + a * k * 6, Y * g + b * k * 6 - k * k * .4f, (e - .5f) * k * 14); m34 n = turn(p, a * k * 5, b * k * 5, e * k * 3, sqrtf(dot(m->x, m->x))); r3_box(&n, size, size, size, ink(c));
    }
}
void blit(uint16_t* px, int w, int h, int x, int y, int s, int size, bool flip) {
    const sprite_t* q = &sprite[s];
    for (int j = 0; j < q->h * size; j++) for (int i = 0; i < q->w * size; i++) {
        const int X = x + i, Y = y + j; if (X < 0 || Y < 0 || X >= w || Y >= h) continue;
        const char c = dot_at(q, flip ? q->w - 1 - i / size : i / size, j / size); if (c != '.') px[Y * SW + X] = C565(ink(c));
    }
}
static const uint16_t font35[] = {      // 3 x 5, a row is 3 bits, the top row first: A to Z, 0 to 9
    0x2bed, 0x6bae, 0x3923, 0x6b6e, 0x79a7, 0x79a4, 0x396b, 0x5bed, 0x7497, 0x126a, 0x5bad, 0x4927, 0x5fed, 0x6b6d, 0x2b6a, 0x6ba4, 0x2b73, 0x6bad, 0x388e, 0x7492, 0x5b6f, 0x5b6a, 0x5bfd, 0x5aad, 0x5a92, 0x72a7,
    0x7b6f, 0x2c97, 0x73e7, 0x72cf, 0x5bc9, 0x79cf, 0x79ef, 0x7292, 0x7bef, 0x7bcf};
void digits(uint16_t* px, int w, int h, int x, int y, const char* s, uint16_t c) {
    for (; *s; s++, x += 4) {
        const int g = *s >= 'A' && *s <= 'Z' ? *s - 'A' : *s >= '0' && *s <= '9' ? *s - '0' + 26 : -1; if (g < 0) continue;
        for (int j = 0; j < 5; j++) for (int i = 0; i < 3; i++) if (font35[g] >> (14 - j * 3 - i) & 1) { const int X = x + i, Y = y + j; if (X >= 0 && Y >= 0 && X < w && Y < h) px[Y * SW + X] = c; }
    }
}

// ---- fire: the old way, a row looks at the row under it and gets a little cooler ----
uint8_t* fire_; tex_t fire_tex, flame_tex; static uint16_t *fire_px, *flame_px; static uint8_t* flame_cut; static uint16_t firec[64]; static uint32_t seed_ = 1;
uint16_t fire_col(int i) { return firec[i < 0 ? 0 : i > 63 ? 63 : i]; }
void fire_step(float heat, float wind) {
    uint8_t* f = fire_; const int top = (int)(clampf(heat, 0, 1) * 63); uint32_t s = seed_;
    for (int x = 0; x < FW; x++) { s = s * 1664525 + 1013904223; const int v = top - (int)(s >> 28); f[(FH - 1) * FW + x] = (uint8_t)(v < 0 ? 0 : v); }
    const int w = (int)(wind * 256);
    for (int y = 1; y < FH; y++) {
        uint8_t* d = f + (y - 1) * FW; const uint8_t* q = f + y * FW; s = s * 1664525 + 1013904223; uint32_t r = s;
        for (int x = 0; x < FW; x++) {
            r = r * 1103515245 + 12345; const uint32_t a = r >> 16; const int c = q[x] - (int)((a & 3) != 0) - (int)((a >> 2 & 7) == 0); const int dx = x + 1 - (int)(a >> 5 & 3 ? a >> 7 & 1 : 2 * (a >> 7 & 1)) + ((int)(a >> 8 & 255) < w);
            d[dx & (FW - 1)] = (uint8_t)(c < 0 ? 0 : c);
        }
    }
    seed_ = s; for (int i = 0; i < FW * FH; i++) fire_px[i] = firec[f[i]];
    for (int y = 0; y < 64; y++) { const uint8_t *q = f + y * FW + 20, *c = flame_cut + y * 64; uint16_t* o = flame_px + y * 64; for (int x = 0; x < 64; x++) { const int v = q[x] - c[x]; o[x] = v > 0 ? firec[v] : 0; } }
}
void flame(v3 foot, float w, float h, int light) {
    const v3 r = norm(V(cam.az.z, 0, -cam.az.x)), a = mad(foot, r, -w * .5f), b = mad(foot, r, w * .5f), u = V(0, h, 0); const v3 p[4] = {add(a, u), add(b, u), b, a};
    const bool f = (floori(foot.x * 3.7f) + floori(foot.z * 2.1f)) & 1; const float l = f ? .99f : .01f, uv[8] = {l, .02f, 1 - l, .02f, 1 - l, .98f, l, .98f}; r3_tex(p, uv, &flame_tex, light, TEX_ADD);
}

// ---- the badge ----
static tex_t face_tex, back_tex; static uint16_t *face, *back_px;
#define TS 256
#define PX(x) ((int)(((x) + 1) * .5f * TS))
#define PY(y) ((int)((1.12f - (y)) / 2.24f * TS))
static const float outline[][2] = {{-.9f, 1.12f}, {.9f, 1.12f}, {1, 1.02f}, {1, -.15f}, {.93f, -.28f}, {.93f, -.62f}, {1, -.74f}, {1, -1.02f}, {.9f, -1.12f}, {-.9f, -1.12f}, {-1, -1.02f}, {-1, -.74f}, {-.93f, -.62f}, {-.93f, -.28f}, {-1, -.15f}, {-1, 1.02f}};
#define OUT ((int)(sizeof outline / sizeof outline[0]))
#define SX0 (-.74f)
#define SX1 .74f
#define SY1 1.0f
#define SY0 .112f
static bool inside(float x, float y) { bool in = false; for (int i = 0, j = OUT - 1; i < OUT; j = i++) if ((outline[i][1] > y) != (outline[j][1] > y) && x < (outline[j][0] - outline[i][0]) * (y - outline[i][1]) / (outline[j][1] - outline[i][1]) + outline[i][0]) in = !in; return in; }
static void rect(int x0, int y0, int x1, int y1, uint32_t rgb) { for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) if ((unsigned)x < TS && (unsigned)y < TS) face[y * TS + x] = C565(rgb); }
static void key(int x, int y, int w, int h, uint32_t mark) {
    rect(x, y, x + w, y + h, 0x15121e); rect(x + 1, y + 1, x + w - 1, y + h - 2, 0x2c2838); if (mark) rect(x + w / 2 - 1, y + h / 2 - 2, x + w / 2 + 2, y + h / 2 + 1, mark);
}
static void face_make(void) {
    for (int y = 0; y < TS; y++) for (int x = 0; x < TS; x++) {
        const float fx = ((float)x + .5f) / TS * 2 - 1, fy = 1.12f - ((float)y + .5f) / TS * 2.24f; if (!inside(fx, fy)) { face[y * TS + x] = 0; continue; }
        const int r = y / 6, cx = (x + (r & 1) * 4) % 8, cy = y % 6; const bool wall = cx == 0 || (cy == 0 && cx > 4) || (cy == 3 && cx < 4 && cx > 1);     // honeycomb
        const float sh = 1.05f - .25f * (float)y / TS; face[y * TS + x] = C565(mulrgb(wall ? 0x8448c8 : 0x4c1c8c, sh));
    }
    rect(PX(SX0 - .05f), PY(SY1 + .045f), PX(SX1 + .05f), PY(SY0 - .045f), 0x08060c);
    static const uint32_t fk[8] = {0xd0d0e0, 0xff3040, 0xff9020, 0xffe030, 0x30e060, 0x40a0ff, 0xc060ff, 0xd0d0e0};
    for (int i = 0; i < 8; i++) { const int x = PX(-.86f) + i * 27 + (i > 3 ? 6 : 0); key(x, PY(-.03f), 22, 13, fk[i]); rect(x + 9, PY(-.03f) + 4, x + 14, PY(-.03f) + 8, fk[i]); }
    for (int r = 0; r < 4; r++) for (int i = 0; i < 13; i++) { const int x = PX(-.88f) + i * 16 + r * 3, y = PY(-.2f) + r * 19; if (x + 14 > PX(.86f) - (r > 1 ? 14 : 0)) continue; key(x, y, 14, 16, 0x9890b0); }
    key(PX(-.84f), PY(-.2f) + 76, 30, 15, 0); key(PX(-.84f) + 33, PY(-.2f) + 76, 82, 15, 0); key(PX(-.84f) + 118, PY(-.2f) + 76, 18, 15, 0x9890b0); for (int i = 0; i < 3; i++) key(PX(-.84f) + 139 + i * 17, PY(-.2f) + 76, 15, 15, 0xffffff);
    for (int i = 0; i < 5; i++) rect(PX(.72f), PY(-.62f) + i * 7, PX(.72f) + 16, PY(-.62f) + i * 7 + 3, 0x120820);
    static const float sc[4][2] = {{-.88f, 1.0f}, {.88f, 1.0f}, {-.88f, -1.0f}, {.88f, -1.0f}};
    for (int i = 0; i < 4; i++) { rect(PX(sc[i][0]) - 3, PY(sc[i][1]) - 3, PX(sc[i][0]) + 4, PY(sc[i][1]) + 4, 0xc8b070); rect(PX(sc[i][0]) - 1, PY(sc[i][1]) - 1, PX(sc[i][0]) + 2, PY(sc[i][1]) + 2, 0x302820); }
    rect(PX(.86f), PY(.34f), PX(.86f) + 8, PY(.34f) + 8, 0xf0e0c0); rect(PX(.86f), PY(.2f), PX(.86f) + 8, PY(.2f) + 8, 0xf0e0c0);
}
v3 badge_screen(const m34* m, float u, float v) { return at(m, mixf(SX0, SX1, u), mixf(SY1, SY0, v), -.075f); }
void badge(const m34* m, const tex_t* screen, int light) {
    const float d = .07f;
    const v3 fr = mul(m->z, -1); const float see = dot(fr, sub(cam.eye, m->t));
    if (see > 0) {
        const v3 p[4] = {at(m, -1, 1.12f, -d), at(m, 1, 1.12f, -d), at(m, 1, -1.12f, -d), at(m, -1, -1.12f, -d)}; static const float uv[8] = {0, 0, 1, 0, 1, 1, 0, 1};
        const v3 s[4] = {badge_screen(m, 0, 0), badge_screen(m, 1, 0), badge_screen(m, 1, 1), badge_screen(m, 0, 1)}; static const float su[8] = {.004f, .004f, .996f, .004f, .996f, SV - .004f, .004f, SV - .004f};
        if (screen) r3_tex(s, su, screen, 32, TEX_SOLID);
        r3_tex(p, uv, &face_tex, light, TEX_KEY);
    } else { const v3 p[4] = {at(m, 1, 1.12f, d), at(m, -1, 1.12f, d), at(m, -1, -1.12f, d), at(m, 1, -1.12f, d)}; static const float uv[8] = {0, 0, 1, 0, 1, 1, 0, 1}; r3_tex(p, uv, &back_tex, light, TEX_KEY); }
    for (int i = 0; i < OUT; i++) { const float *a = outline[i], *b = outline[i + 1 < OUT ? i + 1 : 0]; const v3 p[4] = {at(m, a[0], a[1], -d), at(m, b[0], b[1], -d), at(m, b[0], b[1], d), at(m, a[0], a[1], d)}; r3_lit(p, 4, i & 1 ? 0x6a34b0 : 0x5a2a9c); }
}
void limb(v3 a, v3 b, float ra, float rb, uint32_t rgb) {
    const v3 d = norm(sub(b, a)), u = norm(cross(d, fabsf(d.y) < .9f ? V(0, 1, 0) : V(1, 0, 0))), w = cross(d, u); v3 p[7], q[7];
    for (int i = 0; i < 7; i++) { float s, c; sincos_fast((float)i * (PI / 3), &s, &c); const v3 o = add(mul(u, c), mul(w, s)); p[i] = mad(a, o, ra); q[i] = mad(b, o, rb); }
    for (int i = 0; i < 6; i++) { const v3 o = sub(add(p[i], p[i + 1]), mul(a, 2)); if (dot(o, sub(cam.eye, p[i])) < 0) continue; const v3 f[4] = {p[i], p[i + 1], q[i + 1], q[i]}; r3_lit(f, 4, rgb); }
    r3_lit(q, 6, rgb);
}
void hand(const m34* m, float s, float sq, uint32_t rgb) {      // the badge's own space: the palm behind it, the thumb before it
#define J(x, y, z) at(m, (x) * s, y, z)
    const v3 wrist = J(1.75f, -2.5f, .55f), palm = J(1.12f, -.95f, .34f); limb(wrist, palm, .36f, .33f, rgb); limb(palm, J(1.02f, -.35f, .32f), .33f, .24f, rgb);
    limb(palm, J(1.2f, -.72f, -.06f), .2f, .15f, rgb); limb(J(1.2f, -.72f, -.06f), J(1.0f, -.45f - .05f * sq, -.2f + .04f * sq), .15f, .125f, rgb); limb(J(1.0f, -.45f - .05f * sq, -.2f + .04f * sq), J(.8f, -.26f - .05f * sq, -.17f + .05f * sq), .125f, .085f, rgb);
    for (int i = 0; i < 4; i++) { const float y = -.82f + .27f * (float)i, r = .115f - .008f * (float)i; limb(J(1.1f, y - .05f, .36f), J(.72f, y + .05f, .3f), r, r, rgb); limb(J(.72f, y + .05f, .3f), J(.3f, y + .13f, .22f), r, r * .8f, rgb); }
}
static tex_t label_tex[6]; static uint16_t* label_px[6]; static const uint8_t label_of[6] = {S_HEART, S_GHOST, S_KEY, S_BUG, S_HERO, S_STAR};
void cart(const m34* m, int label, float open) {
    (void)open; static const uint32_t shell[6] = {0x787890, 0x504878, 0x907848, 0x486858, 0x5868a0, 0x885060}; const uint32_t c = shell[label % 6];
    m34 n = *m; r3_box(&n, .8f, .72f, .16f, c); n.t = at(m, 0, -.8f, 0); r3_box(&n, .62f, .12f, .1f, mulrgb(c, .55f)); n.t = at(m, 0, .8f, 0); r3_box(&n, .72f, .09f, .13f, mulrgb(c, 1.15f));
    const float z = dot(m->z, sub(cam.eye, m->t)) > 0 ? .165f : -.165f, f = z > 0 ? -1 : 1; const v3 p[4] = {at(m, -.58f * f, .56f, z), at(m, .58f * f, .56f, z), at(m, .58f * f, -.46f, z), at(m, -.58f * f, -.46f, z)}; static const float uv[8] = {0, 0, 1, 0, 1, 1, 0, 1};
    r3_tex(p, uv, &label_tex[label % 6], 27, TEX_SOLID);
}
void crt(const m34* m, const tex_t* s, int light) {
    m34 n = *m; r3_box(&n, 1.3f, 1.0f, .5f, 0x4a3830); n.t = at(m, 0, -.02f, .8f); r3_box(&n, .95f, .75f, .5f, 0x2c2420); n.t = at(m, 0, -1.08f, .1f); r3_box(&n, 1.0f, .1f, .5f, 0x241c18);
    v3 g[4] = {at(m, -1.08f, .84f, -.505f), at(m, .78f, .84f, -.505f), at(m, .78f, -.84f, -.505f), at(m, -1.08f, -.84f, -.505f)}; r3_face(g, 4, 0x0c0a0c);
    // the tube bulges: 4 x 3 pieces
    for (int j = 0; j < 3; j++) for (int i = 0; i < 4; i++) {
        v3 p[4]; float uv[8]; for (int k = 0; k < 4; k++) { const float u = (float)(i + (k == 1 || k == 2)) / 4, v = (float)(j + (k > 1)) / 3, a = u * 2 - 1, b = v * 2 - 1, q = 1 - .06f * (a * a + b * b) * .5f; p[k] = at(m, -.15f + a * .86f * q, -b * .76f * q, -.51f - .11f * (1 - a * a) * .5f - .11f * (1 - b * b) * .5f); uv[k * 2] = .5f + (u - .5f) * .68f;      // the tube is less wide than the badge's screen: its middle
            uv[k * 2 + 1] = (v * .99f + .005f) * SV; }
        r3_tex(p, uv, s, light, TEX_SOLID);
    }
    for (int i = 0; i < 2; i++) { n = *m; n.t = at(m, 1.04f, .55f - .42f * (float)i, -.53f); r3_box(&n, .13f, .13f, .05f, 0xa09080); }
    for (int i = 0; i < 6; i++) { n.t = at(m, 1.04f, -.2f - .1f * (float)i, -.51f); r3_box(&n, .16f, .02f, .02f, 0x181210); }
    limb(at(m, .1f, 1, .2f), at(m, .8f, 1.9f, .2f), .025f, .015f, 0xa0a0a8); limb(at(m, -.1f, 1, .2f), at(m, -.7f, 1.95f, .2f), .025f, .015f, 0xa0a0a8);
}
void cabinet(const m34* m, const tex_t* s, uint32_t rgb) {
    static const float side[][2] = {{-.55f, 0}, {.6f, 0}, {.6f, 3.2f}, {-.35f, 3.2f}, {-.35f, 2.75f}, {-.05f, 2.65f}, {-.28f, 1.75f}, {-.7f, 1.45f}, {-.7f, 1.2f}, {-.5f, 1.1f}};      // z, y
    const int N = 10;
    for (int k = -1; k <= 1; k += 2) { const float x = .65f * (float)k; if (dot(m->x, sub(cam.eye, at(m, x, 0, 0))) * (float)k < 0) continue;
        static const uint8_t parts[4][5] = {{0, 1, 9, 255, 255}, {1, 2, 5, 6, 9}, {2, 3, 4, 5, 255}, {9, 6, 7, 8, 255}};
        for (int i = 0; i < 4; i++) { v3 p[5]; int n = 0; for (; n < 5 && parts[i][n] != 255; n++) p[n] = at(m, x, side[parts[i][n]][1], side[parts[i][n]][0]); r3_lit(p, n, rgb); }
        for (int i = 2; i < 9; i++) r3_line(at(m, x * 1.01f, side[i][1], side[i][0]), at(m, x * 1.01f, side[i + 1][1], side[i + 1][0]), rgb, .03f);
    }
    for (int i = 0; i < N; i++) {
        const float *a = side[i], *b = side[(i + 1) % N]; const v3 p[4] = {at(m, -.62f, a[1], a[0]), at(m, .62f, a[1], a[0]), at(m, .62f, b[1], b[0]), at(m, -.62f, b[1], b[0])};
        if (i == 5) { const v3 q[4] = {at(m, -.55f, a[1] - .03f, a[0] - .012f), at(m, .55f, a[1] - .03f, a[0] - .012f), at(m, .55f, b[1] + .05f, b[0] - .012f), at(m, -.55f, b[1] + .05f, b[0] - .012f)}; static const float uv[8] = {.004f, .004f, .996f, .004f, .996f, SV - .004f, .004f, SV - .004f}; r3_face(p, 4, 0x100a18); r3_tex(q, uv, s, 32, TEX_SOLID); }
        else if (i == 3) r3_face(p, 4, mulrgb(rgb, 1.5f)); else r3_lit(p, 4, i == 6 ? 0x302840 : 0x1c1428);
    }
    m34 n = *m; n.t = at(m, -.25f, 1.72f, -.5f); r3_box(&n, .03f, .12f, .03f, 0xc0c0c8); n.t = at(m, -.25f, 1.86f, -.5f); r3_box(&n, .06f, .06f, .06f, 0xff3040); for (int i = 0; i < 3; i++) { n.t = at(m, .08f + .16f * (float)i, 1.64f, -.52f); r3_box(&n, .05f, .04f, .05f, i == 0 ? 0xffe030 : i == 1 ? 0x30e060 : 0x40a0ff); }
}

// ---- small screens ----
tex_t live[4]; uint16_t* wide; static uint8_t sin8[256]; static uint16_t pal_[256];
void show(int which, int on, float t) { fx(which, (uint16_t*)live[on].px, SW, SW, SH, t); }
void wide_back(uint16_t* px, int x0, int y0, int w, int h) { for (int y = 0; y < h; y++) { const uint16_t* s = wide + ((y0 + y) >> 1) * 200 + (x0 >> 1); uint16_t* d = px + y * TW; for (int x = 0; x < w; x += 2) d[x] = d[x + 1] = *s++; } }
static void put_fig(uint16_t* px, int st, int w, int h, int x, int y, int s, bool flip) {
    const sprite_t* q = &sprite[s];
    for (int j = 0; j < q->h; j++) for (int i = 0; i < q->w; i++) { const int X = x + i, Y = y + j; if (X < 0 || Y < 0 || X >= w || Y >= h) continue; const char c = q->s[j * q->w + (flip ? q->w - 1 - i : i)]; if (c != '.') px[Y * st + X] = C565(ink(c)); }
}
static void bar(uint16_t* px, int st, int w, int h, int x0, int y0, int x1, int y1, uint16_t c) { if (x0 < 0) x0 = 0; if (y0 < 0) y0 = 0; if (x1 > w) x1 = w; if (y1 > h) y1 = h; for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) px[y * st + x] = c; }
static void thin(uint16_t* px, int st, int w, int h, float x0, float y0, float x1, float y1, uint16_t c) { const float n = maxf(fabsf(x1 - x0), fabsf(y1 - y0)) + 1; for (float i = 0; i <= n; i++) { const int X = (int)(x0 + (x1 - x0) * i / n), Y = (int)(y0 + (y1 - y0) * i / n); if ((unsigned)X < (unsigned)w && (unsigned)Y < (unsigned)h) px[Y * st + X] = c; } }
static void words35(uint16_t* px, int st, int w, int h, int x, int y, const char* s, int z, uint16_t c) {
    for (; *s; s++, x += 4 * z) { const int g = *s >= 'A' && *s <= 'Z' ? *s - 'A' : *s >= '0' && *s <= '9' ? *s - '0' + 26 : -1; if (g < 0) continue; for (int j = 0; j < 5; j++) for (int i = 0; i < 3; i++) if (font35[g] >> (14 - j * 3 - i) & 1) bar(px, st, w, h, x + i * z, y + j * z, x + i * z + z, y + j * z + z, c); }
}
void fx(int which, uint16_t* px, int st, int w, int h, float t) {
    const int cx = w / 2, cy = h / 2; const float s = (float)w / 128;
    switch (which) {
        case X_FIRE: for (int y = 0; y < h; y++) { const uint16_t* q = fire_px + (y * FH / h) * FW; for (int x = 0; x < w; x++) px[y * st + x] = q[x * FW / w]; } break;
        case X_PLASMA: {
            for (int i = 0; i < 256; i++) pal_[i] = C565(mixrgb(0x200840, hue((float)i / 256 + t * .1f), .25f + .75f * (float)sin8[(i * 2) & 255] / 255));
            const int a = (int)(t * 40), b = (int)(t * 27), c = (int)(t * 51), z = (int)(512 / s);
            for (int y = 0; y < h; y++) { const int v = sin8[(y * z / 256 * 2 + a) & 255]; for (int x = 0; x < w; x++) px[y * st + x] = pal_[(v + sin8[(x * z / 256 + b) & 255] + sin8[((x + y) * z / 512 + c) & 255]) >> 1 & 255]; }
        } break;
        case X_ROTO: {
            float sn, cs; sincos_fast(t * .9f, &sn, &cs); const float z = (1.1f + .8f * sinx(t * .7f)) / s; const int du = (int)(cs * z * 65536), dv = (int)(sn * z * 65536);
            for (int y = 0; y < h; y++) { int u = (int)((-(float)cx * cs - (float)(y - cy) * sn) * z * 65536) + (int)(t * 900000), v = (int)((-(float)cx * sn + (float)(y - cy) * cs) * z * 65536);
                for (int x = 0; x < w; x++, u += du, v += dv) { const int U = u >> 17, Vv = v >> 17, a = U & 15, b = Vv & 15; const bool odd = ((U >> 4) ^ (Vv >> 4)) & 1; const char c = a < 13 && b >= 2 && b < 13 ? sprite[S_HEART].s[(b - 2) * 13 + a] : '.'; px[y * st + x] = c != '.' ? C565(ink(c)) : odd ? C565(0x3010a0) : C565(0x18c0d8); } }
        } break;
        case X_TUNNEL: for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            const float a = ((float)(x - cx) + 6 * s * sinx(t)) / s, b = ((float)(y - cy) + 5 * s * cosx(t * 1.3f)) / s, ax = fabsf(a), ay = fabsf(b), r2 = a * a + b * b + 4, r = ax > ay ? ax + .43f * ay : ay + .43f * ax;
            float an = ax > ay ? b / (ax + .1f) : 2 - a / (ay + .1f); if (ax > ay ? a < 0 : b < 0) an += 4;
            const int d = (int)(900 * r / r2 + t * 26), u = (int)(an * 4 + t * 3); const int k = (int)(minf(r * .9f, 32)); const uint16_t c = ((d >> 2) ^ (u >> 1)) & 1 ? C565(0xf71ff1) : (d >> 2) & 1 ? C565(0x2a0a70) : C565(0x31fbfb); px[y * st + x] = dim565(c, (uint32_t)k);
        } break;
        case X_COPPER: {
            memset(px, 0, 0); for (int y = 0; y < h; y++) { const uint16_t c = C565(mixrgb(0x080018, 0x301060, (float)y / (float)h)); for (int x = 0; x < w; x++) px[y * st + x] = c; }
            for (int i = 0; i < 7; i++) { const int yc = (int)((float)cy + (float)h * .36f * sinx(t * 1.9f + (float)i * .42f)), r = (int)(6 * s); const uint32_t col = hue((float)i / 7); for (int y = -r; y <= r; y++) if ((unsigned)(yc + y) < (unsigned)h) { const float k = 1 - fabsf((float)y) / (float)(r + 1); const uint16_t c = C565(k > .7f ? mixrgb(col, 0xffffff, (k - .7f) * 2) : mulrgb(col, k * 1.4f)); for (int x = 0; x < w; x++) px[(yc + y) * st + x] = c; } }
            static const char msg[] = "GREETINGS TO EVERYONE WHO KEEPS OLD MACHINES ALIVE     PRESS START     "; const int n = (int)sizeof msg - 1, z = (int)(3 * s), off = (int)(t * 60 * s);
            for (int i = 0; i <= w / (4 * z) + 1; i++) { char c[2] = {msg[(off / (4 * z) + i) % n], 0}; const int x = i * 4 * z - off % (4 * z); words35(px, st, w, h, x, (int)((float)cy - 8 * s + 12 * s * sinx((float)x * .045f / s + t * 4)), c, z, 0xffff); }
        } break;
        case X_BALL: {
            for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) px[y * st + x] = x % (int)(12 * s) == 0 || y % (int)(12 * s) == 0 ? C565(0xb030c0) : C565(0x282040);
            const float R = 22 * s, bx = (float)w * (.5f + .3f * sinx(t * 1.1f)), by = (float)h - R - ((float)h - 2 * R) * fabsf(sinx(t * 2.6f)) * .95f, rot = t * 1.4f;
            for (int k = 0; k < 2; k++) for (int y = (int)-R; y <= (int)R; y++) for (int x = (int)-R; x <= (int)R; x++) { const float r2 = (float)(x * x + y * y) / (R * R); if (r2 > 1) continue; const int X = (int)bx + x + (k ? 0 : (int)(9 * s)), Y = (int)by + y + (k ? 0 : (int)(3 * s)); if ((unsigned)X >= (unsigned)w || (unsigned)Y >= (unsigned)h) continue;
                if (!k) { px[Y * st + X] = dim565(px[Y * st + X], 14); continue; }
                const float fx_ = (float)x / R, fy = (float)y / R, a = fx_ * .94f + fy * .34f, b = fy * .94f - fx_ * .34f, zz = sqrtf(maxf(1 - r2, 0)), lon = atan2f(a, zz) + rot, lat = asinf(clampf(b, -1, 1)); const bool c = (floori(lon * 8 / PI) + floori(lat * 8 / PI)) & 1; px[Y * st + X] = C565(mulrgb(c ? 0xff2850 : 0xffffff, .45f + .6f * maxf(0, zz * .7f - fx_ * .4f - fy * .5f))); }
        } break;
        case X_BUGS: {
            bar(px, st, w, h, 0, 0, w, h, C565(0x050310)); for (int i = 0; i < 40; i++) { const int x = (int)(rnd(i, 1) * (float)w), y = (int)(fractf(rnd(i, 2) + t * (.05f + .1f * rnd(i, 3))) * (float)h); px[y * st + x] = C565(0x8080b0); }
            const int step = (int)(t * 3.2f) % 16, off = step < 8 ? step * 3 : (16 - step) * 3; const int shot = (int)(fractf(t * 1.6f) * (float)(h - 14)), hit = (int)(t * 1.6f);
            for (int r = 0; r < 3; r++) for (int i = 0; i < 6; i++) { const int id = r * 6 + i; if ((uint32_t)id * 7 % 18 < (uint32_t)(hit % 15)) continue; put_fig(px, st, w, h, off + 4 + i * 17, 6 + r * 13 + (step & 1), S_BUG, false); }
            const int gx = w / 2 + (int)(40 * s * sinx(t * 1.6f)); bar(px, st, w, h, gx - 6, h - 6, gx + 7, h - 2, C565(0x38e8ff)); bar(px, st, w, h, gx - 1, h - 9, gx + 2, h - 6, C565(0x38e8ff)); bar(px, st, w, h, gx, h - 12 - shot, gx + 1, h - 6 - shot, 0xffff);
        } break;
        case X_PLAT: {
            for (int y = 0; y < h; y++) { const uint16_t c = C565(mixrgb(0x401878, 0xff6a90, (float)y / (float)h)); for (int x = 0; x < w; x++) px[y * st + x] = c; }
            const int g = h - 12; for (int x = 0; x < w; x++) { const int m = (int)(14 + 9 * sinx(((float)x + t * 9) * .07f) + 5 * sinx(((float)x + t * 9) * .19f)); bar(px, st, w, h, x, g - m, x + 1, g, C565(0x502080)); }
            const float sc = t * 42; for (int x = 0; x < w; x++) { const int wx = x + (int)sc, b = wx / 16; const bool hole = rnd(b, 5) > .86f; if (!hole) bar(px, st, w, h, x, g, x + 1, h, (wx % 16 == 0) ? C565(0x186048) : C565(0x30b070)); if (!hole) bar(px, st, w, h, x, g, x + 1, g + 2, C565(0x90ff90)); if (rnd(b, 8) > .72f) bar(px, st, w, h, x, g - 30, x + 1, g - 24, (wx % 16) < 1 ? C565(0x803010) : C565(0xf0a040)); }
            for (int b = (int)sc / 16; b < (int)(sc + (float)w) / 16 + 1; b++) if (rnd(b, 8) > .72f && b * 16 - (int)sc > 40) put_fig(px, st, w, h, b * 16 - (int)sc + 2, g - 44 + (int)(2 * sinx(t * 6)), S_STAR, false);
            const float j = fractf(t * 1.6f), jh = 26 * 4 * j * (1 - j); put_fig(px, st, w, h, 30, g - 13 - (int)jh, (int)(t * 8) & 1 ? S_HERO : S_HERO2, false);
        } break;
        case X_MAZE: {
            bar(px, st, w, h, 0, 0, w, h, C565(0x060218)); const int c = 13; const uint16_t e = C565(0x4060ff);
            for (int y = 0; y < h / c + 1; y++) for (int x = 0; x < w / c + 1; x++) { const uint32_t q = hash2(x, y + 77); if (q & 1) bar(px, st, w, h, x * c, y * c, x * c + c + 1, y * c + 2, e); else bar(px, st, w, h, x * c, y * c, x * c + 2, y * c + c + 1, e); if (q & 2) bar(px, st, w, h, x * c + 7, y * c + 7, x * c + 9, y * c + 9, C565(0xffe0a0)); }
            put_fig(px, st, w, h, (int)(fractf(t * .2f) * (float)(w + 30)) - 15, 31, S_GHOST, false); put_fig(px, st, w, h, (int)(fractf(t * .2f + .22f) * (float)(w + 30)) - 15, 31, S_HERO, false);
        } break;
        case X_TWIST: for (int y = 0; y < h; y++) {
            bar(px, st, w, h, 0, y, w, y + 1, C565(mixrgb(0x100428, 0x401050, (float)y / (float)h))); const float a = t * 1.7f + sinx(t * .9f + (float)y * .025f / s) * 1.8f; float q[4]; for (int i = 0; i < 4; i++) q[i] = (float)cx + 32 * s * sinx(a + (float)i * PI / 2);
            for (int i = 0; i < 4; i++) { const float l = q[i], r = q[(i + 1) & 3]; if (r > l) { const float k = (r - l) / (46 * s); const uint32_t cc = hue((float)i / 4 + .1f); for (int x = (int)l; x < (int)r; x++) if ((unsigned)x < (unsigned)w) { const float u = ((float)x - l) / (r - l); const bool ch = ((int)(u * 4) ^ (int)((float)y / (8 * s))) & 1; px[y * st + x] = C565(mulrgb(cc, k * (ch ? 1.0f : .55f))); } } }
        } break;
        case X_CUBE: {
            bar(px, st, w, h, 0, 0, w, h, C565(0x04020c)); const m34 m = turn(V(0, 0, 0), t * 1.3f, t * .9f, t * .4f, 1); float P[8][2]; for (int i = 0; i < 8; i++) { const v3 p = at(&m, i & 1 ? 1 : -1, i & 2 ? 1 : -1, i & 4 ? 1 : -1); const float q = 75 * s / (p.z + 3.6f); P[i][0] = (float)cx + p.x * q; P[i][1] = (float)cy - p.y * q; }
            for (int i = 0; i < 8; i++) for (int b = 1; b < 8; b <<= 1) if (!(i & b)) thin(px, st, w, h, P[i][0], P[i][1], P[i | b][0], P[i | b][1], C565(hue((float)b / 9 + t * .2f)));
            words35(px, st, w, h, 4, h - 9, "3D ACCELERATED", 1, C565(0x60ff90));
        } break;
        case X_BRICK: {
            bar(px, st, w, h, 0, 0, w, h, C565(0x0a0620)); const int gone = (int)(t * 2.2f) % 34; for (int r = 0; r < 4; r++) for (int i = 0; i < 9; i++) if ((r * 9 + i) * 11 % 36 >= gone) bar(px, st, w, h, 2 + i * 14, 6 + r * 6, 14 + i * 14, 11 + r * 6, C565(hue((float)r / 5)));
            const float bx = fabsf(fractf(t * .43f) * 2 - 1) * (float)(w - 6) + 3, by = fabsf(fractf(t * .8f) * 2 - 1) * (float)(h - 38) + 30; bar(px, st, w, h, (int)bx - 1, (int)by - 1, (int)bx + 2, (int)by + 2, 0xffff); bar(px, st, w, h, (int)bx - 10, h - 6, (int)bx + 10, h - 3, C565(0x31fbfb));
        } break;
        case X_HEART: {
            bar(px, st, w, h, 0, 0, w, h, C565(0x10021c)); const float b = M.beat; const int g = (int)(9 * s); for (int i = 0; i <= w / g; i++) bar(px, st, w, h, i * g, 0, i * g + 1, h, C565(0x2a0c48)); for (int i = 0; i <= h / g; i++) bar(px, st, w, h, 0, i * g, w, i * g + 1, C565(0x2a0c48));
            float py = 0; for (int x = 0; x < w; x++) { const float p = fractf(((float)x / (float)w - t / (4 * BEAT)) * 2 + 10), q = p < .06f ? p / .06f * -.2f : p < .11f ? (p - .06f) * 24 - .2f : p < .17f ? 1 - (p - .11f) * 24 : p < .22f ? -.44f + (p - .17f) * 8.8f : 0, yy = (float)h * .86f - q * 14 * s; if (x) thin(px, st, w, h, (float)x - 1, py, (float)x, yy, C565(0x40ff90)); py = yy; }
            const float z = (2.6f + 1.1f * b) * s; const sprite_t* q = &sprite[S_HEART]; const int x0 = (int)((float)cx - 6.5f * z), y0 = (int)((float)h * .4f - 5.5f * z); for (int y = 0; y < (int)(11 * z); y++) for (int x = 0; x < (int)(13 * z); x++) { const char c = q->s[(int)((float)y / z) * 13 + (int)((float)x / z)]; if (c != '.' && (unsigned)(x0 + x) < (unsigned)w && (unsigned)(y0 + y) < (unsigned)h) px[(y0 + y) * st + x0 + x] = C565(mulrgb(ink(c), 1 + .5f * b)); }
        } break;
        case X_NOISE: { uint32_t r = hash((uint32_t)(t * 60)); const int roll = (int)(fractf(t * .7f) * (float)h); for (int y = 0; y < h; y++) { const int d = (y - roll + h) % h; const uint32_t add_ = d < 9 ? 10 : 0; for (int x = 0; x < w; x++) { r = r * 1664525 + 1013904223; uint32_t v = (r >> 27) * 3 / 4 + add_; v = v > 31 ? 31 : v; px[y * st + x] = (uint16_t)(v << 11 | v << 6 | v); } } } break;
        default: bar(px, st, w, h, 0, 0, w, h, 0); break;
    }
}

bool art_init(void) {
    fire_ = plat_big(FW * FH); fire_px = plat_big(FW * FH * 2); face = plat_big(TS * TS * 2); wide = plat_big(200 * 120 * 2); if (!fire_ || !fire_px || !face || !wide) return false;
    for (int i = 0; i < 64; i++) { const float k = (float)i / 63; firec[i] = C565((uint32_t)(255 * clampf(k * 2.1f, 0, 1)) << 16 | (uint32_t)(255 * clampf(k * 1.9f - .62f, 0, 1)) << 8 | (uint32_t)(255 * clampf(k * 3.2f - 2.3f, 0, 1) + 40 * k * (1 - k))); }
    firec[0] = 0; fire_tex = (tex_t){fire_px, 7, 6}; flame_px = plat_big(64 * 64 * 2); flame_cut = plat_big(64 * 64); if (!flame_px || !flame_cut) return false;
    flame_tex = (tex_t){flame_px, 6, 6}; for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) { const float h = 1 - (float)y / 63, w = (h < .18f ? .72f + 1.2f * h : .94f * (1 - (h - .18f) * .95f)), d = fabsf((float)x - 31.5f) / 32 / maxf(w, .05f); flame_cut[y * 64 + x] = (uint8_t)clampf(64 * d * d * d * d, 0, 64); }
    for (int i = 0; i < 256; i++) sin8[i] = (uint8_t)(127.5f + 127.4f * sinf((float)i * PI / 128));
    face_make(); face_tex = (tex_t){face, 8, 8}; back_px = plat_big(128 * 128 * 2); if (!back_px) return false;
    back_tex = (tex_t){back_px, 7, 7}; for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) { const float fx_ = ((float)x + .5f) / 64 - 1, fy = 1.12f - ((float)y + .5f) / 128 * 2.24f; const int r = y / 6, cx = (x + (r & 1) * 4) % 8, cy = y % 6; const bool wall = cx == 0 || (cy == 0 && cx > 4) || (cy == 3 && cx < 4 && cx > 1); back_px[y * 128 + x] = !inside(fx_, fy) ? 0 : C565(mulrgb(wall ? 0x7a40c0 : 0x44187e, 1.05f - .3f * (float)y / 128)); }
    for (int y = 0; y < 22; y++) for (int x = 0; x < 26; x++) { const char c = sprite[S_HEART].s[y / 2 * 13 + x / 2]; if (c != '.') back_px[(y + 34) * 128 + x + 51] = C565(0x200a3c); } digits(back_px, 128, 128, 49, 64, "TANMATSU", C565(0xc8a0ff));
    for (int i = 0; i < 4; i++) { uint16_t* p = plat_big(128 * 128 * 2); if (!p) return false; live[i] = (tex_t){p, 7, 7}; }
    for (int l = 0; l < 6; l++) {
        uint16_t* p = label_px[l] = plat_big(32 * 32 * 2); if (!p) return false;
        for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++) p[y * 32 + x] = C565(y < 5 ? 0xf0f0ff : (y == 5) ? 0x201040 : mixrgb(mulrgb(hue((float)l / 6 + .5f), .5f), mulrgb(hue((float)l / 6 + .62f), 1.0f), (float)y / 32 + ((x ^ y) & 1 ? .06f : 0)));
        const sprite_t* q = &sprite[label_of[l]]; const int z = q->w > 13 || q->h > 13 ? 1 : 2; const int X = 16 - q->w * z / 2, Y = 19 - q->h * z / 2; for (int y = 0; y < q->h * z; y++) for (int x = 0; x < q->w * z; x++) { const char c = q->s[y / z * q->w + x / z]; if (c != '.' && (unsigned)(X + x) < 32 && (unsigned)(Y + y) < 32) p[(Y + y) * 32 + X + x] = C565(ink(c)); }
        for (int x = 3; x < 29; x++) if (rnd(x / 3, l) > .3f) p[2 * 32 + x] = p[3 * 32 + x] = C565(0x402060);
        label_tex[l] = (tex_t){p, 5, 5};
    }
    return true;
}
