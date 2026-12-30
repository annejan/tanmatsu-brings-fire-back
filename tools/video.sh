#!/bin/sh
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
# The film as a video, made on the PC, as the panel shows it (800x480, with the words):
# tools/video.sh SONG OUT.mp4 [FPS] [FROM TO]. SONG: the song's file, as tools/song.py takes it.
# Needs desktop/film (make -C desktop) and ffmpeg with libx264.
set -e
song=${1:?tools/video.sh SONG OUT.mp4 [FPS] [FROM TO]}; out=${2:?tools/video.sh SONG OUT.mp4 [FPS] [FROM TO]}; fps=${3:-30}; from=${4:-0}; to=${5:-209}
"$(dirname "$0")/../desktop/film" "$fps" - "$from" "$to" | ffmpeg -v error -y -f rawvideo -pix_fmt rgb565le -s 800x480 -r "$fps" -i pipe:0 -ss "$from" -i "$song" -map 0:v -map 1:a \
    -c:v libx264 -preset medium -crf 17 -pix_fmt yuv420p -c:a aac -b:a 192k -shortest -movflags +faststart "$out"
