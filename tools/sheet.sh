#!/bin/sh
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
# A sheet of pictures from the film, made on the PC: tools/sheet.sh FROM TO COUNT OUT.png [COLUMNS]
set -e
from=$1; to=$2; n=$3; out=$4; cols=${5:-4}; dir=$(dirname "$0")/..; fps=$(awk "BEGIN { printf \"%.6f\", $n / ($to - $from) }"); rows=$(( (n + cols - 1) / cols ))
"$dir/desktop/film" "$fps" - "$from" "$to" 2>/dev/null | ffmpeg -v error -y -f rawvideo -pix_fmt rgb565le -s 800x480 -i pipe:0 -vf "scale=${SCALE:-400:240}:flags=area,tile=${cols}x${rows}:padding=2" -frames:v 1 "$out"
