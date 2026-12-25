#!/bin/sh
# Builds the Android app with the SDK's own tools: no Gradle.
#   ANDROID_HOME=/path/to/sdk SDL=/path/to/SDL2-2.30.11 android/build.sh [abi ...]
# The SDK needs: platforms;android-35 build-tools;35.0.0 ndk;27.2.12479018 (and cmake). SDL's source:
# https://www.libsdl.org/release. KEY: a keystore to sign with (its password in KEY_PASSWORD), or one is made.
set -e
cd "$(dirname "$0")"
: "${ANDROID_HOME:?}" "${SDL:?}"
tools=$ANDROID_HOME/build-tools/35.0.0
jar=$ANDROID_HOME/platforms/android-35/android.jar
ndk=$ANDROID_HOME/ndk/27.2.12479018
out=build
version=${VERSION:-$(git rev-list --count HEAD)}          # each has to be higher than the last, or it can't be installed over it
name=$(git log -1 --format=%cd-%h --date=format:%Y.%m.%d)
[ $# -gt 0 ] || set -- arm64-v8a armeabi-v7a x86_64
mkdir -p $out/classes $out/dex

for abi; do
    cmake -S . -B $out/$abi -DCMAKE_TOOLCHAIN_FILE="$ndk/build/cmake/android.toolchain.cmake" -DANDROID_ABI=$abi \
        -DANDROID_PLATFORM=android-21 -DANDROID_STL=c++_static -DCMAKE_BUILD_TYPE=Release -DSDL_SOURCE="$SDL" >/dev/null
    cmake --build $out/$abi --target main SDL2 -j"${JOBS:-4}"
    mkdir -p $out/apk/lib/$abi
    for so in $(find $out/$abi -name 'libmain.so' -o -name 'libSDL2.so'); do
        "$ndk"/toolchains/llvm/prebuilt/*/bin/llvm-strip -o $out/apk/lib/$abi/"$(basename "$so")" "$so"
    done
done

"$tools"/aapt2 compile --dir res -o $out/res.zip
"$tools"/aapt2 link -o $out/base.apk -I "$jar" --manifest AndroidManifest.xml --java $out/gen \
    --min-sdk-version 21 --target-sdk-version 35 --version-code "$version" --version-name "$name" $out/res.zip
javac -nowarn -source 8 -target 8 -bootclasspath "$jar:$tools/core-lambda-stubs.jar" -d $out/classes \
    $(find java "$SDL/android-project/app/src/main/java" $out/gen -name '*.java')
"$tools"/d8 --release --min-api 21 --lib "$jar" --output $out/dex $(find $out/classes -name '*.class')
cp $out/base.apk $out/whole.apk
python3 - $out "$@" <<'P'
import sys, zipfile
out, abis = sys.argv[1], sys.argv[2:]
with zipfile.ZipFile(out + '/whole.apk', 'a', zipfile.ZIP_DEFLATED) as z:
    z.write(out + '/dex/classes.dex', 'classes.dex')
    z.write('../port/decoders/LICENSES.txt', 'assets/LICENSES.txt')
    z.write('../COPYING', 'assets/COPYING.txt')
    for a in abis:
        for l in 'libSDL2.so', 'libmain.so':
            z.write(f'{out}/apk/lib/{a}/{l}', f'lib/{a}/{l}')
P
"$tools"/zipalign -f 4 $out/whole.apk $out/aligned.apk
if [ -z "$KEY" ]; then
    KEY=$out/test.keystore KEY_PASSWORD=android
    [ -f "$KEY" ] || keytool -genkeypair -keystore "$KEY" -storepass android -keypass android -alias test \
        -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=mmxdos test"
fi
"$tools"/apksigner sign --ks "$KEY" --ks-pass "pass:$KEY_PASSWORD" --out $out/mmxdos.apk $out/aligned.apk
"$tools"/apksigner verify --print-certs $out/mmxdos.apk | head -1
ls -l $out/mmxdos.apk
