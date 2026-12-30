#!/bin/sh
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
# The README's pictures, made on the PC as the panel shows them: tools/stills.sh [DIR] (default docs).
# Each picture is the last of 2.5 seconds of film: the glow and the fire come from the pictures before.
set -e
dir=$(dirname "$0")/..; out=${1:-$dir/docs}; mkdir -p "$out"
for shot in boot:4.1 rise:14.6 bin:36 eightbit:45.2 crt:57 ghost:69 fire:73.6 track:78 hand:82.2 waste:86.9 side:95 doors:158 arcade:163.2 name:173.8 bloom:188.5 palm:201.6; do
    name=${shot%%:*}; t=${shot##*:}
    "$dir/desktop/film" 30 - "$(awk "BEGIN { print $t - 2.5 }")" "$t" 2>/dev/null | tail -c 768000 | ffmpeg -v error -y -f rawvideo -pix_fmt rgb565le -s 800x480 -i pipe:0 -frames:v 1 "$out/$name.png" &
done
wait
