# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: MIT
"""python3 tools/song.py SONG.mp3: writes src/song_data.h (what the music does, 50 times a second) and
data/music.wav (IMA ADPCM, stereo, 44100 Hz: what the badge plays). Needs ffmpeg, numpy and scipy.

The song is 96 beats a minute, a bar is 2.5 s, the first beat is at 0.18 s. Measured by comparing the
choruses with each other: they are 60.00 and 100.00 s apart, and the kicks stand at 0.18 + n * 0.625."""
import os, subprocess, sys, tempfile
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt
root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
with tempfile.TemporaryDirectory() as d:
    w = os.path.join(d, "a.wav")
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", sys.argv[1], "-ar", "44100", "-ac", "2", w], check=True)
    sr, x = wavfile.read(w)
os.makedirs(os.path.join(root, "data"), exist_ok=True)
subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", sys.argv[1], "-map", "0:a", "-map_metadata", "-1", "-ar", "44100", "-ac", "2", "-c:a", "adpcm_ima_wav", "-block_size", "2048", os.path.join(root, "data", "music.wav")], check=True)
x = x.astype(float).mean(1) / 32768
HOP = 882
def level(lo, hi):
    y = sosfilt(butter(3, [lo, hi], "band", fs=sr, output="sos"), x)
    n = len(y) // HOP
    return np.sqrt((y[: n * HOP].reshape(n, HOP) ** 2).mean(1))
def hits(e, fall):      # 1 where the sound jumps up, and falls after it
    j = np.maximum(np.log(e + 2e-3) - np.log(np.concatenate([[e[0]] * 2, e[:-2]]) + 2e-3), 0)
    j = np.clip(j / np.percentile(j, 98), 0, 1); o = np.zeros_like(j); v = 0
    for i, q in enumerate(j): v = max(v * fall, q); o[i] = v
    return o
low, mid, high = level(35, 130), level(300, 3000), level(5000, 15000)
def norm(e): return np.clip(e / np.percentile(e, 99), 0, 1)
rows = np.stack([hits(low, .82), hits(mid, .85), hits(high, .75), norm(np.convolve(low + mid, np.ones(5) / 5, "same"))], 1)
rows = (rows * 255).astype(int)
with open(os.path.join(root, "src", "song_data.h"), "w") as f:
    f.write("// SPDX-FileCopyrightText: 2026 Anne Jan Brouwer\n// SPDX-License-Identifier: MIT\n// Made by tools/song.py: hits in the bass, the middle and the top, and the level, 50 times a second.\n#define SONG_ROWS %d\nstatic const unsigned char song_rows[SONG_ROWS][4] = {\n" % len(rows))
    for i in range(0, len(rows), 8): f.write("".join("{%d,%d,%d,%d}," % tuple(r) for r in rows[i : i + 8]) + "\n")
    f.write("};\n")
