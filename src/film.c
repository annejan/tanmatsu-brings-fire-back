// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
//
// The film: which scene when, the song's words on the screen, the LEDs.
#include "scenes.h"
bool r3_init(void);
static const struct { float at; scene_fn fn; const char* name; } film[] = {
    {0, NULL, "boot"}, {B(4), s_rise, "rise"}, {B(12), s_bin, "bin"}, {B(16), s_8bit, "8bit"}, {B(20), s_crt, "crt"}, {B(24), s_ghost, "ghost"},
    {B(28), s_fire, "fire"}, {B(30), s_track, "track"}, {B(32), s_hand, "hand"}, {B(34), s_waste, "waste"},
    {B(36), s_side, "side"}, {B(40), s_key, "key"}, {B(44), s_save, "save"}, {B(48), s_chase, "chase"},
    {B(52), s_ring, "ring"}, {B(54), s_loop, "loop"}, {B(56), s_wall, "wall"}, {B(58), s_storm, "storm"},
    {B(60), s_cable, "cable"}, {B(62), s_doors, "doors"}, {162.06f, s_arcade, "arcade"}, {166.9f, s_was, "was"},
    {B(68), s_name, "name"}, {B(70), s_parade, "parade"}, {B(72), s_hold, "hold"}, {B(74), s_bloom, "bloom"},
    {B(76), s_grip, "grip"}, {B(78), s_trip, "trip"}, {B(80), s_palm, "palm"}, {B(82), s_calm, "calm"}, {1e9f, NULL, ""}};
#define SCENES ((int)(sizeof film / sizeof film[0]) - 1)

// The words, when they are sung (heard by a recogniser, checked against the text). big: a chorus
enum { SMALL, BIG, HUGE_ };
static const struct { float from, to; const char* s; uint8_t how; int16_t y; uint32_t rgb; } sung[] = {
    {10.9f, 16.6f, "PIXEL HEARTBEAT", HUGE_, 46, 0xffffff}, {12.4f, 16.6f, "NURDBOT FEAT. THE JINX", SMALL, 134, 0x31fbfb},
    {30.0f, 35.6f, "Dusty cartridges in a plastic bin", SMALL, 424, 0xffe8c8}, {40.0f, 45.4f, "Where the 8-bit adventures begin", SMALL, 424, 0xffffff}, {50.9f, 55.0f, "CRT flicker in a darkened room", SMALL, 424, 0xd0e0ff}, {55.1f, 59.9f, "Waiting for the sonic boom", SMALL, 424, 0xd0e0ff},
    {61.3f, 65.3f, "Press start to wake the ghost", SMALL, 424, 0xffffff}, {65.5f, 69.8f, "The world I loved the most", SMALL, 424, 0xffffff},
    {70.0f, 72.5f, "TANMATSU BRINGS", BIG, 364, 0xffffff}, {71.4f, 75.1f, "THE FIRE BACK", BIG, 416, 0xffe8a0}, {75.3f, 79.4f, "RUNNING ON", BIG, 364, 0xff80e0}, {76.05f, 79.4f, "A NEON TRACK", BIG, 416, 0xff80e0}, {79.7f, 82.5f, "EVERY MEMORY", BIG, 364, 0xffffff}, {81.2f, 82.5f, "IN MY HAND", BIG, 416, 0xffffff}, {82.5f, 89.0f, "ACROSS A", BIG, 364, 0x80ffc8}, {84.75f, 89.0f, "DIGITAL WASTELAND", BIG, 416, 0x80ffc8},
    {89.8f, 97.0f, "Side-scrolling levels and a hidden key", SMALL, 24, 0xffffff}, {100.1f, 106.0f, "Unlocking every secret mystery", SMALL, 424, 0xffe890}, {109.9f, 115.6f, "Save points glowing like a distant star", SMALL, 424, 0xb0f0ff}, {116.5f, 120.0f, "Taking me back to where we are", SMALL, 424, 0xffffff},
    {121.8f, 125.6f, "Press start to wake the ghost", SMALL, 424, 0xffffff}, {126.0f, 129.8f, "The world I loved the most", SMALL, 424, 0xffffff},
    {130.0f, 132.5f, "TANMATSU BRINGS", BIG, 364, 0xffffff}, {131.4f, 134.8f, "THE FIRE BACK", BIG, 416, 0xffe8a0}, {134.9f, 139.2f, "RUNNING ON", BIG, 364, 0xffe060}, {136.05f, 139.2f, "A NEON TRACK", BIG, 416, 0xffe060}, {139.6f, 142.4f, "EVERY MEMORY", BIG, 364, 0xffffff}, {141.2f, 142.4f, "IN MY HAND", BIG, 416, 0xffffff}, {142.5f, 149.2f, "ACROSS A", BIG, 364, 0xffa0a0}, {144.75f, 149.2f, "DIGITAL WASTELAND", BIG, 416, 0xffa0a0},
    {149.8f, 154.9f, "No more cables trailing on the floor", SMALL, 424, 0xffffff}, {155.1f, 159.6f, "Open up a thousand different doors", SMALL, 424, 0xffffff}, {160.0f, 163.9f, "From the arcade buzz", SMALL, 424, 0xff80e0}, {163.4f, 165.2f, "(the buzz)", SMALL, 380, 0x31fbfb}, {165.3f, 169.9f, "To the way it was", SMALL, 424, 0xffffff},
    {169.9f, 172.5f, "TANMATSU BRINGS", BIG, 364, 0xffffff}, {171.4f, 175.0f, "THE FIRE BACK", BIG, 416, 0xffe8a0}, {175.1f, 179.4f, "RUNNING ON", BIG, 364, 0xff80e0}, {176.05f, 179.4f, "A NEON TRACK", BIG, 416, 0xff80e0}, {179.6f, 182.5f, "EVERY MEMORY", BIG, 364, 0xffffff}, {181.2f, 182.5f, "IN MY HAND", BIG, 416, 0xffffff}, {182.6f, 189.6f, "ACROSS A", BIG, 364, 0x80ffc8}, {184.75f, 189.6f, "DIGITAL WASTELAND", BIG, 416, 0x80ffc8},
    {189.9f, 194.6f, "Hold the magic in your grip", SMALL, 424, 0xffffff}, {194.9f, 199.8f, "On a retro cosmic trip", SMALL, 424, 0xffffff}, {200.0f, 202.7f, "Pixel heartbeat in my palm", SMALL, 424, 0xffb0c8}, {202.8f, 207.6f, "In the electric calm", SMALL, 424, 0xd0c0ff}};
static void words(float t, frame_t* f) {
    for (size_t i = 0; i < sizeof sung / sizeof sung[0] && f->nwords < WORDS - 2; i++) {
        const float a = sung[i].from - .12f, b = sung[i].to; if (t < a || t > b) continue;
        const float in = (t - a) / minf(1.6f, (b - a) * .45f), al = minf(1, (b - t) * 3.5f); const int how = sung[i].how, r = (int)(255 * minf(in, 1));
        f->words[f->nwords++] = (word_t){sung[i].s, 400, sung[i].y, (int16_t)(how == HUGE_ ? 60 : how == BIG ? 40 : 26), (uint8_t)(255 * al), ALIGN_MID, (uint8_t)(r < 1 ? 1 : r), how == HUGE_ ? 14 : how == BIG ? 24 : 30, sung[i].rgb};
    }
    if (t > B(24) && t < B(27) && fractf(M.n * 2) < .6f) f->words[f->nwords++] = (word_t){"PRESS START", 400, 40, 34, 230, ALIGN_MID, 255, 90, 0xffe060};
}
const char* demo_scene(float t) { int i = 0; while (i + 1 < SCENES && t >= film[i + 1].at) i++; return film[i].name; }
static uint16_t* white_to; static uint32_t white_k; static uint16_t white_c; static volatile int white_row;
static HOT void white_core(int core) {
    (void)core; const uint32_t q = white_k, p = 32 - q, rb = (white_c & 0xf81fu) * q, g = (white_c & 0x07e0u) * q;
    for (int b; (b = __atomic_fetch_add(&white_row, 1, __ATOMIC_RELAXED)) < H / 8;) { uint16_t* o = white_to + b * 8 * W; for (int i = 0; i < W * 8; i++) { const uint32_t a = o[i]; o[i] = (uint16_t)((((a & 0xf81f) * p + rb) >> 5 & 0xf81f) | (((a & 0x07e0) * p + g) >> 5 & 0x07e0)); } }
}
void white(uint16_t* out, float k, uint32_t rgb) {      // a pass over the picture: only in the short time of a cut
    if (k <= .02f) return;
    white_to = out; white_k = (uint32_t)(32 * minf(k, 1)); white_c = C565(rgb); white_row = 0; plat_both(white_core);
}
bool demo_init(void) { return r3_init() && glow_init() && art_init() && world_init() && calm_init(); }
static void leds(float t, frame_t* f) {
    static const uint32_t col[] = {C_PINK, C_CYAN, 0xffc060, 0x3050ff, 0x6080ff, 0x8040ff, C_FIRE, 0xff30c0, 0x30e8ff, 0x30ffb0, 0xff9070, 0xffe060, 0x80f0ff, 0xff7a18, C_FIRE, 0xffd838, 0xffffff, 0xff5030, 0xa08060, 0xc060ff, 0xff30a0, 0xffffff, C_FIRE, 0xff30c0, 0xffb040, C_CYAN, 0xff3080, 0xff80e0, 0xff2a55, 0x6030a0};
    int s = 0; while (s + 1 < SCENES && t >= film[s + 1].at) s++;
    const uint32_t c = col[s % (int)(sizeof col / sizeof col[0])]; const bool fire = c == C_FIRE; const float base = t < B(4) ? .1f : .2f;
    for (int i = 0; i < 6; i++) { float k = base + .55f * M.beat * (.5f + .5f * sinx(M.n * 2 * PI + (float)i)) + .3f * M.mid * (i & 1 ? 1 : .3f); if (fire) k = .25f + .5f * rnd((int)(t * 18), i) + .25f * M.beat; if (t > 207) k *= maxf(0, (T_END - t) / 2); const uint32_t q = mulrgb(c, minf(k, 1) * .45f); f->led[i][0] = (uint8_t)(q >> 16); f->led[i][1] = (uint8_t)(q >> 8); f->led[i][2] = (uint8_t)q; }
    f->keys = (uint8_t)(t < B(4) ? 20 : 12 + 60 * M.beat * M.level); if (t > 207) f->keys = 10;
}
static bool burns(scene_fn f) { return f == s_fire || f == s_ring || f == s_storm || f == s_doors || f == s_name || f == s_hold; }
void demo_frame(uint16_t* out, float t, frame_t* f) {
    static int was = -1; memset(f, 0, sizeof *f); song_at(t, &M); int i = 0; while (i + 1 < SCENES && t >= film[i + 1].at) i++;
    if (i != was) { was = i; if (i && i != 1) glow_clear(); if (i == 1) glow_clear(); }
    if (film[i + 1].at - t < 2.4f && burns(film[i + 1].fn)) fire_step(.9f, 0);       // the fire must burn when its scene starts
    if (!film[i].fn) { f->w = 800; f->h = 480; f->stride = 800; boot_big(out, t); }
    else { f->w = f->stride = W; f->h = H; film[i].fn(out, t, t - film[i].at, (t - film[i].at) / BAR); }
    words(t, f); leds(t, f);
}
