// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
// SPDX-License-Identifier: MIT
#include "r3.h"
#include "glow.h"
#define TX (W / TW)
#define TY (H / TH)
#define TILES (TX * TY)
#define NEAR .12f
#define MAX_TRIS 5200
#define MAX_REFS 12000
#define MAX_LINES 2600
#define MAX_LREFS 9000
#define MAX_DOTS 1400
#define DEPTH 134217728.0f     // of 1/z, which is at most 1/NEAR
#define QMAX 15.0f
enum { K_FLAT, K_GLASS, K_ADD, K_TEX, K_TEXADD, K_TEXKEY };
typedef struct {
    float m[3], c[3], qx, qy, q0, ux, uy, u0, vx, vy, v0; const tex_t* tex;
    int16_t x0, x1, y0, y1; uint16_t col; uint8_t kind, left, k;
} tri_t;
typedef struct { float X, Y, q, u, v; } sv;
typedef struct { uint16_t id, next; } ref_t;
typedef struct { float x0, y0, q0, r0, x1, y1, q1, r1; uint16_t col; uint8_t k0, k1; } line_t;
typedef struct { int16_t x, y; uint8_t r, k; uint16_t c, next; float q; } dot_t;
static tri_t* tris; static ref_t *refs, *lrefs; static line_t* lines; static dot_t* dots; static int nt, nr, nl, nlr, nd;
static uint16_t head[3][TILES], tail[3][TILES], dhead[TILES];      // solid, see-through, lines
static struct { int32_t* zb; uint16_t* cb; } core_[2]; static uint16_t* spare;
int r3_faces, r3_lost, r3_lines; cam_t cam;
static uint32_t fog_rgb; static float fog0 = 1e9f, fogk; static v3 sun = {0, 1, 0}; static float amb = .4f, dif = .6f;
uint32_t r3_tint; float r3_tintk;
static uint16_t* out_; static tile_fn back_, over_; static volatile int next_;
#define TAKE() __atomic_fetch_add(&next_, 1, __ATOMIC_RELAXED)
static void both(void (*f)(int)) { next_ = 0; plat_both(f); }

bool r3_init(void) {
    tris = plat_big(sizeof(tri_t) * MAX_TRIS); refs = plat_big(sizeof(ref_t) * MAX_REFS); lines = plat_big(sizeof(line_t) * MAX_LINES); lrefs = plat_big(sizeof(ref_t) * MAX_LREFS); dots = plat_big(sizeof(dot_t) * MAX_DOTS);
    spare = plat_big(W * H * 2);
    for (int i = 0; i < 2; i++) { core_[i].zb = plat_fast(TW * TH * 4); core_[i].cb = plat_fast(TW * TH * 2); if (!core_[i].zb || !core_[i].cb) return false; }
    return tris && refs && lines && lrefs && dots && spare;
}
m34 turn(v3 t, float yaw, float pitch, float roll, float s) {
    float sy, cy, sp, cp, sr, cr; sincos_fast(yaw, &sy, &cy); sincos_fast(pitch, &sp, &cp); sincos_fast(roll, &sr, &cr);
    // roll about z, then pitch about x, then yaw about y
    const v3 x = V(cr, sr, 0), y = V(-sr, cr, 0), z = V(0, 0, 1); m34 m = {x, y, z, t}; v3* a[3] = {&m.x, &m.y, &m.z};
    for (int i = 0; i < 3; i++) { v3 v = *a[i]; v = V(v.x, v.y * cp - v.z * sp, v.y * sp + v.z * cp); v = V(v.x * cy + v.z * sy, v.y, v.z * cy - v.x * sy); *a[i] = mul(v, s); }
    return m;
}
void r3_begin(v3 eye, v3 look, float roll, float fl) {
    nt = nr = nl = nlr = nd = r3_lost = 0; memset(head, 0xff, sizeof head); memset(dhead, 0xff, sizeof dhead); fog0 = 1e9f; fogk = 0; r3_tintk = 0;
    const v3 z = norm(sub(look, eye)), x = norm(cross(V(0, 1, 0), z)), y = cross(z, x); float s, c; sincos_fast(roll, &s, &c);
    cam = (cam_t){eye, mad(mul(x, c), y, s), mad(mul(y, c), x, -s), z, fl, W / 2, H / 2};
}
void r3_fog(uint32_t rgb, float near, float far) { fog_rgb = rgb; fog0 = near; fogk = 1 / (far - near); }
void r3_light(v3 to, float a, float d) { sun = norm(to); amb = a; dif = d; }
INLINE v3 view(v3 p) { const v3 d = sub(p, cam.eye); return V(dot(d, cam.ax), dot(d, cam.ay), dot(d, cam.az)); }
bool r3_at(v3 p, float* x, float* y, float* z) { const v3 v = view(p); if (v.z < NEAR) return false; const float q = cam.fl / v.z; *x = cam.cx + v.x * q; *y = cam.cy - v.y * q; *z = v.z; return true; }

// ---- faces ----
static bool put(int list, int tile, int id) {
    if (list < 2) { if (nr >= MAX_REFS) return false; const int r = nr++; refs[r] = (ref_t){(uint16_t)id, 0xffff}; if (head[list][tile] == 0xffff) head[list][tile] = (uint16_t)r; else refs[tail[list][tile]].next = (uint16_t)r; tail[list][tile] = (uint16_t)r; return true; }
    if (nlr >= MAX_LREFS) return false;
    lrefs[nlr] = (ref_t){(uint16_t)id, head[2][tile]}; head[2][tile] = (uint16_t)nlr++; return true;
}
static HOT void setup(const sv* a, const sv* b, const sv* c, int kind, uint16_t col, int k, const tex_t* tex) {
    const sv* p[3] = {a, b, c};
    const float x0 = minf(a->X, minf(b->X, c->X)), x1 = maxf(a->X, maxf(b->X, c->X)), y0 = minf(a->Y, minf(b->Y, c->Y)), y1 = maxf(a->Y, maxf(b->Y, c->Y));
    if (!(x1 > .5f && x0 < W - .5f && y1 > .5f && y0 < H - .5f)) return;
    int Y0 = ceili(maxf(y0, 0) - .5f), Y1 = ceili(minf(y1, H) - .5f) - 1, X0 = ceili(maxf(x0, 0) - .5f), X1 = ceili(minf(x1, W) - .5f) - 1;
    if (Y0 < 0) Y0 = 0;
    if (X0 < 0) X0 = 0;
    if (Y0 > Y1 || X0 > X1) return;
    const float dx1 = b->X - a->X, dy1 = b->Y - a->Y, dx2 = c->X - a->X, dy2 = c->Y - a->Y, area = dx1 * dy2 - dx2 * dy1;
    if (area < 1e-4f && area > -1e-4f) return;
    if (nt >= MAX_TRIS) { r3_lost++; return; }
    tri_t* t = &tris[nt]; const float ia = 1 / area;
#define PLANE(f, gx, gy, g0) do { const float d1 = b->f - a->f, d2 = c->f - a->f; t->gx = (d1 * dy2 - d2 * dy1) * ia; t->gy = (d2 * dx1 - d1 * dx2) * ia; t->g0 = a->f - t->gx * a->X - t->gy * a->Y; } while (0)
    PLANE(q, qx, qy, q0); if (tex) { PLANE(u, ux, uy, u0); PLANE(v, vx, vy, v0); }
    t->left = 0;
    for (int i = 0; i < 3; i++) {
        const sv *s = p[i], *e = p[i == 2 ? 0 : i + 1], *o = p[i == 0 ? 2 : i - 1];
        if (s->Y > e->Y || (s->Y == e->Y && s->X > e->X)) { const sv* w = s; s = e; e = w; }   // the same sums for both sides of an edge
        const float dy = e->Y - s->Y; if (dy < 1e-5f) { t->m[i] = 0; t->c[i] = 1e6f; continue; }
        const float m = (e->X - s->X) / dy; t->m[i] = m; t->c[i] = s->X - m * s->Y; if (o->X > m * o->Y + t->c[i]) t->left |= (uint8_t)(1 << i);
    }
    t->x0 = (int16_t)X0; t->x1 = (int16_t)X1; t->y0 = (int16_t)Y0; t->y1 = (int16_t)Y1; t->kind = (uint8_t)kind; t->col = col; t->k = (uint8_t)k; t->tex = tex;
    const int n = nt++, list = kind == K_FLAT || kind == K_TEX || kind == K_TEXKEY ? 0 : 1;
    for (int ty = Y0 / TH; ty <= Y1 / TH; ty++) for (int tx = X0 / TW; tx <= X1 / TW; tx++) if (!put(list, ty * TX + tx, n)) { r3_lost++; return; }
}
static HOT void poly(const v3* p, const float* uv, int n, int kind, uint16_t col, int k, const tex_t* tex) {     // p: in the eye's space
    sv s[10]; int m = 0;
    for (int i = 0; i < n && m < 9; i++) {
        const int j = i + 1 < n ? i + 1 : 0; const v3 *a = &p[i], *b = &p[j]; const float ua = uv ? uv[i * 2] : 0, va = uv ? uv[i * 2 + 1] : 0;
        if (a->z > NEAR) { const float q = 1 / a->z; s[m++] = (sv){cam.cx + a->x * cam.fl * q, cam.cy - a->y * cam.fl * q, q, ua * q, va * q}; }
        if ((a->z > NEAR) != (b->z > NEAR)) {
            const float t = (NEAR - a->z) / (b->z - a->z), q = 1 / NEAR, x = mixf(a->x, b->x, t), y = mixf(a->y, b->y, t), u = uv ? mixf(ua, uv[j * 2], t) : 0, v = uv ? mixf(va, uv[j * 2 + 1], t) : 0;
            s[m++] = (sv){cam.cx + x * cam.fl * q, cam.cy - y * cam.fl * q, q, u * q, v * q};
        }
    }
    for (int i = 2; i < m; i++) setup(&s[0], &s[i - 1], &s[i], kind, col, k, tex);
}
static int eye_space(const v3* p, int n, v3* e, float* far) {      // how many are before the eye
    int in = 0; float z = 0; if (n > 8) n = 8;
    for (int i = 0; i < n; i++) { e[i] = view(p[i]); in += e[i].z > NEAR; z += e[i].z; }
    *far = z / (float)n; return in;
}
INLINE float fogged(float z) { return clampf((z - fog0) * fogk, 0, 1); }
void r3_face(const v3* p, int n, uint32_t rgb) { v3 e[8]; float z; if (!eye_space(p, n, e, &z)) return; const float f = fogged(z); if (f > 0) rgb = mixrgb(rgb, fog_rgb, f); poly(e, NULL, n, K_FLAT, C565(rgb), 0, NULL); }
void r3_lit(const v3* p, int n, uint32_t rgb) {
    v3 e[8]; float z; if (!eye_space(p, n, e, &z)) return;
    v3 m = cross(sub(p[1], p[0]), sub(p[2], p[0])); if (n > 3 && dot(m, m) < 1e-9f) m = cross(sub(p[2], p[0]), sub(p[3], p[0]));
    m = norm(m); if (dot(m, sub(p[0], cam.eye)) > 0) m = mul(m, -1);      // the side that we see
    const float d = dot(m, sun); rgb = mulrgb(rgb, amb + dif * (d > 0 ? d : -.25f * d)); if (r3_tintk > 0) rgb = mixrgb(rgb, r3_tint, r3_tintk * (.5f + .5f * maxf(d, 0)));
    const float f = fogged(z); if (f > 0) rgb = mixrgb(rgb, fog_rgb, f);
    poly(e, NULL, n, K_FLAT, C565(rgb), 0, NULL);
}
void r3_glass(const v3* p, int n, uint32_t rgb, int k) {
    v3 e[8]; float z; if (!eye_space(p, n, e, &z)) return;
    const float f = 1 - fogged(z); if (f <= 0) return;
    if (k) { k = (int)((float)k * f + .5f); if (k > 0) poly(e, NULL, n, K_GLASS, C565(rgb), k > 32 ? 32 : k, NULL); } else { rgb = mulrgb(rgb, f); if (rgb) poly(e, NULL, n, K_ADD, C565(rgb), 0, NULL); }
}
void r3_tex(const v3* p, const float* uv, const tex_t* t, int light, int mode) {
    v3 e[8]; float z; if (!eye_space(p, 4, e, &z)) return;
    const float f = 1 - fogged(z); light = (int)((float)light * f + .5f); if (light <= 0 && mode) return;
    poly(e, uv, 4, mode == TEX_ADD ? K_TEXADD : mode == TEX_KEY ? K_TEXKEY : K_TEX, 0, light > 32 ? 32 : light < 0 ? 0 : light, t);
}
void r3_box(const m34* m, float x, float y, float z, uint32_t rgb) {
    v3 c[8]; for (int i = 0; i < 8; i++) c[i] = at(m, i & 1 ? x : -x, i & 2 ? y : -y, i & 4 ? z : -z);
    static const uint8_t f[6][4] = {{0, 1, 3, 2}, {5, 4, 6, 7}, {4, 0, 2, 6}, {1, 5, 7, 3}, {2, 3, 7, 6}, {4, 5, 1, 0}};
    static const int8_t nm[6][3] = {{0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, -1, 0}};
    for (int i = 0; i < 6; i++) {       // only the sides that look at the eye
        const v3 q[4] = {c[f[i][0]], c[f[i][1]], c[f[i][2]], c[f[i][3]]}, o = add(mad(mul(m->x, nm[i][0]), m->y, nm[i][1]), mul(m->z, nm[i][2]));
        if (dot(o, sub(q[0], cam.eye)) < 0) r3_lit(q, 4, rgb);
    }
}
void r3_frame(const m34* m, float x, float y, float z, uint32_t rgb, float width) {
    v3 c[8]; for (int i = 0; i < 8; i++) c[i] = at(m, i & 1 ? x : -x, i & 2 ? y : -y, i & 4 ? z : -z);
    for (int i = 0; i < 8; i++) for (int b = 1; b < 8; b <<= 1) if (!(i & b)) r3_line(c[i], c[i | b], rgb, width);
}

// ---- light: lines and dots ----
static HOT void line_put(v3 a, v3 b, uint32_t rgb, float w, bool px) {
    a = view(a); b = view(b); if (a.z < NEAR && b.z < NEAR) return;
    if (a.z < NEAR) a = mix3(a, b, (NEAR - a.z) / (b.z - a.z)); else if (b.z < NEAR) b = mix3(b, a, (NEAR - b.z) / (a.z - b.z));
    const float fa = 1 - fogged(a.z), fb = 1 - fogged(b.z); if (fa <= 0 && fb <= 0) return;
    const float qa = 1 / a.z, qb = 1 / b.z; line_t l = {cam.cx + a.x * cam.fl * qa, cam.cy - a.y * cam.fl * qa, qa, 0, cam.cx + b.x * cam.fl * qb, cam.cy - b.y * cam.fl * qb, qb, 0, C565(rgb), 0, 0};
    const float ra = (px ? w : w * cam.fl * qa) * .5f, rb = (px ? w : w * cam.fl * qb) * .5f;
    l.r0 = clampf(ra, .5f, 14); l.r1 = clampf(rb, .5f, 14); l.k0 = (uint8_t)(32 * fa * clampf(ra * 2, .16f, 1)); l.k1 = (uint8_t)(32 * fb * clampf(rb * 2, .16f, 1)); if (!(l.k0 | l.k1)) return;
    // cut to the picture
    float t0 = 0, t1 = 1; const float dx = l.x1 - l.x0, dy = l.y1 - l.y0, P[4] = {-dx, dx, -dy, dy}, Q[4] = {l.x0 + 15, W + 15 - l.x0, l.y0 + 15, H + 15 - l.y0};
    for (int i = 0; i < 4; i++) { if (fabsf(P[i]) < 1e-6f) { if (Q[i] < 0) return; continue; } const float r = Q[i] / P[i]; if (P[i] < 0) { if (r > t0) t0 = r; } else if (r < t1) t1 = r; }
    if (t0 >= t1) return;
    if (t0 > 0 || t1 < 1) { const line_t o = l; l.x0 = o.x0 + dx * t0; l.y0 = o.y0 + dy * t0; l.q0 = mixf(o.q0, o.q1, t0); l.r0 = mixf(o.r0, o.r1, t0); l.k0 = (uint8_t)mixf(o.k0, o.k1, t0); l.x1 = o.x0 + dx * t1; l.y1 = o.y0 + dy * t1; l.q1 = mixf(o.q0, o.q1, t1); l.r1 = mixf(o.r0, o.r1, t1); l.k1 = (uint8_t)mixf(o.k0, o.k1, t1); }
    if (nl >= MAX_LINES) { r3_lost++; return; }
    const float R = maxf(l.r0, l.r1) + 1.5f, len = sqrtf((l.x1 - l.x0) * (l.x1 - l.x0) + (l.y1 - l.y0) * (l.y1 - l.y0)) + 1e-3f, nx = (l.y1 - l.y0) / len, ny = -(l.x1 - l.x0) / len;
    int X0 = (int)maxf(minf(l.x0, l.x1) - R, 0) / TW, X1 = (int)minf(maxf(l.x0, l.x1) + R, W - 1), Y0 = (int)maxf(minf(l.y0, l.y1) - R, 0) / TH, Y1 = (int)minf(maxf(l.y0, l.y1) + R, H - 1);
    if (X1 < 0 || Y1 < 0) return;
    const int n = nl++; lines[n] = l; const float reach = R + (fabsf(nx) * TW + fabsf(ny) * TH) * .5f;
    for (int ty = Y0; ty <= Y1 / TH; ty++) for (int tx = X0; tx <= X1 / TW; tx++) { if (fabsf(((float)(tx * TW + TW / 2) - l.x0) * nx + ((float)(ty * TH + TH / 2) - l.y0) * ny) <= reach && !put(2, ty * TX + tx, n)) r3_lost++; }
}
void r3_line(v3 a, v3 b, uint32_t rgb, float width) { line_put(a, b, rgb, width, false); }
void r3_wire(v3 a, v3 b, uint32_t rgb, float px) { line_put(a, b, rgb, px, true); }
void r3_dot(v3 p, uint32_t rgb, float size) {
    float x, y, z; if (nd >= MAX_DOTS || !r3_at(p, &x, &y, &z)) return;
    float f = 1 - fogged(z), r = size * cam.fl / z; if (r < .8f) { f *= maxf(r / .8f, .2f); r = .8f; } if (r > 12) r = 12;
    if (f <= 0 || x < -r || y < -r || x >= W + r || y >= H + r) return;
    const int R = (int)(r + .5f) < 1 ? 1 : (int)(r + .5f), k = (int)(32 * f); int x0 = (int)x - R, x1 = (int)x + R, y0 = (int)y - R, y1 = (int)y + R;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= W) x1 = W - 1;
    if (y1 >= H) y1 = H - 1;
    for (int ty = y0 / TH; ty <= y1 / TH; ty++) for (int tx = x0 / TW; tx <= x1 / TW; tx++) { if (nd >= MAX_DOTS) return; dots[nd] = (dot_t){(int16_t)x, (int16_t)y, (uint8_t)R, (uint8_t)k, C565(rgb), dhead[ty * TX + tx], 1 / z}; dhead[ty * TX + tx] = (uint16_t)nd++; }
}

// ---- tiles ----
#define FIX(a) ((int)(clampf(a, -9999, 9999) * 65536))
static const float part8[8] = {0, 65536.0f, 65536.0f / 2, 65536.0f / 3, 65536.0f / 4, 65536.0f / 5, 65536.0f / 6, 65536.0f / 7};
static HOT void fill(const tri_t* t, int32_t* zb, uint16_t* cb, int tx, int ty) {
    const int y0 = t->y0 > ty ? t->y0 : ty, y1 = t->y1 < ty + TH - 1 ? t->y1 : ty + TH - 1;
    float lm[3] = {0, 0, 0}, lc[3] = {-1e6f, -1e6f, -1e6f}, rm[3] = {0, 0, 0}, rc[3] = {1e6f, 1e6f, 1e6f}; int a = 0, b = 0;
    for (int i = 0; i < 3; i++) if (t->left >> i & 1) { lm[a] = t->m[i]; lc[a++] = t->c[i]; } else { rm[b] = t->m[i]; rc[b++] = t->c[i]; }
    const float dq = t->qx; const int dzi = (int)(clampf(dq, -QMAX, QMAX) * DEPTH); const uint16_t col = t->col; const int kind = t->kind; const uint32_t k = t->k;
    const uint32_t cr = (col & 0xf81fu) * k, cg = (col & 0x07e0u) * k, ik = 32 - k;
    for (int y = y0; y <= y1; y++) {
        const float yc = (float)y + .5f, l = maxf(maxf((float)tx, lm[2] * yc + lc[2]), maxf(lm[0] * yc + lc[0], lm[1] * yc + lc[1])), r = minf(minf((float)(tx + TW), rm[2] * yc + rc[2]), minf(rm[0] * yc + rc[0], rm[1] * yc + rc[1]));
        if (l >= r) continue;
        int xs = ceili(l - .5f); const int xe = ceili(r - .5f); if (xs < tx) xs = tx;
        if (xs >= xe) continue;
        const float fx = (float)xs + .5f; float q = t->q0 + t->qy * yc + dq * fx; uint32_t zi = (uint32_t)(int32_t)(clampf(q, 0, QMAX) * DEPTH);
        int32_t* z = zb + (y - ty) * TW + (xs - tx); uint16_t* c = cb + (y - ty) * TW + (xs - tx); int n = xe - xs;
        if (kind == K_FLAT) { do { if ((int32_t)zi > *z) { *z = (int32_t)zi; *c = col; } z++; c++; zi += (uint32_t)dzi; } while (--n); continue; }
        if (kind == K_GLASS) { do { if ((int32_t)zi > *z) { const uint32_t o = *c; *c = (uint16_t)((((o & 0xf81f) * ik + cr) >> 5 & 0xf81f) | (((o & 0x07e0) * ik + cg) >> 5 & 0x07e0)); } z++; c++; zi += (uint32_t)dzi; } while (--n); continue; }
        if (kind == K_ADD) { do { if ((int32_t)zi > *z) *c = add565(*c, col); z++; c++; zi += (uint32_t)dzi; } while (--n); continue; }
        float uq = t->u0 + t->uy * yc + t->ux * fx, vq = t->v0 + t->vy * yc + t->vx * fx, w = 1 / maxf(q, 1e-4f);
        const tex_t* tt = t->tex; const uint16_t* px = tt->px; const int lu = tt->lu; const float su = (float)(1 << lu), sv_ = (float)(1 << tt->lv); const uint32_t mu = (1u << lu) - 1, mv = (1u << tt->lv) - 1;
        int U = FIX(uq * w * su), Vv = FIX(vq * w * sv_);
        while (n > 0) {
            int m = n > 8 ? 8 : n; const float mf = (float)m; q += dq * mf; uq += t->ux * mf; vq += t->vx * mf; w = 1 / maxf(q, 1e-4f);
            const int U2 = FIX(uq * w * su), V2 = FIX(vq * w * sv_); int dU, dV; if (m == 8) { dU = (U2 - U) >> 3; dV = (V2 - Vv) >> 3; } else { const float im = part8[m] * (1 / 65536.0f); dU = (int)((float)(U2 - U) * im); dV = (int)((float)(V2 - Vv) * im); }
            n -= m;
            do {
                if ((int32_t)zi > *z) {
                    uint32_t p = px[((uint32_t)(Vv >> 16) & mv) << lu | ((uint32_t)(U >> 16) & mu)];
                    if (kind == K_TEX) { *z = (int32_t)zi; *c = k == 32 ? (uint16_t)p : dim565(p, k); }
                    else if (kind == K_TEXADD) { if (p) *c = add565(*c, k == 32 ? (uint16_t)p : dim565(p, k)); }
                    else if (p) { *z = (int32_t)zi; *c = k == 32 ? (uint16_t)p : dim565(p, k); }
                }
                z++; c++; zi += (uint32_t)dzi; U += dU; Vv += dV;
            } while (--m);
            U = U2; Vv = V2;
        }
    }
}
static HOT void beam(const line_t* l, const int32_t* zb, uint16_t* cb, int tx, int ty) {
    const float dx = l->x1 - l->x0, dy = l->y1 - l->y0; const bool flat = fabsf(dx) >= fabsf(dy);
    // a: along, b: across
    float a0 = flat ? l->x0 - (float)tx : l->y0 - (float)ty, a1 = flat ? l->x1 - (float)tx : l->y1 - (float)ty, b0 = flat ? l->y0 - (float)ty : l->x0 - (float)tx, b1 = flat ? l->y1 - (float)ty : l->x1 - (float)tx;
    float q0 = l->q0, q1 = l->q1, r0 = l->r0, r1 = l->r1, k0 = l->k0, k1 = l->k1;
#define SWAP(a, b) do { const float s_ = a; a = b; b = s_; } while (0)
    if (a0 > a1) { SWAP(a0, a1); SWAP(b0, b1); SWAP(q0, q1); SWAP(r0, r1); SWAP(k0, k1); }
    const float len = a1 - a0; if (len < .01f) return;
    const float inv = 1 / len, m = (b1 - b0) * inv, cs = 1 / sqrtf(1 + m * m), ics = 1 / cs; const int na = flat ? TW : TH, nb = flat ? TH : TW, sa = flat ? 1 : TW, sb = flat ? TW : 1;
    int i0 = ceili(a0 - .5f), i1 = ceili(a1 - .5f) - 1; if (i0 < 0) i0 = 0;
    if (i1 > na - 1) i1 = na - 1;
    if (len < 1.2f && i0 > i1) return;
    const uint32_t crb = l->col & 0xf81fu, cg = l->col & 0x07e0u;
    for (int i = i0; i <= i1; i++) {
        const float t = ((float)i + .5f - a0) * inv, bc = b0 + m * ((float)i + .5f - a0), r = r0 + (r1 - r0) * t, hw = (r + .5f) * ics, kk = k0 + (k1 - k0) * t;
        int j0 = ceili(bc - hw - .5f), j1 = floori(bc + hw - .5f); if (j0 < 0) j0 = 0;
        if (j1 > nb - 1) j1 = nb - 1;
        if (j0 > j1) continue;
        const int32_t zi = (int32_t)(minf((q0 + (q1 - q0) * t) * 1.012f, QMAX) * DEPTH); const int32_t* z = zb + i * sa + j0 * sb; uint16_t* c = cb + i * sa + j0 * sb;
        const int step = (int)(cs * 256), full = (int)((r + .5f) * 256); int d = (int)(((float)j0 + .5f - bc) * cs * 256); const int kq = (int)(kk * 256);
        for (int j = j0; j <= j1; j++, z += sb, c += sb, d += step) {
            if (*z > zi) continue;
            int e = full - (d < 0 ? -d : d); if (e <= 0) continue; if (e > 256) e = 256;
            const uint32_t k = (uint32_t)(e * kq) >> 16; if (k) *c = add565(*c, (uint16_t)((crb * k >> 5 & 0xf81f) | (cg * k >> 5 & 0x07e0)));
        }
    }
}
static HOT void spot(const dot_t* d, const int32_t* zb, uint16_t* cb, int tx, int ty) {
    const int R = d->r, r2 = R * R + 1, zz = (int)(minf(d->q * 1.02f, QMAX) * DEPTH), soft = 256 / r2; const uint32_t crb = d->c & 0xf81fu, cg = d->c & 0x07e0u;
    int xa = d->x - R, xb = d->x + R, ya = d->y - R, yb = d->y + R; if (xa < tx) xa = tx;
    if (ya < ty) ya = ty;
    if (xb > tx + TW - 1) xb = tx + TW - 1;
    if (yb > ty + TH - 1) yb = ty + TH - 1;
    for (int y = ya; y <= yb; y++) for (int x = xa; x <= xb; x++) {
        int e = r2 - (x - d->x) * (x - d->x) - (y - d->y) * (y - d->y); const int o = (y - ty) * TW + x - tx; if (e <= 0 || zb[o] > zz) continue;
        e = e * soft; e = e * e >> 11; if (e > 32) e = 32;
        const uint32_t k = (uint32_t)(e * d->k) >> 5; if (k) cb[o] = add565(cb[o], (uint16_t)((crb * k >> 5 & 0xf81f) | (cg * k >> 5 & 0x07e0)));
    }
}
static HOT void tiles(int core) {
    int32_t* zb = core_[core].zb; uint16_t* cb = core_[core].cb;
    for (int i; (i = TAKE()) < TILES;) {
        const int tx = i % TX * TW, ty = i / TX * TH; if (nt | nl | nd) memset(zb, 0, TW * TH * 4);
        if (back_) back_(cb, tx, ty, TW, TH); else memset(cb, 0, TW * TH * 2);
        for (int l = 0; l < 2; l++) for (uint16_t r = head[l][i]; r != 0xffff; r = refs[r].next) fill(&tris[refs[r].id], zb, cb, tx, ty);
        for (uint16_t r = head[2][i]; r != 0xffff; r = lrefs[r].next) beam(&lines[lrefs[r].id], zb, cb, tx, ty);
        for (uint16_t n = dhead[i]; n != 0xffff; n = dots[n].next) spot(&dots[n], zb, cb, tx, ty);
        if (over_) over_(cb, tx, ty, TW, TH);
        glow_tile(cb, 1, TW, tx, ty, TW, TH);
        for (int y = 0; y < TH; y++) memcpy(out_ + (ty + y) * W + tx, cb + y * TW, TW * 2);
    }
}
void r3_draw(uint16_t* out, tile_fn back, tile_fn over) { out_ = out; back_ = back; over_ = over; r3_faces = nt; r3_lines = nl; both(tiles); glow_blur(); nt = nr = nl = nlr = nd = 0; memset(head, 0xff, sizeof head); memset(dhead, 0xff, sizeof dhead); }

// ---- the whole picture, bent ----
static int32_t (*grid_)[2]; static uint16_t* src_; static int i_; static float f_;
#define GX (W / 8 + 1)
#define GY (H / 8 + 1)
static HOT void warp_core(int core) {
    (void)core;
    for (int b; (b = TAKE()) < H / 8;) for (int cx = 0; cx < W / 8; cx++) {
        const int32_t *a = grid_[b * GX + cx], *q = grid_[b * GX + cx + 1], *c = grid_[(b + 1) * GX + cx], *d = grid_[(b + 1) * GX + cx + 1];
        for (int y = 0; y < 8; y++) {
            int u = (a[0] * (8 - y) + c[0] * y) >> 3, v = (a[1] * (8 - y) + c[1] * y) >> 3; const int du = (((q[0] * (8 - y) + d[0] * y) >> 3) - u) >> 3, dv = (((q[1] * (8 - y) + d[1] * y) >> 3) - v) >> 3;
            uint16_t* o = out_ + (b * 8 + y) * W + cx * 8;
            for (int x = 0; x < 8; x++, u += du, v += dv) { int U = u >> 8, Y = v >> 8; U = U < 0 ? -U : U; U = U >= W ? 2 * W - 1 - U : U; Y = Y < 0 ? -Y : Y; Y = Y >= H ? 2 * H - 1 - Y : Y; o[x] = (unsigned)U < W && (unsigned)Y < H ? src_[Y * W + U] : 0; }
        }
    }
}
static void keep(uint16_t* out) { memcpy(spare, out, W * H * 2); src_ = spare; out_ = out; }
void warp(uint16_t* out, warp_fn fn, void* arg) {
    if (!grid_ && !(grid_ = plat_fast(sizeof(int32_t[2]) * GX * GY))) return;
    for (int y = 0; y < GY; y++) for (int x = 0; x < GX; x++) { float u, v; fn((float)(x * 8), (float)(y * 8), &u, &v, arg); grid_[y * GX + x][0] = (int32_t)(clampf(u, -2000, 2000) * 256); grid_[y * GX + x][1] = (int32_t)(clampf(v, -2000, 2000) * 256); }
    keep(out); both(warp_core);
}
static HOT void mosaic_core(int core) {
    (void)core; const int s = i_ & 255; const bool few = i_ >> 8;
    for (int b; (b = TAKE()) * s < H;) {
        uint16_t* o = out_ + b * s * W; const int h = (b + 1) * s > H ? H - b * s : s;
        for (int x = 0; x < W; x += s) {
            const int w = x + s > W ? W - x : s; uint16_t c = o[(h / 2) * W + x + w / 2];
            if (few) { const int d = ((x / s + b) & 1) * 4; int r = (c >> 11) + d, g = (c >> 6 & 31) + d, u = (c & 31) + d; r = r > 31 ? 31 : r; g = g > 31 ? 31 : g; u = u > 31 ? 31 : u; r = r / 11 * 15; g = g / 11 * 15; u = u / 11 * 15; c = (uint16_t)(r << 11 | g << 6 | u); }
            for (int y = 0; y < h; y++) for (int i = 0; i < w; i++) o[y * W + x + i] = c;
        }
    }
}
void mosaic(uint16_t* out, int size, bool few) { if (size < 2 && !few) return; out_ = out; i_ = (size < 1 ? 1 : size > 40 ? 40 : size) | few << 8; both(mosaic_core); }
static HOT void split_core(int core) {
    (void)core; const int d = i_; uint16_t* b = core_[core].cb;
    for (int y; (y = TAKE()) < H;) { uint16_t* o = out_ + y * W; memcpy(b, o, W * 2); for (int x = 0; x < W; x++) { const int l = x - d < 0 ? 0 : x - d, r = x + d >= W ? W - 1 : x + d; o[x] = (uint16_t)((b[r] & 0xf800) | (b[x] & 0x07e0) | (b[l] & 0x1f)); } }
}
void split(uint16_t* out, int d) { if (d <= 0) return; out_ = out; i_ = d; both(split_core); }
static HOT void tear_core(int core) {
    uint16_t* b = core_[core].cb;
    for (int g; (g = TAKE()) < H / 4;) {
        const float r = rnd(g / 3, i_), q = rnd(g, i_ + 9); int d = r > 1 - .5f * f_ ? (int)((q - .5f) * 120 * f_) : (int)((q - .5f) * 5 * f_); d &= ~1; if (!d) continue;
        for (int y = g * 4; y < g * 4 + 4; y++) { uint16_t* o = out_ + y * W; memcpy(b, o, W * 2); for (int x = 0; x < W; x++) { int s = x + d; s = s < 0 ? s + W : s >= W ? s - W : s; o[x] = b[s]; } }
    }
}
void tear(uint16_t* out, float k, int seed) { if (k <= .01f) return; out_ = out; f_ = minf(k, 1); i_ = seed; both(tear_core); }
static HOT void scan_core(int core) {
    (void)core; const uint32_t k = 32 - (uint32_t)(f_ * 16);
    for (int y; (y = TAKE()) < H / 2;) { uint16_t* o = out_ + (y * 2 + 1) * W; for (int x = 0; x < W; x++) o[x] = dim565(o[x], k); }
}
void scan(uint16_t* out, float k) { if (k <= .03f) return; out_ = out; f_ = minf(k, 1); both(scan_core); }
