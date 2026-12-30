// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
// The badge's own code on a PC.
// film FPS out.raw [FROM TO]: the pictures as the panel shows them, raw rgb565le, 800x480, with the words. "-": to stdout.
// film bench [FROM TO]: how long each scene takes here, 30 pictures a second.
// film boot DIR: the boot picture against what the launcher draws (tools/boot.py says what is in DIR).
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include "../src/r3.h"
#include "../src/words.h"
#include "../src/world.h"
void* plat_big(size_t n) { return calloc(1, n); }
void* plat_fast(size_t n) { return calloc(1, n); }
void plat_free(void* p) { free(p); }
int64_t plat_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000ll + t.tv_nsec / 1000; }
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER; static pthread_cond_t cv = PTHREAD_COND_INITIALIZER; static void (*job)(int); static int asked, done;
static void* other(void* a) { (void)a; for (int n = 0;;) { pthread_mutex_lock(&mu); while (asked == n) pthread_cond_wait(&cv, &mu); n = asked; void (*f)(int) = job; pthread_mutex_unlock(&mu); f(1); pthread_mutex_lock(&mu); done = n; pthread_cond_broadcast(&cv); pthread_mutex_unlock(&mu); } return NULL; }
static bool one; void plat_both(void (*f)(int)) {
    if (one) { f(0); return; }
    static pthread_t p; pthread_mutex_lock(&mu); if (!p) pthread_create(&p, NULL, other, NULL); job = f; const int n = ++asked; pthread_cond_broadcast(&cv); pthread_mutex_unlock(&mu); f(0); pthread_mutex_lock(&mu); while (done != n) pthread_cond_wait(&cv, &mu); pthread_mutex_unlock(&mu);
}
static uint16_t panel[PANEL_W * PANEL_H], pic[PANEL_W * PANEL_H];
static void scale_up(const uint16_t* p, int w, int h, uint16_t* out) {     // with a blend between pixels, as the PPA does it
    if (w == PANEL_W) { memcpy(out, p, sizeof panel); return; }
    for (int y = 0; y < PANEL_H; y++) {
        const int fy = (y * 2 - 1) * 64, y0 = fy < 0 ? 0 : fy >> 8, y1 = y0 + 1 < h && fy >= 0 ? y0 + 1 : y0, ky = fy & 255;
        for (int x = 0; x < PANEL_W; x++) {
            const int fx_ = (x * 2 - 1) * 64, x0 = fx_ < 0 ? 0 : fx_ >> 8, x1 = x0 + 1 < w && fx_ >= 0 ? x0 + 1 : x0, kx = fx_ & 255; const uint16_t a = p[y0 * w + x0], b = p[y0 * w + x1], c = p[y1 * w + x0], d = p[y1 * w + x1];
            const int w00 = (256 - kx) * (256 - ky), w01 = kx * (256 - ky), w10 = (256 - kx) * ky, w11 = kx * ky;
            const int r = ((a >> 11) * w00 + (b >> 11) * w01 + (c >> 11) * w10 + (d >> 11) * w11 + 32768) >> 16, g = ((a >> 5 & 63) * w00 + (b >> 5 & 63) * w01 + (c >> 5 & 63) * w10 + (d >> 5 & 63) * w11 + 32768) >> 16, u = ((a & 31) * w00 + (b & 31) * w01 + (c & 31) * w10 + (d & 31) * w11 + 32768) >> 16;
            out[y * PANEL_W + x] = (uint16_t)(r << 11 | g << 5 | u);
        }
    }
}
static int boot_test(const char* dir) {
    static uint16_t ref[800 * 480]; int bad = 0; char name[512];
        for (int s = 0; s < 2; s++) {       // the picture above the text's rows, and the whole floor but for the text
        const int step = s ? 7 : 0; snprintf(name, sizeof name, "%s/step%02d.raw", dir, step); FILE* f = fopen(name, "rb"); if (!f || fread(ref, 2, 800 * 480, f) != 800 * 480) { fprintf(stderr, "no %s\n", name); return 1; } fclose(f);
        song_at(0, &M); boot_big(pic, s ? 18.5f * BEAT / 4 : 0); int n = 0; for (int y = 0; y < 480; y++) for (int x = 0; x < 800; x++) if (pic[y * 800 + x] != ref[y * 800 + x] && !(y >= 444 && y < 468 && x >= 30 && x < 350)) n++; fprintf(stderr, "step %d: %d of 384000 pixels are different\n", step, n); bad += n;
    }
    return bad > 0;
}
int main(int n, char** a) {
    if (n > 1 && !strcmp(a[1], "boot")) return !demo_init() || boot_test(a[2]);
    const bool bench = n > 1 && !strcmp(a[1], "bench"); if (n < (bench ? 2 : 3)) return 1;
    one = bench && getenv("ONE"); int64_t us = plat_us(); if (!demo_init() || !words_init()) return 1; fprintf(stderr, "ready in %.0f ms here\n", (double)(plat_us() - us) / 1e3);
    const int o = bench ? 2 : 3; const float fps = bench ? 30 : (float)atof(a[1]), from = n > o ? (float)atof(a[o]) : 0, to = n > o + 1 ? (float)atof(a[o + 1]) : T_END; FILE* f = bench ? NULL : strcmp(a[2], "-") ? fopen(a[2], "wb") : stdout; frame_t fr; const char* was = ""; double sum = 0, top = 0; float ttop = 0; int k = 0, lost = 0, faces = 0, lines = 0;
    for (int i = (int)(from * fps); (float)i / fps < to; i++) {
        const float t = (float)i / fps; const char* s = demo_scene(t); if (bench && strcmp(s, was)) { if (k) printf("%-8s %6.3f ms mean %6.3f most at %.2f  faces %d lines %d lost %d\n", was, sum / k, top, ttop, faces, lines, lost); was = s; sum = top = 0; k = lost = faces = lines = 0; }
        if (!bench && fps < 12) { for (int j = 0; j < 70; j++) fire_step(.9f, 0); for (int j = 3; j > 0; j--) if (t > (float)j / 30) demo_frame(pic, t - (float)j / 30, &fr); }      // a sheet: the glow and the fire come from the pictures before
        const int64_t b = plat_us(); demo_frame(pic, t, &fr); const double d = (double)(plat_us() - b) / 1e3; sum += d; if (d > top) { top = d; ttop = t; } k++; lost += r3_lost; if (r3_faces > faces) faces = r3_faces; if (r3_lines > lines) lines = r3_lines;
        if (f) { scale_up(pic, fr.w, fr.h, panel); words_draw(panel, &fr); fwrite(panel, 2, PANEL_W * PANEL_H, f); }
    }
    if (bench && k) printf("%-8s %6.3f ms mean %6.3f most at %.2f  faces %d lines %d lost %d\n", was, sum / k, top, ttop, faces, lines, lost);
    if (f) { if (f != stdout) fclose(f); else fflush(f); } return 0;
}
