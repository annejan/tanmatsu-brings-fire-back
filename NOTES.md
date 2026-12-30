# Notes

## State (2026-12-30)

- The film is complete: 29 scenes after the boot part, 209 s. The desktop player, the badge app, the icons and the
  metadata are there.
- Release 1.0.0: tag v1.0.0 on 0f42734. The binary that GitHub Actions built for it was installed on the badge and
  started once. The build of `main` just before it (the same code) played the whole film: 30.0 pictures a second on the
  end card, and the owner watched it with the sound on.
- The store entry is https://github.com/Nicolai-Electronics/app-repository/pull/442 (open on 2026-12-30).
- The badge build is 849 KB (14 pages of AppFS). What the badge measured is under "Measured on the badge".
- `music.wav` must go next to the binary in an app repository package (`external_only`, `assets`).

## The song

- 96.00 BPM, the first beat at 0.18 s, a bar is 2.5 s: `B(n) = .18 + 2.5 n`. Found by comparing the
  choruses with each other: they are 59.999 s and 99.998 s apart.
- Chorus 1 at bar 28, 2 at 52, 3 at 68; the drums start at bar 4 and stop at bar 82.
- The times of the words come from a speech recogniser and are checked against the song's own text.

## The boot part

- It is the launcher's `main/synthwave.c`, dot for dot: `desktop/film boot DIR` finds 0 different pixels
  against pictures that the launcher's code draws with pax-gfx (`tools/boot_ref/ref.c`).
- The launcher moves its floor one step for each message; the film does the same, on the sixteenths.
- The picture is a consistent view in space: the floor's vanishing row is 228 of 480, so with the eye 2
  over the floor the mountains' feet are 7.6 away. `rocks()` puts the same lines on a land, and the
  first picture of the flight is the boot picture.

## Measured on the badge

Milliseconds a picture (the slowest), run 2 of 2026-12-30: boot 11.5 (23.8), rise 23.5 (29.3), fire 27.8 (39.1),
waste 25.3, wall 25.6, storm 26.5, name 26.2, bloom 27.8, trip 27.1; all other scenes under 25. Run 1 had 9 late
pictures, run 2 had 2, run 3 (the fire lighter) had none.

- What helped: `white()` on both cores, the badge's screen drawn before its face, hills to 60 and not 76 away,
  the last scene's texture made at the start.
- Volume was 0 in all of these runs. After them the owner played it with the sound on: good.

## Speed

- PC milliseconds times 50 to 65 were the badge's here (75 in First Light); 33 ms is the limit for 30 pictures a second.
- The heaviest scenes on the PC: bloom, storm, fire, waste, rise (0.42 to 0.54 ms).
- The hills are drawn from near to far: the depth buffer then drops the hidden ones.

## Lessons for the skill

- `sdkconfigs/release` from First Light switched `CONFIG_FREERTOS_USE_TRACE_FACILITY` off, and with it the stall
  detector. An `sdkconfig_tanmatsu-release` that exists wins over the changed fragment: remove it and build again.
  Look for `watch_task` in the ELF. (PC only.)

- The launcher's boot picture can be had without pax: runs of 10 colours are 19 KB.
- An additive texture for flames needs a shape: subtract a table from the fire's heat, not from its colour.
- A sky as "distance under the horizon" must be linear in x and y (`-d.y` of the pixel's direction). As a
  horizon line it divides by the cosine of the roll and overflows at a quarter turn.
