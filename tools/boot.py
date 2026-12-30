# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: MIT
"""python3 tools/boot.py RAWDIR SYNTHWAVE_C: writes src/boot_data.h, the launcher's boot picture.

RAWDIR has what the launcher's own main/synthwave.c and pax-gfx draw on a PC (see NOTES.md): static.raw
(800x480 RGB565), step00.raw to step21.raw, texts.raw (320x24 each, white on black). The picture has few
colours, so it is kept as runs. The mountains' lines come from SYNTHWAVE_C, for the 3D version."""
import re, sys, os
import numpy as np
d, src = sys.argv[1:3]
W, H = 800, 480
load = lambda n: np.fromfile(os.path.join(d, n), "<u2").reshape(-1, W)
st, s0 = load("static.raw"), load("step00.raw")
pal = sorted(set(st[:355].ravel()) | set(s0[355:].ravel())); assert len(pal) <= 16, len(pal)
idx = {c: i for i, c in enumerate(pal)}
def runs(a):        # a byte: colour << 4 | length - 1, 15: the next two bytes have the length
    v = np.array([idx[c] for c in a.ravel()]); cut = np.flatnonzero(np.diff(v)) + 1; b = np.concatenate([[0], cut]); e = np.concatenate([cut, [len(v)]]); o = []
    for p, q in zip(b, e):
        n = q - p
        while n > 0:
            k = min(n, 65535)
            o += [v[p] << 4 | k - 1] if k < 16 else [v[p] << 4 | 15, k & 255, k >> 8]
            n -= k
    return o
# the floor without its cross lines: the rows of step 0 that no cross line covers, and those under them from step 3
floor = s0[355:480].copy(); s3 = load("step03.raw")[355:480]
for i in range(9):
    y = 354 + 20 * i - 355
    if 0 <= y < 125: floor[y] = s3[y]
top, flo = runs(st[:355]), runs(floor)
t = open(src).read(); m = t[t.index("mountain_lines[] ="):]; m = m[: m.index("};")]
lines = [tuple(float(x) for x in q) for q in re.findall(r"\{(-?[\d.]+)f, ([\d.]+)f, ([\d.]+)f, ([\d.]+)f\}", m)]
p = t[t.index("mountains[] ="):]; p = p[: p.index("};")]; ridge = [tuple(float(x) for x in q) for q in re.findall(r"\{(-?[\d.]+), ([\d.]+)\}", p)]
tx = np.fromfile(os.path.join(d, "texts.raw"), "<u2").reshape(-1, 24, 320); al = (tx >> 5 & 63) >> 2        # 4 bits
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "src", "boot_data.h"), "w") as f:
    f.write("// SPDX-FileCopyrightText: 2025 Nicolai Electronics\n// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer\n// SPDX-License-Identifier: MIT\n// Made by tools/boot.py from the Tanmatsu launcher's main/synthwave.c and its texts.\n")
    f.write("static const uint16_t boot_pal[] = {%s};\n" % ",".join("0x%04x" % c for c in pal))
    for n, a in (("boot_top", top), ("boot_floor", flo)):
        f.write("static const uint8_t %s[%d] = {\n" % (n, len(a))); f.write("\n".join(",".join(map(str, a[i : i + 40])) + "," for i in range(0, len(a), 40)) + "\n};\n")
    f.write("#define BOOT_LINES %d\nstatic const float boot_line[BOOT_LINES][4] = {\n%s\n};\n" % (len(lines), "\n".join("{%.2ff,%.2ff,%.2ff,%.2ff}," % l for l in lines)))
    rid = sorted(q for q in ridge if q[1] < 300); f.write("#define BOOT_RIDGE %d\nstatic const float boot_ridge[BOOT_RIDGE][2] = {%s};\n" % (len(rid), "".join("{%.2ff,%.2ff}," % q for q in rid)))
    f.write("#define BOOT_TEXTS %d\n#define BOOT_TW 320\n#define BOOT_TH 24\nstatic const uint8_t boot_text[BOOT_TEXTS][BOOT_TH * BOOT_TW / 2] = {\n" % len(al))
    for a in al: b = a.reshape(-1, 2); f.write("{" + ",".join(str(int(x[0]) | int(x[1]) << 4) for x in b) + "},\n")
    f.write("};\n")
print("colours", len(pal), "runs", len(top), len(flo), "lines", len(lines), "ridge", len(ridge), [hex(c) for c in pal])
