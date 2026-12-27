#!/bin/sh
# Packs what's been built, to give away: none of the game's files.
#   port/package.sh linux build/port OUT       OUT/mmxdos-VERSION-linux.tar.gz (the Steam Deck too); SDL2_SO is the
#                                              libSDL2-2.0.so.0 that port/sdl.sh makes
#   port/package.sh windows build/win OUT      OUT/mmxdos-VERSION-windows.zip; SDL2.dll is taken from SDL2_DLL
set -e
here=$(cd "$(dirname "$0")" && pwd)
[ $# -eq 3 ] || { sed -n 2,5p "$0"; exit 2; }
what=$1 built=$2 out=$3
name=mmxdos-$what
version=$(cat "$here/VERSION")
file=mmxdos-$version-$what
work=$(mktemp -d)
to=$work/$name
mkdir -p "$to/gamefiles" "$out"
cp "$here/../COPYING" "$to/COPYING.txt"
cp "$here/../docs/MANUAL.md" "$to/README.txt"
cp "$here/../CHANGELOG.md" "$to/CHANGELOG.txt"
cp "$here/decoders/LICENSES.txt" "$to/LICENSES.txt"
echo "Put the files of your own copy of Mega Man X for DOS here: MMXRUN.EXE and the rest." > "$to/gamefiles/PUT YOUR GAME HERE.txt"
case $what in
linux)
    ${STRIP:-strip} -o "$to/mmxdos" "$built/mmxdos"
    chmod 755 "$to/mmxdos"
    cp "${SDL2_SO:?where libSDL2-2.0.so.0 is (port/sdl.sh)}" "$to/libSDL2-2.0.so.0"
    cp "$here/../icon/mmxdos-256.png" "$to/mmxdos.png"
    tar -C "$work" --owner=0 --group=0 -czf "$out/$file.tar.gz" $name
    ls -l "$out/$file.tar.gz" ;;
windows)
    ${STRIP:-x86_64-w64-mingw32-strip} -o "$to/mmxdos.exe" "$built/mmxdos.exe"
    cp "${SDL2_DLL:?where SDL2.dll is}" "$to/SDL2.dll"
    python3 -c 'import shutil, sys; shutil.make_archive(sys.argv[1], "zip", sys.argv[2], sys.argv[3])' \
        "$(cd "$out" && pwd)/$file" "$work" $name
    ls -l "$out/$file.zip" ;;
*) echo "linux or windows"; exit 2 ;;
esac
rm -r "$work"
