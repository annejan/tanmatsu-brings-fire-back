# Pixel Heartbeat, on the Tanmatsu

A demo of three and a half minutes for the Tanmatsu badge (ESP32-P4: two cores at 360 MHz, no GPU),
to the song "Pixel Heartbeat" by NURDBOT feat. the_JinX. It starts as the badge itself does: with the
launcher's boot picture, dot for dot, and its messages on the song's sixteenths. Then the messages
get strange, the picture comes alive, and on the first drums the film flies into it.

| | |
|---|---|
| ![The boot picture](docs/boot.png) | ![Down the canyon to the sun](docs/rise.png) |
| ![Dusty cartridges in a plastic bin](docs/bin.png) | ![Where the 8-bit adventures begin](docs/eightbit.png) |
| ![A television in a dark room](docs/crt.png) | ![The ghost wakes in its maze](docs/ghost.png) |
| ![The badge in the fire](docs/fire.png) | ![On a neon track](docs/track.png) |
| ![Every memory in my hand](docs/hand.png) | ![A level as a thing on a table](docs/side.png) |
| ![A thousand different doors](docs/doors.png) | ![The arcade](docs/arcade.png) |
| ![The name, in burning blocks](docs/name.png) | ![The wasteland blooms](docs/bloom.png) |

Pictures made on a PC by the same code, as the panel shows them (`tools/stills.sh`).

## Install

From the badge's app repository, or by hand from the
[release](https://github.com/annejan/tanmatsu-brings-fire-back/releases):

```
badgelink.sh appfs upload com.annejan.pixelheartbeat "Pixel Heartbeat" 1 pixelheartbeat-tanmatsu.bin
```

and put the release's `music.wav` (9.3 MB) on the SD card as `/sd/pixelheartbeat/music.wav`. Without it
the film plays in silence and says so.

## Build and run

- `python3 tools/song.py SONG.mp3` (needs numpy, scipy and ffmpeg) writes `data/music.wav`, and
  `src/song_data.h` with the song's drums and levels. The song is not in this
  repository: the release has it as `music.wav`.
- `make badgelink`, once: it gets the BadgeLink tools.
- `make install DEVICE=tanmatsu`, then `make run DEVICE=tanmatsu`: build it (ESP-IDF v6.0.2, its path
  in `.IDF_PATH`) and put it on the badge over BadgeLink.
- The app looks for the song as `/sd/apps/com.annejan.pixelheartbeat/music.wav`, then as
  `/sd/pixelheartbeat/music.wav`.
- `make -C desktop`: the same drawing code on a PC. `desktop/film 30 out.raw [FROM TO]` writes the
  pictures as the panel shows them (raw RGB565, 800x480), `desktop/film bench [FROM TO]` times each scene.
- `tools/video.sh SONG.mp3 out.mp4`: the film as a video. `tools/sheet.sh FROM TO COUNT out.png`: a
  sheet of pictures.

A run with nobody at the badge: put a line `FROM TO VOLUME` in `/sd/pixelheartbeat/autorun.txt`, for
example `0 209 0`. The app plays that part and leaves for the launcher. A debug build writes its numbers
to `/sd/pixelheartbeat/log.txt`; the release build writes no log. `main/main.c` says what a fourth word can ask for.

## Keys

| Key | What it does |
|---|---|
| F1 (the red cross) | play the film again |
| the volume keys | louder and softer |
| Space | on the card after the film: play it again |
| Esc | back to the launcher |

## Measured on the badge

A run of the whole film (2026-12-30, a debug build, volume 0), played again after a part of it, as F1 does:

| What | Number |
|---|---|
| Pictures | 6266 in 209 s: 30.0 a second, none late |
| The slowest picture | 35.2 ms, at 130.3 s (one slow picture is not late: they are made ahead) |
| From the start of the film's task to the boot picture | 0.17 s |
| Music | 0 times no sound was ready |
| Internal RAM free | 142 KB |
| The app | 848 KB (the release build 714 KB), and the song's file of 9.3 MB |

## How it is made

A picture is 400x240 and the badge's PPA scales it to 800x480; only the boot part is made at 800x480.
The words are drawn at the panel's own size over it.

- `src/r3.c`: the 3D renderer. Both cores take tiles of 80x48 with a depth buffer in internal RAM:
  flat, glass, glowing and textured faces, neon lines, dots; and effects on the whole picture (bend,
  mosaic, split colours, tears, scan lines).
- `src/world.c`: the places: the boot picture and the same picture as a land in space, the skies, the
  grid, the canyon, the neon track.
- `src/art.c`: pixel figures as blocks, the badge, hands, cartridges, a television, arcade machines,
  the fire, and fifteen small screens with old effects and games.
- `src/scenes1.c`, `src/scenes2.c`: the 29 scenes. `src/film.c`: which one when, the words, the LEDs.
- `src/song.c`: the beat (96 BPM, the first at 0.18 s) and the drums. `src/glow.c`: the glow.
- `src/words.c`: a typeface of strokes. `src/music.c`: the song from the card.
- `main/`: the badge's side. `desktop/`: the PC's side.

`src/boot_data.h` is made by `tools/boot.py` from the launcher's `main/synthwave.c`;
`desktop/film boot DIR` compares the film's boot picture with what the launcher draws.

The glow, the words, the way both cores share the work and `main/` come from First Light, the music
player from Nurd and New.

## Licence

| Part | Licence |
|---|---|
| The demo: `src/`, `main/`, `desktop/`, the stills in `docs/`, the icons, `tools/*.py` | MIT |
| The boot picture, `src/boot_data.h`, from the [Tanmatsu launcher](https://github.com/Nicolai-Electronics/tanmatsu-launcher) | MIT, Nicolai Electronics |
| The build files and the shell scripts | CC0-1.0 |
| `port-kit/`, a copy of [tanmatsu-port-kit](https://github.com/annejan/tanmatsu-port-kit) | MIT, BSD-2-Clause, or Unlicense OR CC0-1.0, as each file's header says |

The song, "Pixel Heartbeat" by NURDBOT feat. the_JinX, was made with AI and is CC0-1.0: use it as you like.

The app as it is built also holds ESP-IDF and drivers for the badge (Apache-2.0, MIT, BSD-3-Clause).
`metadata/LICENSE` names every part with the full texts and goes with the binary (`tools/mklicense.sh`
writes it). `reuse lint` checks that every file names its licence.
