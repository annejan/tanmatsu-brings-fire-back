#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Anne Jan Brouwer
# SPDX-License-Identifier: CC0-1.0
#
# Writes metadata/LICENSE, the licence file that goes into the app
# repository package with the binary: an overview, then the full text of
# every licence in the binary. The BSD 2-Clause licence asks that its text
# travels with the binary, and so does bmi270's. Needs managed_components/,
# which a build of the app makes.
#   tools/mklicense.sh

set -euo pipefail
cd "$(dirname "$0")/.."

rule() { printf '\n\n==============================================================================\n%s\n==============================================================================\n\n' "$1"; }

out=metadata/LICENSE
{
    cat <<'TEXT'
Pixel Heartbeat
===============

Pixel Heartbeat is a demo for the Tanmatsu.
Copyright (c) 2026 Anne Jan Brouwer.
Source: https://github.com/annejan/tanmatsu-brings-fire-back

The parts of the app have these licences:

1. The demo itself (src and main) is under the MIT licence.

2. Four components of tanmatsu-port-kit
   (https://github.com/annejan/tanmatsu-port-kit, a copy in port-kit) are
   built into the app. tpk_display and tpk_crashlog are under the MIT
   licence. tpk_audio and tpk_sdlog are under the BSD 2-Clause licence.
   All four are copyright (c) 2026 Anne Jan Brouwer.

3. The boot picture (src/boot_data.h) is the Tanmatsu launcher's
   (https://github.com/Nicolai-Electronics/tanmatsu-launcher,
   main/synthwave.c), Copyright (c) 2025 Nicolai Electronics, under the MIT
   licence. Its lines of text are drawn in the font Chakra Petch.

4. The song (music.wav) is "Pixel Heartbeat" by NURDBOT feat. the_JinX,
   made with AI. It is given to the public domain under CC0 1.0.

5. The app binary also has these libraries in it. They are not in the
   demo's repository: the build gets them from ESP-IDF and from the
   component registry (dependencies.lock has the versions).
   - ESP-IDF v6.0.2 and esp_lcd_st7701: copyright (c) Espressif Systems
     (Shanghai) CO LTD, under the Apache License, version 2.0. ESP-IDF has
     parts by others, under their own licences: see "Copyrights and
     Licenses" in its documentation.
   - badge-bsp: Copyright (c) 2025 Nicolai Electronics and Copyright (c)
     2024 Orange-Murker, under the MIT licence.
   - es8156, mipi_dsi_abstraction and tanmatsu_coprocessor: Copyright (c)
     2024-2026 Nicolai Electronics, under the MIT licence.
   - bmi270: Copyright (c) 2025 Nicolai Electronics and Copyright (c) 2023
     Bosch Sensortec GmbH. All rights reserved. Under the BSD 3-Clause
     licence.

The full text of each licence follows.
TEXT
    rule MIT
    cat LICENSE
    rule BSD-2-Clause
    sed 's/^Copyright (c) <year> <owner> *$/Copyright (c) 2026 Anne Jan Brouwer/' LICENSES/BSD-2-Clause.txt
    rule 'BSD-3-Clause (bmi270)'
    cat managed_components/nicolaielectronics__bmi270/LICENSE
    rule Apache-2.0
    cat managed_components/espressif__esp_lcd_st7701/license.txt
    rule CC0-1.0
    cat LICENSES/CC0-1.0.txt
} > "$out"
grep -q '<year>' "$out" && { echo "$out still has a placeholder"; exit 1; }
echo "$out: $(wc -c < "$out") bytes"
