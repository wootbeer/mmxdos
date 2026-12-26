#!/bin/sh
# Builds the libSDL2 that goes with the Linux package, from SDL's source (https://www.libsdl.org/release):
#   port/sdl.sh /path/to/SDL2-2.30.11 OUT        OUT/libSDL2-2.0.so.0
# It needs the headers of X11, Wayland, PulseAudio, PipeWire, ALSA, udev and D-Bus; the library itself looks for
# them only as it runs. Kept to glibc 2.34, also where the compiler's is newer.
set -e
[ $# -eq 2 ] || { sed -n 2,5p "$0"; exit 2; }
work=$(mktemp -d)
cat > "$work/older.h" <<'H'
#ifndef _GNU_SOURCE
#define _GNU_SOURCE 1
#endif
#include <features.h>
#undef __GLIBC_USE_C2X_STRTOL
#define __GLIBC_USE_C2X_STRTOL 0
#undef __GLIBC_USE_C23_STRTOL
#define __GLIBC_USE_C23_STRTOL 0
#ifdef __x86_64__
__asm__(".symver fmod,fmod@GLIBC_2.2.5\n.symver fmodf,fmodf@GLIBC_2.2.5");
#endif
H
cmake -S "$1" -B "$work/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS="-include $work/older.h -ffile-prefix-map=$1=SDL2" \
    -DHAVE_STRLCPY=0 -DHAVE_STRLCAT=0 -DHAVE_WCSLCPY=0 -DHAVE_WCSLCAT=0 -DSDL_STATIC=OFF -DSDL_TEST=OFF -DSDL2_DISABLE_SDL2MAIN=ON > "$work/log"
grep -E "^-- +SDL_(X11|WAYLAND|PULSEAUDIO|PIPEWIRE|ALSA|KMSDRM|OPENGL|VULKAN)( |_SHARED)" "$work/log" || true
cmake --build "$work/build" -j"${JOBS:-4}" > "$work/log" || { tail -20 "$work/log"; exit 1; }
mkdir -p "$2"
${STRIP:-strip} -o "$2/libSDL2-2.0.so.0" "$work/build/libSDL2-2.0.so.0"
rm -r "$work"
ls -l "$2/libSDL2-2.0.so.0"
