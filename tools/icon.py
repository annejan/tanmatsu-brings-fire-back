#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: MIT
#
# The app's icons: the film's pixel heart before the banded sun, over a pink grid.
# tools/icon.py [FOLDER] writes icon16.png, icon32.png and icon64.png there (metadata/ if none is given).
import sys
from PIL import Image

HEART = ["..rrr...rrr..", ".rpprr.rrrrr.", "rpwprrrrrrrrr", "rpprrrrrrrrrr", "rrrrrrrrrrrrm", ".rrrrrrrrrrm.", "..rrrrrrrrm..", "...rrrrrrm...", "....rrrrm....", ".....rrm.....", "......m......"]
INK = {"r": (255, 42, 85), "p": (255, 154, 192), "w": (244, 246, 255), "m": (160, 16, 74)}

def icon(n):
    img = Image.new("RGB", (n, n)); px = img.load(); hz = int(n * .68)
    for y in range(n):
        for x in range(n):
            v = y / n
            if y < hz:
                c = (int(40 + 60 * v), int(10 + 22 * v), int(90 + 60 * v)); dx, dy = x + .5 - n / 2, y + .5 - n * .42; r = n * .40
                if dx * dx + dy * dy < r * r and not (dy > 0 and n > 16 and int(dy * 24 / n) % 3 == 2): k = (dy + r) / (2 * r); c = (255, int(240 - 150 * k), int(100 + 60 * k))
            else:
                d = (y - hz + 1) / (n - hz); c = (60, 8, 100)
                if y == hz or (n > 16 and (y - hz) in (n // 16, n // 7)) or abs((x + .5 - n / 2) / (.35 + d) / (n / 5) % 1 - .5) > .5 - 1.6 / n: c = (247, 31, 241)
            px[x, y] = c
    z = max(1, n * 11 // 16 // 13); x0, y0 = (n - 13 * z) // 2, (n - 11 * z) // 2
    for j, row in enumerate(HEART):
        for i, ch in enumerate(row):
            if ch != ".":
                for b in range(z):
                    for a in range(z): px[x0 + i * z + a, y0 + j * z + b] = INK[ch]
    return img

folder = sys.argv[1] if len(sys.argv) > 1 else "metadata"
for s in (16, 32, 64): icon(s).save(f"{folder}/icon{s}.png", optimize=True)
