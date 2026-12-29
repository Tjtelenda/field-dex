#!/bin/bash
set -eu
cd "$(dirname "$0")"
S=$PWD/../../src/main/src
if [ -d "$PWD/../watch-overlay" ]; then S="$PWD/../watch-overlay/main/src"; fi
B=$PWD/../private/walk-mbed
M=$PWD/../../idf/components/mbedtls/mbedtls
if [ ! -d "$M" ] && [ -n "${IDF_PATH:-}" ]; then M="$IDF_PATH/components/mbedtls/mbedtls"; fi
export PATH="$PWD/../../bin:$PWD/../../env/lib/python3.9/site-packages/cmake/data/bin:$PATH"
if [ ! -f "$B/library/libmbedcrypto.a" ];then
 cmake -G Ninja -S "$M" -B "$B" -DENABLE_TESTING=OFF -DENABLE_PROGRAMS=OFF -DMBEDTLS_FATAL_WARNINGS=OFF
 cmake --build "$B" --target mbedcrypto -j 6
fi
cmp "$S/Services/WalkAir.h" radio.h
cmp "$S/Services/model.h" model.h
sed '/^#include/d;/^#pragma/d' radio.h > "$B/wire.inc"
sed '/^#include/d;/^#pragma/d' aipi.h > "$B/hostAipi.inc"
cmp "$S/Services/Transfer.h" Transfer.h
cmp "$S/Services/watch_anim.inc" watch_anim.inc
cmp "$S/Services/egg_frames.inc" ../main/egg_frames.inc
cc -O1 -fsanitize=address,undefined -c actor_host.c -o "$B/actor.o"
sed '/^#include "watch_anim.inc"/r watch_anim.inc
/^#include/d;/^#pragma/d' "$S/Services/FieldWalk.cpp" > "$B/watch.inc"
{ sed -n '/static const uint8_t glyph/,/^#define DIM/p;/^static void rect(/,/^static void footer(/p' ../main/screen.h
 sed -n '/^static void keysBar/,/^}/p' ../main/index_ui.h
} | sed '/era.h/d;/^static int game=/d;/^static bool prefDirty/d; s|"battery.h"|"../../main/battery.h"|' > "$B/lcd.inc"
c++ -std=c++17 -O1 -fsanitize=address,undefined -iquote "$S/Services" -iquote "$S/Screens" -I"$M/include" -I"$B" host.cpp "$B/actor.o" "$B/library/libmbedcrypto.a" -o "$B/host"
cd "$B"
UBSAN_OPTIONS=halt_on_error=1 ./host
