#!/bin/bash
# Uruchamiaj z dowolnego miejsca; wymaga git, make, xxd, JDK 17, Android SDK + NDK
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
B="$ROOT/android/build"
[ -f "$ROOT/rom/invaders.h" ] || "$ROOT/getroms.sh"
make -C "$ROOT/rom"
rm -rf "$B"
git clone -q --depth 1 -b release-2.30.9 https://github.com/libsdl-org/SDL "$B/SDL"
P="$B/app-project"
cp -r "$B/SDL/android-project" "$P"
cp -r "$B/SDL" "$P/app/jni/SDL"
S="$P/app/jni/src"
rm -f "$S"/*
cp "$ROOT"/src/emu{,-ports,-keyboard,-shifter,-sound}.c "$ROOT"/src/*.h "$S"
cp "$ROOT"/8080/src/{emu-8080.c,emu-8080.h,emu-8080.c.h} "$ROOT/rom/invaders.rom.h" "$S"
cp -r "$ROOT/android/shim" "$ROOT/android/main_sdl.c" "$S"
# poprawki: wyzerowany stan CPU/RAM, ścieżki dźwięków wewnątrz APK
sed -i -E 's/malloc\(sizeof\((Emulator|struct Context)\)\)/calloc(1, sizeof(\1))/' "$S/emu.c"
sed -i 's#"\.\./wav/#"wav/#' "$S/emu-sound.c"
mkdir -p "$P/app/src/main/assets"
cp -r "$ROOT/wav" "$P/app/src/main/assets/"
cat > "$S/Android.mk" <<'MK'
LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := main
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../SDL/include $(LOCAL_PATH)/shim $(LOCAL_PATH)
LOCAL_SRC_FILES := main_sdl.c emu.c emu-ports.c emu-keyboard.c emu-shifter.c emu-sound.c emu-8080.c
LOCAL_CFLAGS := -std=gnu11
LOCAL_SHARED_LIBRARIES := SDL2
LOCAL_LDLIBS := -llog -landroid
include $(BUILD_SHARED_LIBRARY)
MK
sed -i "s/'armeabi-v7a', 'arm64-v8a', 'x86', 'x86_64'/'armeabi-v7a', 'arm64-v8a'/; s/versionCode 1/applicationId \"pl.valleyco.invaders\"\n        versionCode 1/" "$P/app/build.gradle"
sed -i 's#<category android:name="android.intent.category.LAUNCHER" />#&\n                <category android:name="android.intent.category.LEANBACK_LAUNCHER" />#' "$P/app/src/main/AndroidManifest.xml"
sed -i 's#>Game<#>Invaders<#' "$P/app/src/main/res/values/strings.xml"
(cd "$P" && ./gradlew assembleDebug)
cp "$P/app/build/outputs/apk/debug/app-debug.apk" "$ROOT/invaders.apk"
echo "Gotowe: $ROOT/invaders.apk"
